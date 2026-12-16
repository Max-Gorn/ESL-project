#include <stdbool.h>
#include <stdint.h>

#include "app_scheduler.h"
#include "app_timer.h"
#include "nrf_drv_clock.h"
#include "nrf_pwr_mgmt.h"
#include "pca10059.h"

#include "nrf_log.h"
#include "nrf_log_backend_usb.h"
#include "nrf_log_ctrl.h"
#include "nrf_log_default_backends.h"

#include "app_config.h"
#include "brd_button.h"
#include "brd_cli.h"
#include "brd_led_ctrl.h"
#include "data_storage.h"
#include "utils_cmds.h"
#include "utils_color.h"

#define MOD_STEP_TICKS APP_TIMER_TICKS(HSV_STEP_DELAY)

typedef enum
{
    HSV_INPUT_MODE_NO_INPUT,
    HSV_INPUT_MODE_HUE,
    HSV_INPUT_MODE_SATURATION,
    HSV_INPUT_MODE_VALUE
} input_mode_t;

APP_TIMER_DEF(step_timer_id);

static volatile bool step_flag              = false;
static volatile bool double_click_detected  = false;
static volatile bool button_is_long_pressed = false;

static bool step_timer_running = false;

static const uint32_t    leds[]     = LEDS_LIST;
static input_mode_t      input_mode = HSV_INPUT_MODE_NO_INPUT;
static utils_color_hsv_t hsv_color  = {
    .hue        = HSV_DEFAULT_HUE,
    .saturation = HSV_DEFAULT_SATURATION,
    .value      = HSV_DEFAULT_VALUE,
};

static int8_t saturation_step = 1;
static int8_t value_step      = 1;

static void setup(void);
static void loop(void);

static void lfclk_init(void);
static void leds_init(void);
static void logs_init(void);
static void timers_init(void);

static void scheduler_event_handler(void *p_event_data, uint16_t event_size);
static void step_timer_handler(void *p_context);
static void update_input_mode(void);
static void update_hsv(void);
static void log_hsv_data(void);

int main(void)
{
    setup();

    while (true)
    {
        loop();

        while (NRF_LOG_PROCESS())
        {
            brd_cli_process();
        }
        brd_cli_process();

        nrf_pwr_mgmt_run();
    }
}

static void setup(void)
{
    lfclk_init();
    logs_init();

    APP_ERROR_CHECK(app_timer_init());
    APP_SCHED_INIT(SCHED_MAX_EVENT_DATA_SIZE, SCHED_QUEUE_SIZE);

    timers_init();
    leds_init();

    APP_ERROR_CHECK(nrf_pwr_mgmt_init());

    brd_button_init(scheduler_event_handler);

    brd_led_ctrl_init();

    if (data_storage_load(&hsv_color))
    {
        NRF_LOG_INFO("Loaded HSV data from flash");
    };

    utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(&hsv_color);
    brd_led_ctrl_set_rgb(&rgb_color);

    NRF_LOG_INFO("App started");
    log_hsv_data();

    brd_cli_init();
    brd_cli_start();

    cmd_hsv_color = &hsv_color;
}

static void loop(void)
{
    app_sched_execute();

    if (double_click_detected)
    {
        double_click_detected = false;
        input_mode            = (input_mode_t)((input_mode + 1U) % 4U);
        update_input_mode();
    }

    if (button_is_long_pressed && input_mode != HSV_INPUT_MODE_NO_INPUT)
    {
        if (!step_timer_running)
        {
            ret_code_t err_code = app_timer_start(step_timer_id, MOD_STEP_TICKS, NULL);
            APP_ERROR_CHECK(err_code);
            step_timer_running = true;
        }
    }
    else if (step_timer_running)
    {
        APP_ERROR_CHECK(app_timer_stop(step_timer_id));
        step_timer_running = false;
        step_flag          = false;
    }

    if (step_flag)
    {
        step_flag = false;
        update_hsv();

        utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(&hsv_color);
        brd_led_ctrl_set_rgb(&rgb_color);
        log_hsv_data();
    }
}

static void update_input_mode(void)
{
    switch (input_mode)
    {
        case HSV_INPUT_MODE_NO_INPUT:
            NRF_LOG_INFO("Mode: no input");
            brd_led_ctrl_set_led1_brightness(INDICATION_NO_INPUT_BRIGHTNESS);
            data_storage_save(&hsv_color);
            NRF_LOG_INFO("Saved HSV data");
            NRF_LOG_INFO("-------------------------");
            log_hsv_data();
            NRF_LOG_INFO("-------------------------");
            break;

        case HSV_INPUT_MODE_HUE:
            NRF_LOG_INFO("Mode: Hue");
            brd_led_ctrl_start_blink_led1(INDICATION_HUE_BLINK_STEP_DELAY);
            break;

        case HSV_INPUT_MODE_SATURATION:
            NRF_LOG_INFO("Mode: Saturation");
            brd_led_ctrl_start_blink_led1(INDICATION_SATURATION_BLINK_STEP_DELAY);
            break;

        case HSV_INPUT_MODE_VALUE:
            NRF_LOG_INFO("Mode: Value");
            brd_led_ctrl_set_led1_brightness(INDICATION_VALUE_BRIGHTNESS);
            break;

        default:
            break;
    }
}

static void update_hsv(void)
{
    switch (input_mode)
    {
        case HSV_INPUT_MODE_HUE:
            hsv_color.hue = (uint16_t)((hsv_color.hue + 1U) % 360U);
            break;

        case HSV_INPUT_MODE_SATURATION:
            if (hsv_color.saturation >= 100U)
            {
                saturation_step = -1;
            }
            else if (hsv_color.saturation == 0U)
            {
                saturation_step = 1;
            }

            hsv_color.saturation = (uint8_t)((int16_t)hsv_color.saturation + saturation_step);
            break;

        case HSV_INPUT_MODE_VALUE:
            if (hsv_color.value >= 100U)
            {
                value_step = -1;
            }
            else if (hsv_color.value == 0U)
            {
                value_step = 1;
            }

            hsv_color.value = (uint8_t)((int16_t)hsv_color.value + value_step);
            break;

        case HSV_INPUT_MODE_NO_INPUT:
            break;

        default:
            break;
    }
}

static void scheduler_event_handler(void *p_event_data, uint16_t event_size)
{
    button_event_t event = *(button_event_t *)p_event_data;

    (void)event_size;

    switch (event)
    {
        case BRD_BTN_EVENT_DOUBLE_CLICK:
            double_click_detected = true;
            break;

        case BRD_BTN_EVENT_LONG_PRESS:
            button_is_long_pressed = true;
            break;

        case BRD_BTN_EVENT_RELEASE:
            button_is_long_pressed = false;
            break;

        case BRD_BTN_EVENT_SINGLE_CLICK:
            break;

        default:
            break;
    }
}

static void step_timer_handler(void *p_context)
{
    (void)p_context;
    step_flag = true;
}

static void timers_init(void)
{
    ret_code_t err_code = app_timer_create(&step_timer_id, APP_TIMER_MODE_REPEATED, step_timer_handler);
    APP_ERROR_CHECK(err_code);
}

static void lfclk_init(void)
{
    ret_code_t err_code = nrf_drv_clock_init();
    APP_ERROR_CHECK(err_code);
    nrf_drv_clock_lfclk_request(NULL);
    while (!nrf_drv_clock_lfclk_is_running())
    {
    }
}

static void logs_init(void)
{
    ret_code_t err_code = NRF_LOG_INIT(NULL);
    APP_ERROR_CHECK(err_code);

    NRF_LOG_DEFAULT_BACKENDS_INIT();
}

static void leds_init(void)
{
    for (uint32_t i = 0; i < LEDS_NUMBER; i++)
    {
        nrf_gpio_cfg_output(leds[i]);
        nrf_gpio_pin_write(leds[i], !LEDS_ACTIVE_STATE);
    }
}

static void log_hsv_data(void)
{
    NRF_LOG_INFO("H: %d; S: %d; V: %d", hsv_color.hue, hsv_color.saturation, hsv_color.value);
}
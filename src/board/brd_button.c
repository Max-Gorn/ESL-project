#include "brd_button.h"

#include <stdbool.h>

#include "pca10059.h"

#include "app_timer.h"
#include "app_scheduler.h"
#include "nrf_drv_clock.h"
#include "nrfx_gpiote.h"

#include "app_config.h"

#define DEBOUNCE_TICKS APP_TIMER_TICKS(BRD_BUTTON_DEBOUNCE_DELAY)
#define DOUBLE_CLICK_TICKS APP_TIMER_TICKS(BRD_BUTTON_DOUBLE_CLICK_DELAY)
#define LONG_PRESS_TICKS APP_TIMER_TICKS(BRD_BUTTON_LONG_PRESS_DELAY)

#define BUTTON_PRESSED() (nrf_gpio_pin_read(BUTTON_1) == BUTTONS_ACTIVE_STATE)

typedef enum
{
    BTN_STATE_IDLE,
    BTN_STATE_DEBOUNCE,
    BTN_STATE_PRESSED,
    BTN_STATE_WAIT_SECOND_CLICK,
    BTN_STATE_DEBOUNCE_SECOND,
    BTN_STATE_DOUBLE_PRESSED,
    BTN_STATE_LONG_PRESSED,
} button_state_t;

APP_TIMER_DEF(button_timer_id);

static volatile button_state_t button_state = BTN_STATE_IDLE;
static button_event_handler_t scheduler_event_handler = NULL;

static void brd_button_enable_interrupt(void);
static void brd_button_gpiote_handler(
    nrfx_gpiote_pin_t pin,
    nrf_gpiote_polarity_t action
);

static void brd_button_timer_handler(void *p_context);
static void brd_button_send_event(button_event_t event);

void brd_button_init(button_event_handler_t handler)
{
    ret_code_t err_code;

    scheduler_event_handler = handler;
    err_code = app_timer_create(
        &button_timer_id,
        APP_TIMER_MODE_SINGLE_SHOT,
        brd_button_timer_handler
    );
    APP_ERROR_CHECK(err_code);

    if (!nrfx_gpiote_is_init())
    {
        err_code = nrfx_gpiote_init();
        APP_ERROR_CHECK(err_code);
    }

    nrfx_gpiote_in_config_t in_config = NRFX_GPIOTE_CONFIG_IN_SENSE_TOGGLE(false);
    in_config.pull = NRF_GPIO_PIN_PULLUP;

    err_code = nrfx_gpiote_in_init(
        BUTTON_1,
        &in_config,
        brd_button_gpiote_handler
    );
    APP_ERROR_CHECK(err_code);
    
    brd_button_enable_interrupt();
}

static void brd_button_enable_interrupt(void)
{
    nrfx_gpiote_in_event_enable(BUTTON_1, true);
}


static void brd_button_gpiote_handler(nrfx_gpiote_pin_t pin, nrf_gpiote_polarity_t action)
{
    (void)pin;
    (void)action;

    bool is_pressed = BUTTON_PRESSED();

    switch (button_state)
    {
        case BTN_STATE_IDLE:
            if (is_pressed)
            {
                nrfx_gpiote_in_event_disable(BUTTON_1);
                button_state = BTN_STATE_DEBOUNCE;
                ret_code_t err_code = app_timer_start(
                    button_timer_id,
                    DEBOUNCE_TICKS,
                    NULL
                );
                APP_ERROR_CHECK(err_code);
            }
            break;

        case BTN_STATE_PRESSED:
            if (!is_pressed)
            {
                APP_ERROR_CHECK(app_timer_stop(button_timer_id));
                button_state = BTN_STATE_WAIT_SECOND_CLICK;
                app_timer_start(
                    button_timer_id,
                    DOUBLE_CLICK_TICKS,
                    NULL
                );
            }
            break;

        case BTN_STATE_WAIT_SECOND_CLICK:
            if (is_pressed)
            {
                APP_ERROR_CHECK(app_timer_stop(button_timer_id));
                nrfx_gpiote_in_event_disable(BUTTON_1);
                button_state = BTN_STATE_DEBOUNCE_SECOND;
                ret_code_t err_code = app_timer_start(
                    button_timer_id,
                    DEBOUNCE_TICKS,
                    NULL
                );
                APP_ERROR_CHECK(err_code);
            }
            break;

        case BTN_STATE_DOUBLE_PRESSED:
            if (!is_pressed)
            {
                button_state = BTN_STATE_IDLE;
            }
            break;

        case BTN_STATE_LONG_PRESSED:
            if (!is_pressed)
            {
                button_state = BTN_STATE_IDLE;
                brd_button_send_event(BTN_EVENT_RELEASE);
            }
            break;

        default:
            break;
    }
}

static void brd_button_send_event(button_event_t event)
{
    if (scheduler_event_handler == NULL)
    {
        return;
    }

    ret_code_t err_code = app_sched_event_put(
        &event,
        sizeof(event),
        scheduler_event_handler
    );
    APP_ERROR_CHECK(err_code);
}

static void brd_button_timer_handler(void *p_context)
{
    (void)p_context;

    switch (button_state)
    {
        case BTN_STATE_DEBOUNCE:
            if (BUTTON_PRESSED())
            {
                button_state = BTN_STATE_PRESSED;

                APP_ERROR_CHECK(app_timer_start(
                    button_timer_id,
                    LONG_PRESS_TICKS - DEBOUNCE_TICKS,
                    NULL
                ));
            }
            else
            {
                button_state = BTN_STATE_IDLE;
            }
            break;

        case BTN_STATE_PRESSED:
            if (BUTTON_PRESSED())
            {
                button_state = BTN_STATE_LONG_PRESSED;
                brd_button_send_event(BTN_EVENT_LONG_PRESS);
            }
            else
            {
                button_state = BTN_STATE_IDLE;
            }
            break;

        case BTN_STATE_WAIT_SECOND_CLICK:
            button_state = BTN_STATE_IDLE;
            brd_button_send_event(BTN_EVENT_SINGLE_CLICK);
            break;

        case BTN_STATE_DEBOUNCE_SECOND:
            if (BUTTON_PRESSED())
            {
                button_state = BTN_STATE_DOUBLE_PRESSED;
                brd_button_send_event(BTN_EVENT_DOUBLE_CLICK);
            }
            else
            {
                button_state = BTN_STATE_IDLE;
            }
            break;

        default:
            break;
    }

    brd_button_enable_interrupt();
}
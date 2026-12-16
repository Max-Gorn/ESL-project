#include "brd_led_ctrl.h"

#include <stdbool.h>

#include "app_error.h"
#include "nrfx_pwm.h"
#include "pca10059.h"

#include "app_config.h"
#include "utils_color.h"

#define TOTAL_STEPS (PWM_RAMP_STEPS * 2U)

static nrfx_pwm_t                  pwm0 = NRFX_PWM_INSTANCE(0);
static nrf_pwm_values_individual_t pwm_values[TOTAL_STEPS];
static bool                        pwm_started = false;

static nrf_pwm_sequence_t pwm_seq = {
    .values.p_individual = pwm_values,
    .length              = NRF_PWM_VALUES_LENGTH(pwm_values),
    .repeats             = 0,
    .end_delay           = 0,
};

static void pwm_start(void);
static void pwm_stop(void);

void brd_led_ctrl_init(void)
{
    nrfx_pwm_config_t const config = {
        .output_pins  = {LED1_G | NRFX_PWM_PIN_INVERTED,
                         LED2_R | NRFX_PWM_PIN_INVERTED,
                         LED2_G | NRFX_PWM_PIN_INVERTED,
                         LED2_B | NRFX_PWM_PIN_INVERTED},
        .irq_priority = 6,
        .base_clock   = NRF_PWM_CLK_1MHz,
        .count_mode   = NRF_PWM_MODE_UP,
        .top_value    = PWM_TOP_VALUE,
        .load_mode    = NRF_PWM_LOAD_INDIVIDUAL,
        .step_mode    = NRF_PWM_STEP_AUTO,
    };

    ret_code_t err_code = nrfx_pwm_init(&pwm0, &config, NULL);
    APP_ERROR_CHECK(err_code);

    pwm_start();
}

void brd_led_ctrl_set_led1_brightness(uint8_t brightness)
{
    if (brightness > 100U)
    {
        brightness = 100U;
    }

    uint16_t ticks = ((uint32_t)brightness * PWM_TOP_VALUE) / 100U;

    pwm_stop();

    for (uint16_t i = 0; i < TOTAL_STEPS; i++)
    {
        pwm_values[i].channel_0 = ticks;
    }

    pwm_seq.repeats = 0;
    pwm_start();
}

void brd_led_ctrl_start_blink_led1(uint16_t repeat_count)
{
    if (repeat_count == 0)
    {
        brd_led_ctrl_set_led1_brightness(0);
        return;
    }

    pwm_stop();

    for (uint16_t i = 0; i < TOTAL_STEPS; i++)
    {
        if (i < PWM_RAMP_STEPS)
            pwm_values[i].channel_0 = (PWM_TOP_VALUE * i) / PWM_RAMP_STEPS;
        else
            pwm_values[i].channel_0 = (PWM_TOP_VALUE * (TOTAL_STEPS - i)) / PWM_RAMP_STEPS;
    }

    pwm_seq.repeats = repeat_count - 1U;
    pwm_start();
}

void brd_led_ctrl_set_rgb(utils_color_rgb_t *rgb_color)
{
    // Validation
    // -------------------------------
    if (rgb_color->red > 255U)
    {
        rgb_color->red = 255U;
    }

    if (rgb_color->green > 255U)
    {
        rgb_color->green = 255U;
    }

    if (rgb_color->blue > 255U)
    {
        rgb_color->blue = 255U;
    }
    // -------------------------------

    for (uint16_t i = 0; i < TOTAL_STEPS; i++)
    {
        pwm_values[i].channel_1 = (rgb_color->red * PWM_TOP_VALUE) / 255U;
        pwm_values[i].channel_2 = (rgb_color->green * PWM_TOP_VALUE) / 255U;
        pwm_values[i].channel_3 = (rgb_color->blue * PWM_TOP_VALUE) / 255U;
    }
}

static void pwm_start(void)
{
    ret_code_t err_code = nrfx_pwm_simple_playback(&pwm0, &pwm_seq, 1, NRFX_PWM_FLAG_LOOP);
    APP_ERROR_CHECK(err_code);
    pwm_started = true;
}

static void pwm_stop(void)
{
    if (pwm_started)
    {
        nrfx_pwm_stop(&pwm0, true);
        pwm_started = false;
    }
}
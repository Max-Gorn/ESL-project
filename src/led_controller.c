#include <stdbool.h>

#include "pca10059.h"
#include "nrfx_pwm.h"
#include "app_error.h"

#include "app_config.h"
#include "hsv.h"
#include "led_controller.h"

#define TOTAL_STEPS (RAMP_STEPS * 2U)

static nrfx_pwm_t pwm0 = NRFX_PWM_INSTANCE(0);
static nrf_pwm_values_individual_t pwm_values[TOTAL_STEPS];
static bool pwm_started = false;

static void hsv_to_pwm_ticks(
    hsv_model_t *hsv_color,
    uint16_t *red_out,
    uint16_t *green_out,
    uint16_t *blue_out
);

static nrf_pwm_sequence_t pwm_seq = {
    .values.p_individual = pwm_values,
    .length = NRF_PWM_VALUES_LENGTH(pwm_values),
    .repeats = 0,
    .end_delay = 0
};

static void pwm_start(void)
{
    ret_code_t err_code = nrfx_pwm_simple_playback(
        &pwm0,
        &pwm_seq,
        1,
        NRFX_PWM_FLAG_LOOP
    );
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

void led_ctrl_init(void)
{
    nrfx_pwm_config_t const config = {
        .output_pins = {
            LED1_G | NRFX_PWM_PIN_INVERTED,
            LED2_R | NRFX_PWM_PIN_INVERTED,
            LED2_G | NRFX_PWM_PIN_INVERTED,
            LED2_B | NRFX_PWM_PIN_INVERTED
        },
        .irq_priority = 6,
        .base_clock = NRF_PWM_CLK_1MHz,
        .count_mode = NRF_PWM_MODE_UP,
        .top_value = PWM_TOP_VALUE,
        .load_mode = NRF_PWM_LOAD_INDIVIDUAL,
        .step_mode = NRF_PWM_STEP_AUTO
    };

    ret_code_t err_code = nrfx_pwm_init(&pwm0, &config, NULL);
    APP_ERROR_CHECK(err_code);

    pwm_start();
}

void led_ctrl_set_led1_brightness(uint8_t brightness)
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

void led_ctrl_start_blink_led1(uint16_t repeat_count)
{
    if (repeat_count == 0)
    {
        led_ctrl_set_led1_brightness(0);
        return;
    }

    pwm_stop();

    for (uint16_t i = 0; i < TOTAL_STEPS; i++)
    {
        if (i < RAMP_STEPS)
            pwm_values[i].channel_0 = (PWM_TOP_VALUE * i) / RAMP_STEPS;
        else
            pwm_values[i].channel_0 = (PWM_TOP_VALUE * (TOTAL_STEPS - i)) / RAMP_STEPS;
    }

    pwm_seq.repeats = repeat_count - 1U;
    pwm_start();
}

void led_ctrl_set_hsv(hsv_model_t *hsv_color)
{
    uint16_t red;
    uint16_t green;
    uint16_t blue;

    // Boundary values check
    // -------------------------------
    if (hsv_color->saturation > 100U)
    {
        hsv_color->saturation = 100U;
    }

    if (hsv_color->value > 100U)
    {
        hsv_color->value = 100U;
    }

    hsv_color->hue %= 360U;
    // -------------------------------

    hsv_to_pwm_ticks(hsv_color, &red, &green, &blue);

    for (uint16_t i = 0; i < TOTAL_STEPS; i++)
    {
        pwm_values[i].channel_1 = red;
        pwm_values[i].channel_2 = green;
        pwm_values[i].channel_3 = blue;
    }
}

static void hsv_to_pwm_ticks(
    hsv_model_t *hsv_color,
    uint16_t *red_out,
    uint16_t *green_out,
    uint16_t *blue_out)
{
    uint32_t region;
    uint32_t remainder;
    uint32_t p;
    uint32_t q;
    uint32_t t;

    uint32_t red;
    uint32_t green;
    uint32_t blue;

    if (hsv_color->saturation == 0U)
    {
        uint16_t value_ticks = ((uint32_t)hsv_color->value * PWM_TOP_VALUE) / 100U;

        *red_out = value_ticks;
        *green_out = value_ticks;
        *blue_out = value_ticks;
        return;
    }

    region = hsv_color->hue / 60U;
    remainder = ((uint32_t)(hsv_color->hue % 60U) * 100U) / 60U;

    p = ((uint32_t)hsv_color->value * (100U - hsv_color->saturation)) / 100U;
    q = ((uint32_t)hsv_color->value * (100U - (((uint32_t)hsv_color->saturation * remainder) / 100U))) / 100U;
    t = ((uint32_t)hsv_color->value * (100U - (((uint32_t)hsv_color->saturation * (100U - remainder)) / 100U))) / 100U;

    switch (region)
    {
        case 0:
            red = hsv_color->value; green = t; blue = p;
            break;

        case 1:
            red = q; green = hsv_color->value; blue = p;
            break;

        case 2:
            red = p; green = hsv_color->value; blue = t;
            break;

        case 3:
            red = p; green = q; blue = hsv_color->value;
            break;

        case 4:
            red = t; green = p; blue = hsv_color->value;
            break;

        default:
            red = hsv_color->value; green = p; blue = q;
            break;
    }

    *red_out = (red * PWM_TOP_VALUE) / 100U;
    *green_out = (green * PWM_TOP_VALUE) / 100U;
    *blue_out = (blue * PWM_TOP_VALUE) / 100U;
}
#ifndef BLINKER_PWM_H
#define BLINKER_PWM_H

#include <stdint.h>
#include "hsv.h"

void led_ctrl_init(void);
void led_ctrl_start_blink_led1(uint16_t repeat_count);
void led_ctrl_set_hsv(hsv_model_t *hsv_color);
void led_ctrl_set_led1_brightness(uint8_t brightness);

#endif
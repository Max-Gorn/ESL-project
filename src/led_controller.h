#ifndef BLINKER_PWM_H
#define BLINKER_PWM_H

#include <stdint.h>
#include "color.h"

void led_ctrl_init(void);
void led_ctrl_set_led1_brightness(uint8_t brightness);
void led_ctrl_start_blink_led1(uint16_t repeat_count);
void led_ctrl_set_hsv(color_hsv_t *hsv_color);

#endif
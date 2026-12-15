#ifndef BRD_LED_CONTROLLER_H
#define BRD_LED_CONTROLLER_H

#include <stdint.h>
#include "utils_color.h"

void brd_led_ctrl_init(void);
void brd_led_ctrl_set_led1_brightness(uint8_t brightness);
void brd_led_ctrl_start_blink_led1(uint16_t repeat_count);
void brd_led_ctrl_set_rgb(utils_color_rgb_t *rgb_color);

#endif // BRD_LED_CONTROLLER_H
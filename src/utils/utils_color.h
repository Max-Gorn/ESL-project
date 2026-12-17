#ifndef UTILS_COLOR_H
#define UTILS_COLOR_H

#include <stdint.h>

typedef struct __attribute__((aligned(4)))
{
    uint16_t hue;
    uint8_t  saturation;
    uint8_t  value;
} utils_color_hsv_t;

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} utils_color_rgb_t;

utils_color_rgb_t utils_color_hsv_to_rgb(const utils_color_hsv_t *hsv);
utils_color_hsv_t utils_color_rgb_to_hsv(const utils_color_rgb_t *rgb);

#endif // UTILS_COLOR_H

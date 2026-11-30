#ifndef COLOR_H
#define COLOR_H

#include <stdint.h>

typedef struct __attribute__((aligned(4)))
{
    uint16_t hue;
    uint8_t saturation;
    uint8_t value;
} color_hsv_t;

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} color_rgb_t;

color_rgb_t hsv_to_rgb(color_hsv_t *hsv);

#endif
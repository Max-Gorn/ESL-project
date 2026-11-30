#ifndef HSV_H
#define HSV_H

#include <stdint.h>

typedef struct __attribute__((aligned(4)))
{
    uint16_t hue;
    uint8_t saturation;
    uint8_t value;
} hsv_model_t;

#endif
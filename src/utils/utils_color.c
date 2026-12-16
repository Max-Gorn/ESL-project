#include "utils_color.h"

#include <stdint.h>

utils_color_rgb_t utils_color_hsv_to_rgb(utils_color_hsv_t *hsv)
{
    utils_color_rgb_t rgb = {0, 0, 0};

    // Validation
    if (hsv->hue >= 360)
        hsv->hue %= 360;
    if (hsv->saturation > 100)
        hsv->saturation = 100;
    if (hsv->value > 100)
        hsv->value = 100;

    if (hsv->saturation == 0)
    {
        uint8_t gray = (uint8_t)((hsv->value * 255 + 50) / 100);
        rgb.red      = gray;
        rgb.green    = gray;
        rgb.blue     = gray;
        return rgb;
    }

    uint8_t  region    = hsv->hue / 60;                                // region number
    uint16_t remainder = (hsv->hue % 60);                              // hue remainder

    uint32_t p = (uint32_t)hsv->value * (100 - hsv->saturation) * 255; // min brightness (white base level at saturation reduction)
    uint32_t q = (uint32_t)hsv->value * (6000 - (uint32_t)hsv->saturation * remainder) * 255;        // decreasing channel
    uint32_t t = (uint32_t)hsv->value * (6000 - (uint32_t)hsv->saturation * (60 - remainder)) * 255; // increasing channel

    uint8_t v_255 = (uint8_t)(((uint32_t)hsv->value * 255 + 50) / 100);
    uint8_t p_255 = (uint8_t)((p + 5000) / 10000);
    uint8_t q_255 = (uint8_t)((q + 300000) / 600000);
    uint8_t t_255 = (uint8_t)((t + 300000) / 600000);

    switch (region)
    {
        case 0:
            rgb.red   = v_255;
            rgb.green = t_255;
            rgb.blue  = p_255;
            break;

        case 1:
            rgb.red   = q_255;
            rgb.green = v_255;
            rgb.blue  = p_255;
            break;

        case 2:
            rgb.red   = p_255;
            rgb.green = v_255;
            rgb.blue  = t_255;
            break;

        case 3:
            rgb.red   = p_255;
            rgb.green = q_255;
            rgb.blue  = v_255;
            break;

        case 4:
            rgb.red   = t_255;
            rgb.green = p_255;
            rgb.blue  = v_255;
            break;

        default:
            rgb.red   = v_255;
            rgb.green = p_255;
            rgb.blue  = q_255;
            break;
    }

    return rgb;
}

utils_color_hsv_t utils_color_rgb_to_hsv(utils_color_rgb_t *rgb)
{
    utils_color_hsv_t hsv = {0, 0, 0};

    uint8_t r = rgb->red;
    uint8_t g = rgb->green;
    uint8_t b = rgb->blue;

    uint8_t max_val = r;
    if (g > max_val)
        max_val = g;
    if (b > max_val)
        max_val = b;

    uint8_t min_val = r;
    if (g < min_val)
        min_val = g;
    if (b < min_val)
        min_val = b;

    uint8_t delta = max_val - min_val;

    hsv.value = (uint8_t)(((uint32_t)max_val * 100 + 127) / 255);

    if (delta == 0)
    {
        hsv.hue        = 0;
        hsv.saturation = 0;
        return hsv;
    }

    hsv.saturation = (uint8_t)(((uint32_t)delta * 100 + (max_val / 2)) / max_val);

    int32_t hue = 0;
    if (max_val == r)
    {
        hue = ((int32_t)(g - b) * 60 + (g >= b ? delta / 2 : -(delta / 2))) / delta;
    }
    else if (max_val == g)
    {
        hue = 120 + ((int32_t)(b - r) * 60 + (b >= r ? delta / 2 : -(delta / 2))) / delta;
    }
    else
    {
        hue = 240 + ((int32_t)(r - g) * 60 + (r >= g ? delta / 2 : -(delta / 2))) / delta;
    }

    if (hue < 0)
    {
        hue += 360;
    }

    hsv.hue = (uint16_t)(hue % 360);

    return hsv;
}
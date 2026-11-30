#ifndef APP_STORAGE_H
#define APP_STORAGE_H

#include <stdbool.h>
#include "color.h"

bool hsv_storage_load(color_hsv_t * p_hsv);
void hsv_storage_save(const color_hsv_t * p_hsv);

#endif
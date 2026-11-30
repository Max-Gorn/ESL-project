#ifndef APP_STORAGE_H
#define APP_STORAGE_H

#include <stdbool.h>
#include "hsv.h"

bool hsv_storage_load(hsv_model_t * p_hsv);
void hsv_storage_save(const hsv_model_t * p_hsv);

#endif
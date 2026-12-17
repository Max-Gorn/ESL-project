#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

#include <stdbool.h>
#include "utils_color.h"

bool data_storage_load_last_color_hsv(utils_color_hsv_t *p_hsv);
void data_storage_save_last_color_hsv(const utils_color_hsv_t *p_hsv);

#endif // DATA_STORAGE_H
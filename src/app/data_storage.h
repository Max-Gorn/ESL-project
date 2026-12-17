#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

#include <stdbool.h>
#include <stddef.h>

#include "utils_color.h"
#include "data_color_cache.h"

bool data_storage_load_last_color_hsv(utils_color_hsv_t *p_hsv);
void data_storage_save_last_color_hsv(const utils_color_hsv_t *p_hsv);
bool data_storage_load_color_hsv_list(data_color_cache_k_v_pair *p_list, size_t *p_count);
void data_storage_save_color_hsv_list(const data_color_cache_k_v_pair *p_list, size_t count);

#endif // DATA_STORAGE_H
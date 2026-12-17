#ifndef DATA_COLOR_CACHE_H
#define DATA_COLOR_CACHE_H

#include <stddef.h>

#include "app_config.h"
#include "utils_color.h"

typedef struct __attribute__((aligned(4)))
{
    char              name[DATA_COLOR_MAX_NAME_STRING_LENGTH];
    utils_color_hsv_t hsv;
} data_color_cache_k_v_pair;

typedef enum
{
    DATA_COLOR_CACHE_SUCCESS,
    DATA_COLOR_CACHE_ERROR_OUTPUT_PTR_INVALID,
    DATA_COLOR_CACHE_ERROR_FULL,
    DATA_COLOR_CACHE_ERROR_NAME_TOO_LONG,
    DATA_COLOR_CACHE_ERROR_NOT_FOUND,
    DATA_COLOR_CACHE_ERROR_ALREADY_EXIST
} data_color_cache_ret_code_t;

void                        data_color_cache_init();
utils_color_hsv_t           data_color_cache_get_current();
void                        data_color_cache_set_current(utils_color_hsv_t *p_color_hsv);
size_t                      data_color_cache_get_count();
data_color_cache_ret_code_t data_color_cache_get_from_list(
    const char        *p_color_name,
    utils_color_hsv_t *p_out_color_hsv
);
data_color_cache_k_v_pair  *data_color_cache_get_list();
data_color_cache_ret_code_t data_color_cache_add(const char *p_color_name, const utils_color_hsv_t *p_color_hsv);
data_color_cache_ret_code_t data_color_cache_add_current_to_list(const char *p_color_name);
data_color_cache_ret_code_t data_color_cache_delete(const char *p_color_name);

#endif // DATA_COLOR_CACHE_H

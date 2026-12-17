#include "data_color_cache.h"

#include <stddef.h>
#include <string.h>

#include "nrf_log.h"

#include "app_config.h"
#include "data_storage.h"

static data_color_cache_k_v_pair color_list[DATA_COLOR_CACHE_SIZE];
static size_t                    colors_count;
static utils_color_hsv_t         current_color_hsv = {
    .hue        = COLOR_HSV_DEFAULT_HUE,
    .saturation = COLOR_HSV_DEFAULT_SATURATION,
    .value      = COLOR_HSV_DEFAULT_VALUE,
};

static data_color_cache_err_t data_color_cache_find(const char *color_name, size_t *out_index);

void data_color_cache_init()
{
    colors_count = 0;

    if (data_storage_load_last_color_hsv(&current_color_hsv))
    {
        NRF_LOG_INFO("Loaded last color data from flash");
    };

    if (data_storage_load_color_hsv_list(color_list, &colors_count))
    {
        NRF_LOG_INFO("Loaded color list from flash");
    };
}

utils_color_hsv_t data_color_cache_get_current() { return current_color_hsv; }
void              data_color_cache_set_current(utils_color_hsv_t *color_hsv) { current_color_hsv = *color_hsv; }

size_t data_color_cache_get_count() { return colors_count; }

data_color_cache_err_t data_color_cache_get_from_list(const char *color_name, utils_color_hsv_t *out_color_ptr)
{
    size_t                 color_idx;
    data_color_cache_err_t result = data_color_cache_find(color_name, &color_idx);

    if (result == DATA_COLOR_CACHE_SUCCESS)
        *out_color_ptr = color_list[color_idx].hsv;

    return result;
}

data_color_cache_k_v_pair *data_color_cache_get_list() { return color_list; }

data_color_cache_err_t data_color_cache_add(const char *color_name, const utils_color_hsv_t *color_ptr)
{
    if (colors_count >= DATA_COLOR_CACHE_SIZE)
        return DATA_COLOR_CACHE_ERROR_FULL;

    if (strlen(color_name) > DATA_COLOR_MAX_NAME_STRING_LENGTH)
        return DATA_COLOR_CACHE_ERROR_NAME_TOO_LONG;

    strcpy(color_list[colors_count].name, color_name);
    color_list[colors_count].hsv = *color_ptr;
    colors_count++;

    data_storage_save_color_hsv_list(color_list, colors_count);

    return DATA_COLOR_CACHE_SUCCESS;
}

data_color_cache_err_t data_color_cache_add_current_to_list(const char *color_name)
{
    return data_color_cache_add(color_name, &current_color_hsv);
}

data_color_cache_err_t data_color_cache_delete(const char *color_name)
{
    size_t                 color_idx;
    data_color_cache_err_t result = data_color_cache_find(color_name, &color_idx);

    if (result == DATA_COLOR_CACHE_SUCCESS)
    {
        color_list[color_idx]        = color_list[colors_count - 1];
        color_list[colors_count - 1] = (data_color_cache_k_v_pair){0};
        colors_count--;
    }

    data_storage_save_color_hsv_list(color_list, colors_count);

    return result;
}

static data_color_cache_err_t data_color_cache_find(const char *color_name, size_t *out_index)
{
    for (size_t i = 0; i < colors_count; i++)
    {
        if (!strcmp(color_list[i].name, color_name))
        {
            *out_index = i;
            return DATA_COLOR_CACHE_SUCCESS;
        }
    }

    return DATA_COLOR_CACHE_ERROR_NOT_FOUND;
}

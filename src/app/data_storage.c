#include "data_storage.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "nrfx_nvmc.h"

#include "data_color_cache.h"

#define APP_DATA_PAGES_COUNT        3
#define APP_DATA_ADDRESS            (NRF_UICR->NRFFW[0] - APP_DATA_PAGES_COUNT * NRF_FICR->CODEPAGESIZE)
#define DATA_COLOR_HSV_ADDRESS      APP_DATA_ADDRESS
#define DATA_COLOR_HSV_LIST_ADDRESS APP_DATA_ADDRESS + NRF_FICR->CODEPAGESIZE
#define MAGIC_CODE                  0x1382BA02

typedef struct __attribute__((aligned(4)))
{
    uint32_t          magic;
    utils_color_hsv_t hsv;
} flash_record_color_hsv_t;

typedef struct __attribute__((aligned(4)))
{
    uint32_t                  magic;
    size_t                    count;
    data_color_cache_k_v_pair pairs[DATA_COLOR_CACHE_SIZE];
} flash_record_color_hsv_list_t;

bool data_storage_load_last_color_hsv(utils_color_hsv_t *p_hsv)
{
    const flash_record_color_hsv_t *p_flash = (const flash_record_color_hsv_t *)DATA_COLOR_HSV_ADDRESS;

    if (p_flash->magic == MAGIC_CODE)
    {
        memcpy(p_hsv, &p_flash->hsv, sizeof(utils_color_hsv_t));
        return true;
    }

    return false;
}

void data_storage_save_last_color_hsv(const utils_color_hsv_t *p_hsv)
{
    for (uint32_t i = 0; i < APP_DATA_PAGES_COUNT; i++)
    {
        nrfx_nvmc_page_erase(DATA_COLOR_HSV_ADDRESS + (i * NRF_FICR->CODEPAGESIZE));
    }

    flash_record_color_hsv_t record;
    record.magic = MAGIC_CODE;
    memcpy(&record.hsv, p_hsv, sizeof(utils_color_hsv_t));

    uint32_t num_words = sizeof(flash_record_color_hsv_t) / sizeof(uint32_t);

    nrfx_err_t err = nrfx_nvmc_page_erase(DATA_COLOR_HSV_ADDRESS);
    APP_ERROR_CHECK(err);

    nrfx_nvmc_words_write(DATA_COLOR_HSV_ADDRESS, (const uint32_t *)&record, num_words);

    while (!nrfx_nvmc_write_done_check())
    {
    }
}

bool data_storage_load_color_hsv_list(data_color_cache_k_v_pair *p_list, size_t *p_count)
{
    const flash_record_color_hsv_list_t *p_flash = (const flash_record_color_hsv_list_t *)DATA_COLOR_HSV_LIST_ADDRESS;

    if (p_flash->magic != MAGIC_CODE || p_flash->count > DATA_COLOR_CACHE_SIZE)
    {
        return false;
    }

    *p_count = p_flash->count;
    memcpy(p_list, p_flash->pairs, (*p_count) * sizeof(data_color_cache_k_v_pair));
    return true;
}

void data_storage_save_color_hsv_list(const data_color_cache_k_v_pair *p_list, size_t count)
{
    if (count > DATA_COLOR_CACHE_SIZE)
        count = DATA_COLOR_CACHE_SIZE;

    for (uint32_t i = 0; i < APP_DATA_PAGES_COUNT; i++)
    {
        nrfx_nvmc_page_erase(DATA_COLOR_HSV_LIST_ADDRESS + (i * NRF_FICR->CODEPAGESIZE));
    }

    flash_record_color_hsv_list_t record = {0};
    record.magic                         = MAGIC_CODE;
    record.count                         = count;
    memcpy(&record.pairs, p_list, count * sizeof(data_color_cache_k_v_pair));

    uint32_t num_words = (sizeof(flash_record_color_hsv_list_t) + sizeof(uint32_t) - 1) / sizeof(uint32_t);

    nrfx_err_t err = nrfx_nvmc_page_erase(DATA_COLOR_HSV_LIST_ADDRESS);
    APP_ERROR_CHECK(err);

    nrfx_nvmc_words_write(DATA_COLOR_HSV_LIST_ADDRESS, (const uint32_t *)&record, num_words);
    while (!nrfx_nvmc_write_done_check())
    {
    }
}
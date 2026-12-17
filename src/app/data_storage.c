#include "data_storage.h"

#include <string.h>
#include "nrfx_nvmc.h"

#define APP_DATA_PAGES_COUNT 3
#define APP_DATA_ADDRESS     (NRF_UICR->NRFFW[0] - APP_DATA_PAGES_COUNT * NRF_FICR->CODEPAGESIZE)
#define VALIDATION_CODE      0x1382BA02

typedef struct __attribute__((aligned(4)))
{
    uint32_t          validation_region;
    utils_color_hsv_t hsv;
} flash_record_t;

bool data_storage_load_last_color_hsv(utils_color_hsv_t *p_hsv)
{
    const flash_record_t *p_flash = (const flash_record_t *)APP_DATA_ADDRESS;

    if (p_flash->validation_region == VALIDATION_CODE)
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
        nrfx_nvmc_page_erase(APP_DATA_ADDRESS + (i * NRF_FICR->CODEPAGESIZE));
    }

    flash_record_t record;
    record.validation_region = VALIDATION_CODE;
    memcpy(&record.hsv, p_hsv, sizeof(utils_color_hsv_t));

    uint32_t num_words = sizeof(flash_record_t) / sizeof(uint32_t);

    nrfx_err_t err = nrfx_nvmc_page_erase(APP_DATA_ADDRESS);
    if (err != NRFX_SUCCESS)
    {
        return;
    }

    nrfx_nvmc_words_write(APP_DATA_ADDRESS, (const uint32_t *)&record, num_words);

    while (!nrfx_nvmc_write_done_check())
    {
    }
}
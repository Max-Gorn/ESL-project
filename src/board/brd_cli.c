#include "brd_cli.h"

#if ESTC_USB_CLI_ENABLED

#include "app_error.h"
#include "app_usbd.h"
#include "app_usbd_cdc_acm.h"
#include "app_usbd_serial_num.h"

#include "nrf_cli.h"
#include "nrf_cli_cdc_acm.h"

NRF_CLI_CDC_ACM_DEF(nrf_cli_cdc_acm_transport);
NRF_CLI_DEF(m_cli_cdc_acm,
            "nrf_cli:~$ ",
            &nrf_cli_cdc_acm_transport.transport,
            '\r',
            4);

static void usbd_user_ev_handler(app_usbd_event_type_t event)
{
    switch (event)
    {
        case APP_USBD_EVT_DRV_SUSPEND:
        case APP_USBD_EVT_DRV_RESUME:
        case APP_USBD_EVT_STARTED:
            break;

        case APP_USBD_EVT_STOPPED:
            app_usbd_disable();
            break;

        case APP_USBD_EVT_POWER_DETECTED:
            if (!nrf_drv_usbd_is_enabled())
            {
                app_usbd_enable();
            }
            break;

        case APP_USBD_EVT_POWER_REMOVED:
            app_usbd_stop();
            break;

        case APP_USBD_EVT_POWER_READY:
            app_usbd_start();
            break;

        default:
            break;
    }
}

static void usb_init(void)
{
    ret_code_t ret;
    static const app_usbd_config_t usbd_config = {
        .ev_state_proc = usbd_user_ev_handler
    };

    app_usbd_serial_num_generate();

    ret = app_usbd_init(&usbd_config);
    APP_ERROR_CHECK(ret);

    app_usbd_class_inst_t const * class_cdc_acm = app_usbd_cdc_acm_class_inst_get(&nrf_cli_cdc_acm);
    ret = app_usbd_class_append(class_cdc_acm);
    APP_ERROR_CHECK(ret);

    ret = app_usbd_power_events_enable();
    APP_ERROR_CHECK(ret);
}

void brd_cli_init(void)
{
    ret_code_t ret = nrf_cli_init(&m_cli_cdc_acm, NULL, true, true, NRF_LOG_SEVERITY_NONE);
    APP_ERROR_CHECK(ret);

    usb_init();
}

void brd_cli_start(void)
{
    ret_code_t ret = nrf_cli_start(&m_cli_cdc_acm);
    APP_ERROR_CHECK(ret);
}

void brd_cli_process(void)
{
    nrf_cli_process(&m_cli_cdc_acm);
}

#else

#include "nrf_log.h"
#include "nrf_log_backend_usb.h"

void brd_cli_init(void) {}
void brd_cli_start(void) {}

void brd_cli_process(void)
{
    LOG_BACKEND_USB_PROCESS();
}
#endif
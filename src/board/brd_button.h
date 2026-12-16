#ifndef BRD_BUTTON_H
#define BRD_BUTTON_H

#include <stdint.h>

typedef enum button_event
{
    BRD_BTN_EVENT_SINGLE_CLICK,
    BRD_BTN_EVENT_DOUBLE_CLICK,
    BRD_BTN_EVENT_LONG_PRESS,
    BRD_BTN_EVENT_RELEASE
} button_event_t;

typedef void (*button_event_handler_t)(void *p_event_data, uint16_t event_size);

void brd_button_init(button_event_handler_t handler);

#endif // BRD_BUTTON_H
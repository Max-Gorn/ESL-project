#ifndef BLINKER_BUTTON_H
#define BLINKER_BUTTON_H

#include <stdint.h>

typedef enum button_event
{
    BTN_EVENT_SINGLE_CLICK,
    BTN_EVENT_DOUBLE_CLICK,
    BTN_EVENT_LONG_PRESS,
    BTN_EVENT_RELEASE
} button_event_t;

typedef void (*button_event_handler_t)(void * p_event_data, uint16_t event_size);

void setup_button(button_event_handler_t handler);

#endif
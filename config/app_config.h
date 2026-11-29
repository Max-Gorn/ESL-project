#ifndef APP_CONFIG_H
#define APP_CONFIG_H

// Main
#define DONGLE_ID { 6, 6, 1, 1 } // ID: #xxxx
#define MOD_STEP_DELAY 20

// Modes indication
#define INDICATION_NO_INPUT_BRIGHTNESS 0
#define INDICATION_HUE_BLINK_STEP_DELAY 60
#define INDICATION_SATURATION_BLINK_STEP_DELAY 20
#define INDICATION_VALUE_BRIGHTNESS 100


// HSV
#define HSV_DEFAULT_HUE(first_digit, second_digit) (360 * (first_digit * 10 + second_digit) / 100.0)
#define HSV_DEFAULT_SATURATION 100
#define HSV_DEFAULT_VALUE 100

// Button
#define DEBOUNCE_DELAY 50
#define DOUBLE_CLICK_DELAY 300
#define LONG_PRESS_DELAY 500

// SCHEDULER
#define SCHED_MAX_EVENT_DATA_SIZE sizeof(button_event_t)
#define SCHED_QUEUE_SIZE 10

// LED CONTROLLER
#define PWM_TOP_VALUE 1000
#define RAMP_STEPS 25


#define GPIOTE_ENABLED 1
#define NRFX_GPIOTE_ENABLED 1
#define SYSTICK_ENABLED 1
#define NRFX_SYSTICK_ENABLED 1

// <e> NRF_LOG_BACKEND_UART_ENABLED - nrf_log_backend_uart - Log UART backend
//==========================================================
#ifndef NRF_LOG_BACKEND_UART_ENABLED
#define NRF_LOG_BACKEND_UART_ENABLED 0
#endif
// <o> NRF_LOG_BACKEND_UART_TX_PIN - UART TX pin 
#ifndef NRF_LOG_BACKEND_UART_TX_PIN
#define NRF_LOG_BACKEND_UART_TX_PIN 6
#endif

// <o> NRF_LOG_BACKEND_UART_BAUDRATE  - Default Baudrate
 
// <323584=> 1200 baud 
// <643072=> 2400 baud 
// <1290240=> 4800 baud 
// <2576384=> 9600 baud 
// <3862528=> 14400 baud 
// <5152768=> 19200 baud 
// <7716864=> 28800 baud 
// <10289152=> 38400 baud 
// <15400960=> 57600 baud 
// <20615168=> 76800 baud 
// <30801920=> 115200 baud 
// <61865984=> 230400 baud 
// <67108864=> 250000 baud 
// <121634816=> 460800 baud 
// <251658240=> 921600 baud 
// <268435456=> 1000000 baud 

#ifndef NRF_LOG_BACKEND_UART_BAUDRATE
#define NRF_LOG_BACKEND_UART_BAUDRATE 30801920
#endif

// <o> NRF_LOG_BACKEND_UART_TEMP_BUFFER_SIZE - Size of buffer for partially processed strings. 
// <i> Size of the buffer is a trade-off between RAM usage and processing.
// <i> if buffer is smaller then strings will often be fragmented.
// <i> It is recommended to use size which will fit typical log and only the
// <i> longer one will be fragmented.

#ifndef NRF_LOG_BACKEND_UART_TEMP_BUFFER_SIZE
#define NRF_LOG_BACKEND_UART_TEMP_BUFFER_SIZE 64
#endif
// </e>


// <e> LOG_BACKEND_USB_ENABLED - log_backend_usb - Log USB backend
//==========================================================
#ifndef LOG_BACKEND_USB_ENABLED
#define LOG_BACKEND_USB_ENABLED 1
#endif

// <o> LOG_BACKEND_USB_TEMP_BUFFER_SIZE - Size of buffer for partially processed strings. 
// <i> Size of the buffer is a trade-off between RAM usage and processing.
// <i> if buffer is smaller then strings will often be fragmented.
// <i> It is recommended to use size which will fit typical log and only the
// <i> longer one will be fragmented.
#ifndef LOG_BACKEND_USB_TMP_BUFFER_SIZE
#define LOG_BACKEND_USB_TMP_BUFFER_SIZE 64
#endif

// <o> LOG_BACKEND_USB_CDC_ACM_COMM_INTERFACE - CDC ACM COMM Interface number
#ifndef LOG_BACKEND_USB_CDC_ACM_COMM_INTERFACE
#define LOG_BACKEND_USB_CDC_ACM_COMM_INTERFACE 0
#endif

// <o> LOG_BACKEND_USB_CDC_ACM_DATA_INTERFACE - CDC ACM Data Interface number
#ifndef LOG_BACKEND_USB_CDC_ACM_DATA_INTERFACE
#define LOG_BACKEND_USB_CDC_ACM_DATA_INTERFACE 1
#endif

// <o> LOG_BACKEND_USB_CDC_ACM_COMM_EPIN - CDC ACM COMM IN endpoint number
#ifndef LOG_BACKEND_USB_CDC_ACM_COMM_EPIN
#define LOG_BACKEND_USB_CDC_ACM_COMM_EPIN 2
#endif

// <o> LOG_BACKEND_USB_CDC_ACM_DATA_EPIN - CDC ACM DATA IN endpoint number
#ifndef LOG_BACKEND_USB_CDC_ACM_DATA_EPIN
#define LOG_BACKEND_USB_CDC_ACM_DATA_EPIN 1
#endif

// <o> LOG_BACKEND_USB_CDC_ACM_DATA_EPOUT - CDC ACM DATA OUT endpoint number
#ifndef LOG_BACKEND_USB_CDC_ACM_DATA_EPOUT
#define LOG_BACKEND_USB_CDC_ACM_DATA_EPOUT 1
#endif

// <o> LOG_BACKEND_USB_INIT_STACK - Init the USB stack during USB log backend init procedure
#ifndef LOG_BACKEND_USB_INIT_STACK
#define LOG_BACKEND_USB_INIT_STACK 1
#endif

// <o> LOG_BACKEND_USB_UTILIZE_POWER_EVENTS - Start the USB backend based on power
#ifndef LOG_BACKEND_USB_UTILIZE_POWER_EVENTS
#define LOG_BACKEND_USB_UTILIZE_POWER_EVENTS 1
#endif

// </e>

#endif
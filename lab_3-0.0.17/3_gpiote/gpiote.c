#include "gpiote.h"

#define BUTTON1 13

#define LED1 17
#define LED2 18
#define LED3 19
#define LED4 20

void gpiote_init_button_event(void) {
    GPIOTE->CONFIG[4] = (1 << 0) | (BUTTON1 << 8) | (2 << 16);
}

void gpiote_init_led_tasks(void) {
    GPIOTE->CONFIG[0] = (3 << 0) | (LED1 << 8) | (3 << 16) | (1 << 20);
    GPIOTE->CONFIG[1] = (3 << 0) | (LED2 << 8) | (3 << 16) | (1 << 20);
    GPIOTE->CONFIG[2] = (3 << 0) | (LED3 << 8) | (3 << 16) | (1 << 20);
    GPIOTE->CONFIG[3] = (3 << 0) | (LED4 << 8) | (3 << 16) | (1 << 20);
}
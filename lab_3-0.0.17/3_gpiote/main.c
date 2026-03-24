#include <stdint.h>
#include "gpio.h"
#include "gpiote.h"
#include "ppi.h"

#define BUTTON1 13

#define LED1 17
#define LED2 18
#define LED3 19
#define LED4 20
#define LED_MASK ((1 << LED1) | (1 << LED2) | (1 << LED3) | (1 << LED4))

void button_init(void) {
    GPIO->PIN_CNF[BUTTON1] = (3 << 2);
}

void led_init(void) {
    GPIO->DIRSET = LED_MASK;
    GPIO->OUTSET = LED_MASK;
}

int main(void) {
    button_init();
    led_init();

    gpiote_init_button_event();
    gpiote_init_led_tasks();

    ppi_init();

    while (1) {
        // CPU gjør ingenting
    }

    return 0;
}

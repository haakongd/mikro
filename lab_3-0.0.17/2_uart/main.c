#include "uart.h"
#include <stdint.h>
#include "gpio.h"

#define BUTTON1 13 
#define BUTTON2 14
#define LED_MASK ((1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))

void button_init() {
    GPIO->PIN_CNF[BUTTON1] = (3 << 2);
    GPIO->PIN_CNF[BUTTON2] = (3 << 2);
}

void led_init() {
    GPIO->DIRSET = LED_MASK;
    GPIO->OUTSET = LED_MASK;  // Start med LED av (aktivt lav)
}

int main(){
    GPIO->DIRSET = LED_MASK;
    GPIO->OUTSET = LED_MASK;
   
    uart_init();

    while(1){
        char c = uart_read();
        if (c != '\0') {
            GPIO->OUTCLR = LED_MASK;  // Skru på LED hvis vi mottar NOE
            for (volatile int i = 0; i < 500000; i++);
            GPIO->OUTSET = LED_MASK;  // Slukk igjen
        }
    }
    return 0;
}
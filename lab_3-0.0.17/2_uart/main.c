#include "uart.h"
#include "gpio.h"
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>
#include <stdio.h>

#define BUTTON1 13
#define BUTTON2 14
#define LED_MASK ((1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))

void button_init() {
    GPIO->PIN_CNF[BUTTON1] = (3 << 2);
    GPIO->PIN_CNF[BUTTON2] = (3 << 2);
}

void led_init() {
    GPIO->DIRSET = LED_MASK;
    GPIO->OUTSET = LED_MASK;
}

ssize_t _write(int fd, const void *buf, size_t count){
    char *letter = (char *)(buf);
    for(int i = 0; i < count; i++){
        uart_send(*letter);
        letter++;
    }
    return count;
}

int main(){
    int led_on = 0;

    button_init();
    led_init();
    uart_init();

    iprintf("The average grade in TTK%d in %d was: %c\n\r", 4235, 2022, 'B');

    while(1){
        char c = uart_read();

        if (c != '\0') {
            if (led_on) {
                GPIO->OUTSET = LED_MASK;
                led_on = 0;
            } else {
                GPIO->OUTCLR = LED_MASK;
                led_on = 1;
            }
        }

        if (!(GPIO->IN & (1 << BUTTON1))){
            uart_send('A');
            for (volatile int i = 0; i < 400000; i++);
        }

        if (!(GPIO->IN & (1 << BUTTON2))){
            uart_send('B');
            for (volatile int i = 0; i < 400000; i++);
        }
    }

    return 0;
}
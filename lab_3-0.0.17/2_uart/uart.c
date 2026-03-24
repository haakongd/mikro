#include "uart.h"
#include "gpio.h"


#define UART_TX_PIN 6
#define UART_RX_PIN 8

void uart_init(){
    GPIO->PIN_CNF[UART_TX_PIN] = 1;
    GPIO->PIN_CNF[UART_RX_PIN] = (3 << 2);
    GPIO->DIRSET = (1 << UART_TX_PIN);
    GPIO->DIRCLR = (1 << UART_RX_PIN);
    GPIO->OUTSET = (1 << UART_TX_PIN);
    UART->PSELTXD = UART_TX_PIN;
    UART->PSELRXD = UART_RX_PIN;
    UART->PSELCTS = 0xFFFFFFFF;
    UART->PSELRTS = 0xFFFFFFFF;
    UART->BAUDRATE = 0x00275000;
    UART->ENABLE = 4;
    for (volatile int i = 0; i < 10000; i++);  // gi UART tid til å starte
    UART->TASKS_STARTRX = 1;
}

void uart_send(char letter){
    UART->EVENTS_TXDRDY = 0;
    UART->TASKS_STARTTX = 1;
    for (volatile int i = 0; i < 10; i++);  // gi STARTTX tid
    UART->TXD = letter;
    while(!UART->EVENTS_TXDRDY);
    UART->EVENTS_TXDRDY = 0;
    UART->TASKS_STOPTX = 1;
}

char uart_read(){
    if(UART->EVENTS_RXDRDY){
        UART->EVENTS_RXDRDY = 0;
        char c = UART->RXD;
        return c;
    }
    return '\0';
}





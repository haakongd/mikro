#include "ppi.h"
#include "gpiote.h"

void ppi_init(void) {
    // BUTTON1 event -> LED1 task
    PPI->PPI_CH[0].EEP = (uint32_t)&(GPIOTE->EVENTS_IN[4]);
    PPI->PPI_CH[0].TEP = (uint32_t)&(GPIOTE->TASKS_OUT[0]);

    // BUTTON1 event -> LED2 task
    PPI->PPI_CH[1].EEP = (uint32_t)&(GPIOTE->EVENTS_IN[4]);
    PPI->PPI_CH[1].TEP = (uint32_t)&(GPIOTE->TASKS_OUT[1]);

    // BUTTON1 event -> LED3 task
    PPI->PPI_CH[2].EEP = (uint32_t)&(GPIOTE->EVENTS_IN[4]);
    PPI->PPI_CH[2].TEP = (uint32_t)&(GPIOTE->TASKS_OUT[2]);

    // BUTTON1 event -> LED4 task
    PPI->PPI_CH[3].EEP = (uint32_t)&(GPIOTE->EVENTS_IN[4]);
    PPI->PPI_CH[3].TEP = (uint32_t)&(GPIOTE->TASKS_OUT[3]);

    // Enable PPI channel 0,1,2,3
    PPI->CHENSET = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3);
}
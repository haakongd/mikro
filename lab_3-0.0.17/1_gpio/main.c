#include <stdint.h>

#define GPIO ((NRF_GPIO_REGS*)0x50000000)

typedef struct {
	volatile uint32_t RESERVED0[321];
	volatile uint32_t OUT;
	volatile uint32_t OUTSET;
	volatile uint32_t OUTCLR;
	volatile uint32_t IN;
	volatile uint32_t DIR;
	volatile uint32_t DIRSET;
	volatile uint32_t DIRCLR;
	volatile uint32_t LATCH;
	volatile uint32_t DETECTMODE;
	volatile uint32_t RESERVED1[118];
	volatile uint32_t PIN_CNF[32];
} NRF_GPIO_REGS;

#define BUTTON1 13 
#define BUTTON2 14

void button_init(){ 
	GPIO->PIN_CNF[BUTTON1] = (3 << 2);
	GPIO->PIN_CNF[BUTTON2] = (3 << 2);
	// Fill inn the configuration for the remaining buttons 
}

int main(){
	// Configure LED Matrix
	for(int i = 17; i <= 20; i++){
		GPIO->DIRSET = (1 << i);
		GPIO->OUTSET = (1 << i);
	}

	button_init();

	// Configure buttons -> see button_init()

	int sleep = 0;
	while(1){

		/* Check if button 1 is pressed;
		 * turn on LED matrix if it is. */
		// Button 1 pressed -> turn ON LED matrix
		if (!(GPIO->IN & (1 << BUTTON1))){
			for(int i = 17; i <= 20; i++){
				GPIO->OUTCLR = (1 << i);
			}
		}

		// Button 2 pressed -> turn OFF LED matrix
		if (!(GPIO->IN & (1 << BUTTON2))){
			for(int i = 17; i <= 20; i++){
				GPIO->OUTSET = (1 << i);
			}
		}

		/* Check if button 2 is pressed;
		 * turn off LED matrix if it is. */

		sleep = 10000;
		while(--sleep); // Delay
	}
	return 0;
}

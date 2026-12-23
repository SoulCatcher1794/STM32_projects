#include "systick.h"
#include <stdint.h>

#define CTRL_ENABLE		(1U<<0) // Enable bit of SysTick
#define CTRL_CLCKSRC	(1U<<2) // Clock source as internal clock
#define CTRL_COUNTFLAG	(1U<<16) // Count flag bit of SysTick
#define ONE_MSEC_LOAD 	(16000) // Default frequency of the MCU is 16MHz

void systick_msec_delay(uint32_t delay){
    // Load the timer with number of clock cycles per millisecond
	SysTick->LOAD =  ONE_MSEC_LOAD - 1;
    // Clear systick current value register
	SysTick->VAL = 0;
    // Select internal clock source
	SysTick->CTRL = CTRL_CLCKSRC;
	// Enable systick
	SysTick->CTRL |= CTRL_ENABLE;
    // Wait for the specified number of milliseconds
	for(uint32_t i = 0; i < delay; i++){
        // Wait until the count flag is set indicating 1 millisecond has passed
		while( (SysTick->CTRL & CTRL_COUNTFLAG) == 0 ){}
	}
	// Disable systick
	SysTick->CTRL = 0;
}

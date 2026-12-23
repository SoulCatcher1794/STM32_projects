#include "tim.h"

#define TIM2EN  (1U<<0) // TIM2 clock, APB1 peripheral
#define CR1_CEN	(1U<<0) // Counter enable bit in TIM2_CR1 register

void tim2_1hz_init(void){
	// Enable clock access to TIM2
	RCC->APB1ENR |= TIM2EN;
	// Set prescaler value for 18 KHz timer clock
	TIM2->PSC =  16000 - 1 ;
	// Set auto-reload value for 1 Hz frequency
	TIM2->ARR =  1000 - 1;
	// Generate an update event to load the prescaler value immediately
	// Clears also counter
	TIM2->EGR = TIM_EGR_UG;
	// Clear the update flag
	TIM2->SR &= ~TIM_SR_UIF;
	// Enable timer
	TIM2->CR1 = CR1_CEN;
}

#include "gpio.h"

#define GPIODEN	 (1UL << 3) // GPIOD clock enable, AHB1 peripheral
#define GPIOAEN	 (1UL << 0) // GPIOA clock enable, AHB1 peripheral
#define LED_BS12 (1UL << 12) // Bit Set Pin PD12
#define LED_BR12 (1UL << 28) // Bit Reset Pin PD12
#define BTN_PIN	 (1UL << 0) // PA0, active high
#define LED_PIN	 (1UL << 12) // PD12

void led_init(void){
	// Enable clock access to GPIOD
	RCC->AHB1ENR |= GPIODEN;
	// Set PD12 mode to output mode
	GPIOD->MODER |= (1U<<24);
	GPIOD->MODER &= ~(1U<<25);
}

void led_on(void){
	// Set PD12 high
	GPIOD->BSRR |= LED_BS12;
}

void led_off(void){
	// Set PD12 high
	GPIOD->BSRR |= LED_BR12;
}

void led_toggle(void){
	// Toggle PD12
	GPIOD->ODR ^= LED_PIN;
}

void button_init(void){
	// Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;
	// Set PA0 as an input pin
	GPIOA->MODER &= ~(1UL << 0);
	GPIOA->MODER &= ~(1UL << 1);
}

bool get_btn_state(void){
	// Check if button is pressed (PA0)
	if(GPIOA->IDR & BTN_PIN){
		return true;
	}else{
		return false;
	}
}
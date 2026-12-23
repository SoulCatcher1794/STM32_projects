#include <stdint.h>
#include "uart.h"

#define GPIOAEN            (1U << 0) // Enable bit for GPIOA peripheral clock in AHB1 bus for USART2 TX/RX pins
#define USART2EN           (1U << 17) // Enable bit for USART2 peripheral clock in APB1 bus

#define SYS_FREQ           (16000000) // System clock frequency (16 MHz)
#define APB1_CLK           (SYS_FREQ) // APB1 peripheral clock frequency
#define DBG_UART_BAUDRATE  (115200) // Debug UART baud rate

#define CR1_UE             (1U << 13) // USART enable bit in CR1 register
#define CR1_TE             (1U << 3)  // Transmitter enable bit in CR1 register
#define SR_TXE             (1U << 7)  // Transmit data register empty flag in SR register

static void uart_set_baudrate(uint32_t periph_clk, uint32_t baudrate);
static void uart_write(int ch);

int __io_putchar(int ch){
    uart_write(ch);
    return ch;
}

void uart_init(void){
    // Enable gate clocking
    RCC->AHB1ENR |= GPIOAEN;
    RCC->APB1ENR |= USART2EN;

    // Set the mode of GPIOA pins for USART2 TX (PA2) and RX (PA3)
    GPIOA->MODER &= ~(0xFU << 4); // Clear mode bits for PA2 and PA3
    GPIOA->MODER |= (0xAU << 4); // Set alternate function AF7 mode for PA2 and PA3

    // Set alternate function for PA2 and PA3 to AF7 (USART2)
    GPIOA->AFR[0] &= ~(0xFF << 8); // Clear alternate function bits for PA2 and PA3
    GPIOA->AFR[0] |=  (0x77 << 8); // Set AF7 for PA2 and PA3

    // Configure USART2 baud rate
    uart_set_baudrate(APB1_CLK, DBG_UART_BAUDRATE);

    // Modify USART control registers
    USART2->CR1 = CR1_UE; // Enable USART2
    USART2->CR1 |= CR1_TE; // Enable transmitter
}

static void uart_set_baudrate(uint32_t periph_clk, uint32_t baudrate){
    // Calculate and set the baud rate register for USART2 using rounding
    USART2->BRR = (periph_clk + (baudrate / 2U))/ baudrate;
}

static void uart_write(int ch){
    while( !(USART2->SR & SR_TXE) ); // Wait until transmit data register is empty
    USART2->DR = (ch & 0xFF); // Write character to data register
}





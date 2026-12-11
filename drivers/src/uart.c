#include "stm32g0xx.h"
#include "uart.h"


void uart_enable_clock(){
	RCC->APBENR1 |= (1<<17) ; //enable the UART2 clock
	RCC->IOPENR |= (1<<0) ; // enable clock for GPIOA
}

void gpio_uart_config() {

    // Set PA2, PA3 to Alternate mode
    GPIOA->MODER &= ~((3 << 4) | (3 << 6));
    GPIOA->MODER |=  (2 << 4) | (2 << 6);

    // Set AF1 (USART2)
    GPIOA->AFR[0] &= ~((0xF << 8) | (0xF << 12));
    GPIOA->AFR[0] |=  (1 << 8) | (1 << 12);

    USART2->BRR = 0x682 *4;   // 139 approx value
    USART2->CR1 |= (1 << 3);  // TE (Transmit enable)
    USART2->CR1 |= (1 << 2);  // RE (Receive enable)
    USART2->CR1 |= (1 << 0);  // UE (USART enable)
}


void uart_send_char(char c)
{
    while (!(USART2->ISR & (1 << 7)));  // wait TXE
    USART2->TDR = c;
}

void uart_send_msg(char *ptr){
	while(*ptr){
		uart_send_char(*ptr);
		ptr++;
	}
}


char uart_receive_char()
{
    while (!(USART2->ISR & (1 << 5)));  // wait RXNE

    char c = USART2->RDR;  // read data

    return c;
}

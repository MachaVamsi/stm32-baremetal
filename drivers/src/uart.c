#include "stm32g0xx.h"
#include "uart.h"
#include "delay.h"
#include "clock.h"

uint8_t rxBuff[128];
uint8_t currIdx;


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
    USART2->CR1 |= (1<<5); // RXFNEIE =1
    NVIC->ISER[0] |= (1<<28); //IRQ 28 for USART2 enabled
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







#if !POLLING
void USART2_IRQHandler(void){
rxBuff[currIdx] = USART2->RDR;
currIdx++;
if (currIdx > (sizeof(rxBuff)-1))
		{
	currIdx=0;
		}
}
#endif
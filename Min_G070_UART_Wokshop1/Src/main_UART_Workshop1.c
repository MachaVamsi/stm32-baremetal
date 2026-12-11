/*
 * This is a UART practice from the course. it is workshop1 to 7 but all same example.
 * UART2 Pins are PA2, PA3     -> TX, RX -> SB16 ON, SB18 ON
 * Clock enable for USART2     -> RCC_APBENR1 -> Bit 17
 * Clock enable for GPIOA port -> RCC_IOPENR  -> Bit 0
 * configure GPIOA for Alternating Function ->MODER-> Bit (2n, 2n+1) -> (4,5) (6,7) -> Mode=10
 *
 * Map the PA2, PA3 to UART2 alternating function i.e. AF1 check in datasheet
 * AFRL   AFSELy[3:0]: Alternate function selection for port x pin y (y = 0..7)  <---- our choice pins are 2,and 3
 * AFRH   AFSELy[3:0]: Alternate function selection for port x pin y (y = 8..15)
 * each pin has 4 bits in AFR register. So bits formula is 4n to 4n+3
 *
 *
 * USART1_CR1   -> Bit 0 UE:: USART enabled
 *				-> Bit 3 TE: Transmitter enable
 *				-> Bit 2 RE: Receiver enable (1: Receiver is enabled and begins searching for a start bit)
 * 				-> Bit 5 RXNEIE: Receive data register not empty Interrupt Enable
 * 				-> Bit 7 TXEIE: Transmit data register empty
 * 				-> Bit 6 TCIE: Transmission complete interrupt enable (1: USART interrupt generated whenever TC = 1 in the USART_ISR register)
 *
 *USART1_ISR	-> Bit 7 TXE: Transmit data register empty
 *			    -> Bit 6 TC: Transmission complete(1: Transmission is complete)
 *				-> Bit 5 RXNE: Read data register not empty (1: Received data is ready to be read.)
 *

	When FIFO mode is disabled
	Writing to the transmit data register always clears the TXE bit. The TXE flag is set by
	hardware. It indicates that:
	– the data have been moved from the USART_TDR register to the shift register and
	the data transmission has started;
	– the USART_TDR register is empty;
	– the next data can be written to the USART_TDR register without overwriting the
	previous data.
	This flag generates an interrupt if the TXEIE bit is set.
 *
 ******************************************************************************
 */

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx.h"


#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

void delay_ms(uint32_t ms);
void set_GPIO_mode(char port , uint8_t pin , uint8_t mode);
void UART_init();
void UART_Tx(char data);
void UART_Tx_str(char *str);


int main(void)
{

UART_init();
//uart_tx('V');
while(1){
UART_Tx_str("\rHello Embedkari. I am Vamsi\n\r");
UART_Tx(0x31);
UART_Tx_str("\n\rMy number is 1234\n\r");
}

}


void delay_ms(uint32_t ms) {
    for (volatile uint32_t i = 0; i < ms * 800; i++) {
        __NOP(); // Simple delay loop for Cortex-M0+
    }
}


void set_GPIO_mode(char port , uint8_t pin , uint8_t mode )
{
	switch (port)
	{
		case 'A':
			#ifdef STM32F072xB
				RCC->AHBENR |= (1<<17);
			#elif defined STM32G070xx
				RCC->IOPENR |= (1<<0);
			#endif
				GPIOA->MODER &= ~(3 << (pin*2));
				GPIOA->MODER |= (mode << (pin*2));
			break;
		case 'B':
			#ifdef STM32F072xB
				RCC->AHBENR |= (1 << 18);
			#elif defined STM32G070xx
				RCC->IOPENR |= (1<<1);
			#endif
			GPIOB->MODER &= ~(3 << (pin*2));
			GPIOB->MODER |= (mode << (pin*2));
			break;
		case 'C':
			#ifdef STM32F072xB
				RCC->AHBENR |= (1 << 19);
			#elif defined STM32G070xx
				RCC->IOPENR |= (1<<2);
			#endif
			GPIOC->MODER &= ~(3 << (pin*2));
			GPIOC->MODER |= (mode << (pin*2));
			break;

		default:
			break;

    }
}

void UART_init(){
	RCC->IOPENR  |= (1<<0);
	RCC->APBENR1 |= (1<<17);

	/* Configure GPIO for USART1 */
	set_GPIO_mode('A', 2, 2);
	GPIOA->AFR[0] &= ~((0xF << 8)  | (0xF << 12));
	GPIOA->AFR[0] |= (0x01 << 8)  | (0x01 << 12); // set AF1 for PA2(bit 4n = 8), PA3(bit 4n = 12)


	USART2->CR1 |= (1<<0) | (1<<2) | (1<<3); /*enable UE, TE, RE */
	USART2->BRR = 0x683 ; // set baud rate to 9600


}

void UART_Tx (char data){
		while (!(USART2->ISR & (1 << 7)));  // wait TXE
		USART2->TDR = data; // write data to TDR
		delay_ms(500);

}

void UART_Tx_str(char *str){
	while (*str){
		UART_Tx(*str++);
	}
}
//
//
//void putStr(char *ptr)
//{
//	while(*ptr)
//		 putch(*ptr++);
//}
//
//int _write(int file, char *data, int len) {
//
//	int i=0;
//	while(i++<len){
//	putch(*data++);
//	}
//    return len;
//}

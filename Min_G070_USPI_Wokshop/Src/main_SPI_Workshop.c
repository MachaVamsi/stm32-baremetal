/*
 * find the SPI pins. G070RB contains two SPI peripherals
 * SPI2  - (PB2,PC2,PD3, SPI2_MISO) (PA4, PB7,PC3,PD4,  SPI2_MOSI) (PB8,PD1, SPI2_SCK) (PA8,PD0, SPI2_NSS)
 * SPI1 -  (PA6, SPI1_MISO) (PA7,  SPI1_MOSI) (PA5, SPI1_SCK) (PB0, SPI1_NSS)  - picked SPI1
 * Clock enable for GPIOA port -> RCC_IOPENR  -> Bit 0
 * Clock Enable for SPI1 - RCC_APBENR2 -> Bit 12
 *
 * configure GPIOA for Alternating Function ->MODER-> Bit (2n, 2n+1) -> (10,11) (12,13) (14,15) -> Mode=10
 * Set PA5, PA6, PA7 to correct AF mode function(SPI1_SCK, SPI1_MISO, SPI1_MOSI) -> AF0
 * AFSELy[3:0]: Alternate function selection for port x pin y (y = 0..7) ->  value 0000 implies AF0
 *  each pin has 4 bits in AFR register. So bits formula is 4n to 4n+3
 *
 ******************************************************************************
 Master or slave operation ->
 Full-duplex synchronous transfers on three lines
 4 to 16-bit data size selection ->16
 Slave mode frequency up to fPCLK/2.
 Programmable clock polarity and phase
 Programmable data order with MSB-first or LSB-first shifting
 Clock phase and polarity controls
 NSS
 SPI Mode

 SPI_CR1  	->  Bit 15 BIDIMODE: Bidirectional data mode enable. only one line-> 1
			->	Bit 14 BIDIOE: Output enable in bidirectional mode-> 1
			->  Bit 1 CPOL: Clock polarity, Bit 0 CPHA: Clock phase -> both 0
			->	Bit 7 LSBFIRST: Frame format -> 0 (MSB)
			->	Bit 9 SSM:  Software slave management enabled.  -> 1
			-> 	Bit 8 SSI: Internal slave select -> set or unset to so software CS
			->	Bit 2 MSTR: Master selection -> 1

 SPI_CR2	->	Bits 11:8 DS[3:0]: Data size -> 1111: 16-bit

  	  	  	  then only enable Bit 6 SPE: SPI enable (SPI_CR1)

 SPI_SR		-> Bit 1 TXE: Transmit buffer empty
 	 	 	-> Bit 0 RXNE: Receive buffer not empty
 	 	 	-> Bit 7 BSY: Busy flag
 SPI_DR 	-> Bits 15:0 DR[15:0]: Data register Data received or to be transmitted

 */

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx.h"

#define DisplayTest 1
#define MoveLed 1
#define DisplayNumber 1

unsigned int pattern[][8] = {{0xFF, 0x81,0x81, 0x81, 0xFF},
		{0x00, 0x00,0xFF, 0x00, 0x00}, {0xF1, 0x89,0x89, 0x89, 0x8F},
		{0x81, 0x99,0xA5, 0xC3, 0x81}, {0x1F, 0x10, 0x10, 0xFF, 0x10}};

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

void delay_ms(uint32_t ms);
void set_GPIO_mode(char port , uint8_t pin , uint8_t mode);
void SPI_init();
void SPI_MOSI(uint16_t data);
void SPI_config();
void init_MAX7219();
void move_led();
void display_test();
void clear_display();


int main(void)
{
	SPI_init();
	SPI_config();
	init_MAX7219();
#if DisplayTest
	display_test();
#endif

#if MoveLed
	move_led();
#endif
	clear_display();
}


void clear_display(){
	for(int i=1; i<=8; i++)
		{
		    SPI_MOSI((i<<8) | 0x00);
		}
	}

void move_led(){

	uint16_t data;
	int k=0;
	while(k<3){
		for (int i=1; i<=8;i++){
			clear_display();
			for (int j=0; j<8; j++){
				data = (i<<8) | (1<<j);
				SPI_MOSI(data);
				delay_ms(100);
			}
		}
		k++;
	}
}

void display_test (){
	clear_display();
	for(int i=0; i<5; i++){
		SPI_MOSI(0x0F01); // Display Test Mode 1
		delay_ms(500);
		SPI_MOSI(0x0F00);
		delay_ms(500);
	}
}

void init_MAX7219(void){

	SPI_MOSI(0x0900); // Decode Mode OFF
	SPI_MOSI(0x0A08); //Scan Limit = 8 rows
	SPI_MOSI(0x0B07);  // Intensity medium
	SPI_MOSI(0x0C01); // // Normal operation
	SPI_MOSI(0x0F00); //Display Test OFF
}

void SPI_MOSI(uint16_t data){

	GPIOB->ODR &= ~(1<<0); // load 1
	while(!(SPI1->SR & (1<<1))); // wait till TXE is empty
	SPI1->DR = data;

	while((SPI1->SR & (1<<7)));
	GPIOB->ODR |= (1<<0); // load/ 0
}

void SPI_config(void){
	SPI1->CR1 |= (0x2<<3); //baud rate 16/8
	SPI1->CR1 |= (1<<15)|(1<<14);  //set SPI half duplex and set transmit only
	SPI1->CR1 &= ~(1<<0); //CPHAL =0
	SPI1->CR1 &= ~(1<<1); //COPL =0
	SPI1->CR1 &= ~(1<<7) ;
	SPI1->CR1 |=  (1<<9) | (1<<8);
	SPI1->CR1 |= (1<<2);
    // do we have to write baud rate register? why it isclock based right?
	// do we have to ignore or ssoe bit?

	SPI1->CR2 |= (0xF << 8); //Data bits selection 16
	SPI1->CR1 |= (1<<6);  //SPI enable

}

void SPI_init(void){
	RCC->IOPENR |= ((1<<0) | (1<<1)); // clock enable to GPIOA, GPIOB
	RCC->APBENR2 |= (1<<12); // clock enable to SPI1
	set_GPIO_mode('A', 5, 2); //
//	set_GPIO_mode('A', 6, 2);  // MISO not required for Dot Matrix
	set_GPIO_mode('A', 7, 2);
	set_GPIO_mode('B', 0, 1);

	GPIOA->AFR[0] &= ~((0xF << 20) | (0xF << 28));
	GPIOA->AFR[0] |= ((0x0 << 20) | (0x0 << 28));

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

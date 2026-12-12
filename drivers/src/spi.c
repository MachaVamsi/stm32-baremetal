#include "stm32g0xx.h"
#include "spi.h"
#include "delay.h"
#include "gpio.h"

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

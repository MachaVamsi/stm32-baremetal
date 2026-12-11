/*
 * find the I@C pins. In user manual found  PB8 I2C_1_SCL, PB9 I2C_1_SDA
 * AF number for PB8, PB9 is AF6
 * Clock enable for GPIOB (RCC_IOPENR bit 1) & I2C (RCC_APBENR1 bit 21)
 * MODER for GPIOB to AF 10 mode -> bits 2:3
 * configure the pins for open-drain (GPIOx_OTYPER)-> 1
 *
 * Map the PB8, PB9 to I2C  alternating function i.e. AF1 check in datasheet
 * AFRL   AFSELy[3:0]: Alternate function selection for port x pin y (y = 0..7)
 * AFRH   AFSELy[3:0]: Alternate function selection for port x pin y (y = 8..15) <---- our choice pins are 8,and 9
 * each pin has 4 bits in AFR register. So bits formula is 4n to 4n+3
 *
 *The I2C peripheral clock must be configured and enabled in the clock controller
 *  I2C can be enabled by setting the PE bit in the I2C_CR1 register
 *  he I2C master clock must be configured by setting the SCLH and SCLL bits in the I2C_TIMINGR registe
 *  Addressing mode (7-bit or 10-bit): ADD10
• Slave address to be sent: SADD[9:0]
Transfer direction: RD_WRN
The user must then set the START bit in I2C_CR2 register.
In the case of a write transfer, the TXIS flag is set after each byte transmission, after the 9th SCL pulse when an ACK is received.

I2C_CR1  -> Bit 0 PE: Peripheral enable -> 1

I2C_CR2  -> Bit 25 AUTOEND: Automatic end mode (master mode) ->1
		 -> Bits 23:16 NBYTES[7:0]: Number of bytes
		 -> Bit 14 STOP: Stop generation (master mode) -> 1
		 -> Bit 13 START: Start generation -> 1(cleared by hardware)
		 -> Bit 10 RD_WRN: Transfer direction (master mode) -> 0 write, 1-Read
		 -> Bits 9:0 SADD[9:0]: Slave address (master mode)
			In 7-bit addressing mode (ADD10 = 0):
			SADD[7:1] should be written with the 7-bit slave address to be sent. The bits SADD[9],
			SADD[8] and SADD[0] are don't care.

I2C_TIMINGR -> Bits 31:28 PRESC[3:0]: Timing prescaler
			-> Bits 15:8 SCLH[7:0]: SCL high period (master mode)
			-> Bits 7:0 SCLL[7:0]: SCL low period (master mode)

I2C_ISR		-> Bit 15 BUSY: Bus busy (It is set by hardware when a START condition is detected. It is cleared by hardware when a STOP condition is
				detected)
			-> Bit 7 TCR: Transfer Complete Reload
			-> Bit 6 TC: Transfer Complete (master mode)
			-> Bit 5 STOPF: Stop detection flag
			-> Bit 4 NACKF: Not Acknowledge received flag
			-> Bit 3 ADDR: Address matched (slave mode)
			-> Bit 0 TXE: Transmit data register empty (transmitters)

I2C_TXDR	-> Bits 7:0 TXDATA[7:0] 8-bit transmit data (Note: These bits can be written only when TXE=1.)

 */

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx.h"

#define DisplayTest 1
#define MoveLed 1
#define DisplayNumber 1
uint8_t found_address;


#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

void delay_ms(uint32_t ms);
void set_GPIO_mode(char port , uint8_t pin , uint8_t mode);

void I2C_transmit(uint16_t data, bool isdata);
void I2C_address(uint8_t address, uint8_t read_write);
void I2C_config();
void test_OLED();
void display_test();
void clear_display();
void write_ssd(uint8_t byte, uint8_t isData);
void I2C_Write(uint8_t devAddr, uint8_t *data, uint16_t size);
void switchoff_OLED();


int main(){
	I2C_config();
//	I2C_address(0x3C<<1, 0);
	test_OLED();
	 switchoff_OLED();
	while(1);
}


void I2C_address(uint8_t address, uint8_t read_write ){

	uint32_t temp ;

		while (!(I2C1->ISR & (1<<0))) ;
//		I2C1->CR2 &= ~(0xff<<1); //correct address has to be put
		temp = I2C1->CR2;
		temp |= (address) | (1<<16) | (1<<25); //correct address has to be put

		temp |= (read_write<<10); // write bit set
//		while ((I2C1->ISR & I2C_ISR_BUSY)); // This flag indicates that a communication is in progress on the bus.
											//It is set by hardware  when a START condition is detected
		I2C1->CR2= temp;
//		I2C1->CR2 |= (1<<25); //Automatic end mode (master mode)
//		I2C1->CR2 |= (1<<16); // The number of bytes to be transmitted/received is programmed there.
		I2C1->CR2 |= (1<<13); // start bit generation

		while (!(I2C1->ISR & I2C_ISR_TXIS)) ;

//		while (!(I2C1->ISR & I2C_ISR_NACKF) && !(I2C1->ISR & I2C_ISR_TXIS)) ;
		if(!(I2C1->ISR & I2C_ISR_NACKF)){
				 found_address=address;}
		while(!(I2C1->ISR & (1<<5))); // wait till STOPF, not required if Autoend is true. just kept to remind me mistake
		I2C1->ICR |= (1<<5); //clear stopf flag for next transaction
		I2C1->ICR |= (1<<4); //clear NACKF flag for next transaction

}

void I2C_transmit(uint16_t data, bool isdata){
	if(!(I2C1->ISR & I2C_ISR_NACKF)){

	while (!(I2C1->ISR & I2C_ISR_TXIS));
	I2C1->TXDR =data;
	}

	while(!(I2C1->ISR & (1<<5))); // wait till STOPF, not required if Autoend is true. just kept to remind me mystake
	I2C1->ICR |= (1<<5); //clear stopf flag for next transaction
}



void write_ssd(uint8_t byte, uint8_t isData)
{
    uint8_t buffer[2];

    if (isData)
        buffer[0] = 0x40;   // Control byte for data
    else
        buffer[0] = 0x00;   // Control byte for command

    buffer[1] = byte;       // Actual command or data byte

    // Send 2 bytes: control + command/data
    I2C_Write(0x3C<<1, buffer, 2);
}

void test_OLED()
{
    write_ssd(0x8D, 0);   // Charge pump setting
	write_ssd(0x14, 0);   // Enable charge pump
    write_ssd(0xAF, 0);   // Display ON
	delay_ms(50);         // Small wait to stabilize (if needed)
	//write_ssd(0xAF, 0);   // Display ON (command)
	write_ssd(0xA5, 0);   // All Pixels ON (command)
	//write_ssd(0xFF, 1);   // Pixel data byte (example)

}

void switchoff_OLED()
{
	write_ssd(0xAE, 0);   // Display OFF
	write_ssd(0x8D, 0);   // Charge pump setting
	write_ssd(0x10, 0);   // Disable charge pump


}

void I2C_Write(uint8_t devAddr, uint8_t *data, uint16_t size)
{

    I2C1->CR2 = (devAddr & 0xFE) |    // 7-bit address (shifted) + write bit (0)
                (size << 16)   ;      // Number of by;
    I2C1->CR2 |=  I2C_CR2_START; // 1. Generate START condition

    while (I2C1->ISR & (1<<15));   //busy
    // 2. Send bytes
    for (uint16_t i = 0; i < size; i++)
    {
        while (!(I2C1->ISR & I2C_ISR_TXIS));  // Wait for TXIS flag
        I2C1->TXDR = data[i];                 // Send byte
    }

    // 3. Wait for transfer complete
    while (!(I2C1->ISR & I2C_ISR_TC));        // Transfer complete

    // 4. Generate STOP condition
    I2C1->CR2 |= I2C_CR2_STOP;

    while (I2C1->CR2 & I2C_CR2_STOP);         // Wait until STOP bit cleared
}

void I2C_config(){
	set_GPIO_mode('B',8, 2);
	set_GPIO_mode('B',9, 2);
	RCC->APBENR1 |= (1<<21);
	GPIOB->AFR[1] |= (6<<0) |(6<<4); // reset value is 0 so no need for clearing bits
	GPIOB->OTYPER |= (1<<8)| (1<<9); // configure pins for open drain

	/*Before enabling the I2C peripheral , the user must configure the noise filters, if needed  --> By default so ignored
	Figure 234. I2C initialization flowchart
	*/
//	I2C1->CR1 &= ~(1<<0); // software reset
	I2C1->TIMINGR &= 0x0F000000;
	I2C1->TIMINGR |= (64<<8) | (3<<20) | (96<<0);
//	I2C1->TIMINGR = 0x00303D5B;
//		I2C1->CR1 |= (1<<17) ; // Bit 17 NOSTRETCH: Clock stretching disable
	I2C1->CR1 |= (1<<0); // I2C enable
	/* Addressing phase */
//	I2C1->CR2 &= ~(1<<11); //: The master operates in 7-bit addressing mode,
//	I2C1->CR2 &= ~(0x1<<16); //number of bytes to transferred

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

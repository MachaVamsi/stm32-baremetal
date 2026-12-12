#include "stm32g0xx.h"
#include "i2c.h"
#include "delay.h"
#include "gpio.h"
#define DisplayTest 1
#define MoveLed 1
#define DisplayNumber 1
uint8_t found_address;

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


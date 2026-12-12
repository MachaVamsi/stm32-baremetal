
#include "adc.h"
#include "gpio.h"
#include "stm32g0xx.h"


int main(void)
{
    /* Loop forever */

	uint16_t raw_value;
		volatile uint32_t count;
		float  voltage;

	ADC_init();
	raw_value = ADC_read(14);  // Read raw ADC value
	      //voltage = (raw_value*1.2f)/4095.0f ;
	        voltage = (raw_value*3.3)/4096 ;

	while(1);

	set_GPIO_mode('A',5,1);
	while(1){
	GPIOA->ODR |=(1<<5);
	GPIOA->ODR &=~(1<<5);
	}

			for(;;);

}
#include "gpio.h"
#include "stm32g0xx.h"
#include "delay.h"

int main(void)
{
    /* Loop forever */

	set_GPIO_mode('A',5,1);
	while(1){
	GPIOA->ODR |=(1<<5);
	delay_ms(500);
	GPIOA->ODR &=~(1<<5);
	delay_ms(500);
	}

			for(;;);

}


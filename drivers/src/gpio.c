#include "stm32g0xx.h"
#include "gpio.h"

void set_GPIO_mode(char port, uint8_t pin, uint8_t mode)
{

	switch (port)
	{
		case 'A':
			#ifdef STM32F072xB
				RCC->AHBENR |= (1<<17);
			#elif defined STM32G071xx
				RCC->IOPENR |= (1<<0);
            #elif defined STM32G070xx
				RCC->IOPENR |= (1<<0);
			#endif
				GPIOA->MODER &= ~(3 << (pin*2));
				GPIOA->MODER |= (mode << (pin*2));
			break;
		case 'B':
			#ifdef STM32F072xB
				RCC->AHBENR |= (1 << 18);
			#elif defined STM32G071xx
				RCC->IOPENR |= (1<<1);
            #elif defined STM32G070xx
				RCC->IOPENR |= (1<<1);
			#endif
			GPIOB->MODER &= ~(3 << (pin*2));
			GPIOB->MODER |= (mode << (pin*2));
			break;
		case 'C':
			#ifdef STM32F072xB
				RCC->AHBENR |= (1 << 19);
			#elif defined STM32G071xx
				RCC->IOPENR |= (1<<2);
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

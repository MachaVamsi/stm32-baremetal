/*
 * RCC_config.cpp
 *
 *  Created on: Aug 30, 2026
 *      Author: vamsi
 */


//RCC Base Class
class RCC_Config {
public:
	void enableGPIO(char port){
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
				break;
			case 'B':
				#ifdef STM32F072xB
					RCC->AHBENR |= (1 << 18);
				#elif defined STM32G071xx
					RCC->IOPENR |= (1<<1);
				#elif defined STM32G070xx
					RCC->IOPENR |= (1<<1);
				#endif
				break;
			case 'C':
				#ifdef STM32F072xB
					RCC->AHBENR |= (1 << 19);
				#elif defined STM32G071xx
					RCC->IOPENR |= (1<<2);
				#elif defined STM32G070xx
					RCC->IOPENR |= (1<<2);
				#endif
				break;

			default:
				break;

		    }
	}
	void enableUSART2(){
		RCC->APBENR1 |= (1<<17);
	}
};

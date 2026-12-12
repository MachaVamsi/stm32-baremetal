#include "stm32g0xx.h"
#include "adc.h"
#include "delay.h"

void ADC_init(){
	RCC->APBENR2 |= 1<<20; //enable clock
	if (ADC1->ISR &(1<<0)){
		ADC1->CR |= (1<<1); //Disable if enabled
	}
	ADC1->CR |= (1<<28); // ADC voltage regulator enabled
	delay_ms(1);
	ADC1->CR |= (1<<31); //enable the calibration bit ADCAL
	delay_ms(1);
	while(!(ADC1->ISR & (1<<11))); // wait till end of calibration EOCAL
	ADC1->CR |= (1<<0); // Control Register enabled

}

uint16_t ADC_read(uint8_t ch){
	ADC1_COMMON->CCR |= (1<<22) | (1<<24);
	ADC1->CHSELR = (1<<ch); // channel slection
	ADC1->SMPR = 4; // selected one sample rate 19.5

	ADC1->CR |= (1<<2);
	while(!(ADC1->ISR & (1<<2))); //wait till end EOC


	return ADC1->DR;


}

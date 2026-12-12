#include "stm32g0xx.h"
#include "clock.h"

void pllinit(){
	FLASH->ACR |= (2<<0);
	while((FLASH->ACR & 0x7) !=2);
 RCC->CR &= ~(1<<24);
 while ((RCC->CR & (1<<25))); //wait till PLLRDY  is set

 RCC->PLLCFGR  &= ~(0x7F<<8);
 RCC->PLLCFGR |= (2<<0); // clock source is HSI16
 RCC->PLLCFGR |= (8<<8); // N =8
 RCC->PLLCFGR |= (1<<29); // divided by 2
 RCC->CR |= (1<<24);
 while (!(RCC->CR & (1<<25)));

 RCC->PLLCFGR |= (1<<28); // enable PLLR
 RCC->CFGR |= (2<<0);
}

#include "gpio.h"
#include "i2c.h"
#include "delay.h"

int main(){
	I2C_config();
//	I2C_address(0x3C<<1, 0);
	test_OLED();
	 switchoff_OLED();
	while(1);
}

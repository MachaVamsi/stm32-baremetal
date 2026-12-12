#include "gpio.h"
#include "spi.h"
#include "delay.h"

int main(void)
{
	SPI_init();
	SPI_config();
	init_MAX7219();
#if DisplayTest
	display_test();
#endif

#if MoveLed
	move_led();
#endif
	clear_display();
}

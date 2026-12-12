#include "gpio.h"
#include "uart.h"
#include "clock.h"

int main(void)
{
    /* Loop forever */

	uart_enable_clock();          // your RCC
	gpio_uart_config();   // MODER + AFR

//	uart_send_msg(" before pllinit \r \n");
	pllinit();
	uart_send_msg(" after pllinit \r \n");
	while (1);



}

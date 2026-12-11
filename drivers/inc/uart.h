#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

void uart_enable_clock();
void gpio_uart_config();
void uart_send_char(char c);
void uart_send_msg(char *ptr);
char uart_receive_char();

#endif

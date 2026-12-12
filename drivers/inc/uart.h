#ifndef UART_H
#define UART_H

#include <stdint.h>

extern uint8_t rxBuff[];
extern uint8_t currIdx;

void uart_enable_clock();
void gpio_uart_config();
void uart_send_char(char c);
void uart_send_msg(char *ptr);
char uart_receive_char();

#endif

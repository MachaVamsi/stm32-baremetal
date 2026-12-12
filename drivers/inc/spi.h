#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

void SPI_init();
void SPI_MOSI(uint16_t data);
void SPI_config();
void init_MAX7219();
void move_led();
void display_test();
void clear_display();
#endif

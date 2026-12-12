#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include<stdbool.h>

void I2C_transmit(uint16_t data, bool isdata);
void I2C_address(uint8_t address, uint8_t read_write);
void I2C_config();
void test_OLED();
void display_test();
void clear_display();
void write_ssd(uint8_t byte, uint8_t isData);
void I2C_Write(uint8_t devAddr, uint8_t *data, uint16_t size);
void switchoff_OLED();

#endif

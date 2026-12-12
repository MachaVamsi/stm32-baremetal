// gpio.h
#ifndef GPIO_H        // "if GPIO_H is NOT defined..."
#define GPIO_H        // "...define it now"
#include <stdint.h>
// All your declarations go here
void set_GPIO_mode(char port, uint8_t pin, uint8_t mode);

#endif                // "end of the #ifndef block"

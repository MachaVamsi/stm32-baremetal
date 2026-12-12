#include "stm32g0xx.h"
#include "delay.h"

void delay_ms(uint32_t ms) {
    for (volatile uint32_t i = 0; i < ms * 800; i++) {
        __NOP(); // Simple delay loop for Cortex-M0+
    }
}

# STM32G070 Bare-Metal Driver Library

Register-level peripheral drivers for STM32G070RB (ARM Cortex-M0+).
All drivers from scratch to understand the lower level concepts involved in the peripeheral interaction.

## Peripherals Implemented
| Driver | Features |
|--------|----------|
| GPIO | Multi-port (A/B/C), input/output mode config |
| UART | Polling TX/RX, interrupt-driven  |
| I2C | Master 7-bit addressing, NACK detection, SSD1306 OLED |
| SPI | Master mode, MAX7219 dot-matrix |
| ADC |  channel select, single conversion |

## Hardware
MCU : STM32G070RB
I2C Periphereal: SSD1306 OLED
SPI Peripheral: MAX7219 dot-matrix

## Project Structure
drivers/inc -> has all the header files
drivers/src -> all the driver code withou HAL
app         -> has all the code

## How to Build
Used STM32 CUBE IDE to build and intercat with device. 

## Work
01 with GPIO built pin toggling
02 SPI with dot matrix
03 I2C intercation with OLED

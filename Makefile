APP ?= 01_gpio_led

CC      = arm-none-eabi-gcc
AS      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU = -mcpu=cortex-m0plus -mthumb

CFLAGS  = $(CPU)
CFLAGS += -Wall -g -O0
CFLAGS += -DSTM32G070xx
CFLAGS += -Idrivers/inc
CFLAGS += -Icmsis/Device/ST/STM32G0xx/Include
CFLAGS += -Icmsis/CMSIS/Include
CFLAGS += -ffunction-sections -fdata-sections

LDFLAGS  = $(CPU)
LDFLAGS += -Tstartup/STM32G070RBTX_FLASH.ld
LDFLAGS += --specs=nano.specs
LDFLAGS += --specs=nosys.specs
LDFLAGS += -Wl,--gc-sections

APP_SRC = app/$(APP)/main.c
DRV_SRC = $(wildcard drivers/src/*.c)
STARTUP = startup/startup_stm32g070rbtx.s

BUILD_DIR = build/$(APP)
TARGET    = $(BUILD_DIR)/$(APP)

SOURCES = $(APP_SRC) $(DRV_SRC)
OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SOURCES))
OBJECTS += $(BUILD_DIR)/startup.o

all: $(TARGET).elf size

$(TARGET).elf: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ -o $@ -lgcc

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/startup.o: $(STARTUP)
	@mkdir -p $(dir $@)
	$(AS) $(CPU) -c $< -o $@

size: $(TARGET).elf
	$(SIZE) $<

bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $(TARGET).bin

clean:
	rm -rf build/

.PHONY: all clean size bin

# ============================================================================
# File:        Makefile
# Description: Build bare-metal firmware STM32F103C8T6 (Bluepill) khong dung HAL.
#              Bat bo co canh bao chat chuan MISRA-friendly (-Werror -Wpedantic
#              -Wconversion -Wsign-conversion -Wshadow -Wstrict-prototypes).
# Usage:
#   make          -> Build debug (-O0 -g3) ra build/stm32f103_spi_driver.elf
#   make release  -> Build toi uu (-O2) de kiem tra volatile & canh bao toi uu
#   make flash    -> Nap qua ST-Link bang OpenOCD
#   make clean    -> Xoa thu muc build/
# ============================================================================

TARGET      := stm32f103_spi_driver
BUILD_DIR   := build

CC          := arm-none-eabi-gcc
OBJCOPY     := arm-none-eabi-objcopy
SIZE        := arm-none-eabi-size

# Mac dinh build Debug (-O0 -g3) de soi thanh ghi khi dat breakpoint
OPT         ?= -O0

CFLAGS      := -mcpu=cortex-m3 -mthumb -std=c11 -ffreestanding $(OPT) -g3 \
               -Wall -Wextra -Werror -Wpedantic -Wconversion -Wsign-conversion \
               -Wshadow -Wstrict-prototypes \
               -ffunction-sections -fdata-sections \
               -Idrivers/inc

LDFLAGS     := -mcpu=cortex-m3 -mthumb -Tlinker/stm32f103c8t6.ld \
               -nostdlib -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

LDLIBS      := -lgcc

SRCS        := \
	startup/startup_stm32f103c8.c \
	app/main.c

OBJS        := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS        := $(OBJS:.o=.d)

.PHONY: all release flash clean

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin $(BUILD_DIR)/$(TARGET).hex
	$(SIZE) $(BUILD_DIR)/$(TARGET).elf

release:
	$(MAKE) clean
	$(MAKE) OPT=-O2 all

$(BUILD_DIR)/$(TARGET).elf: $(OBJS) linker/stm32f103c8t6.ld Makefile
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

flash: all
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
		-c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)

# STM32F103C8T6 Bare-Metal Firmware

Bare-metal C11 firmware for STM32F103C8T6 (Bluepill) without HAL.
- `app/main.c`: Application entry point
- `drivers/inc/stm32f103_regs.h`: Register definitions
- `startup/startup_stm32f103c8.c` & `linker/stm32f103c8t6.ld`: Startup & Linker script
## Build & Flash
- `make`: Debug build (`-O0 -g3`)
- `make release`: Release build (`-O2`)
- `make flash`: Flash via ST-Link / OpenOCD
- `make clean`: Remove `build/`

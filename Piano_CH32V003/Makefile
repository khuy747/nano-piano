.DEFAULT_GOAL := build
SHELL := cmd.exe
.SHELLFLAGS := /d /c

TARGET := blink
TARGET_MCU := CH32V003
CH32FUN := vendor/ch32fun/ch32fun
MINICHLINK := vendor/ch32fun/minichlink
PREFIX := .\.tools\xpack-riscv-none-elf-gcc-14.2.0-3\bin\riscv-none-elf
override GENERATED_LD_FILE := blink-link.ld

include $(CH32FUN)/ch32fun.mk

.PHONY: build flash clean memory

flash:
	@if not exist $(TARGET).bin (echo Run Build first. & exit /b 1)
	"$(call fixpath,$(MINICHLINK)/minichlink.exe)" -C linke -w $(TARGET).bin flash -b

clean: cv_clean

memory: build
	$(PREFIX)-size -B $(TARGET).elf
	$(PREFIX)-objdump -t $(TARGET).elf | findstr /R /C:"_ebss$$" /C:"_eusrstack$$"

TARGET = stm32

CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

CPU = -mcpu=cortex-m3
FPU =
FLOAT-ABI =
# MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)
MCU = $(CPU) -mthumb -specs=nosys.specs $(FPU) $(FLOAT-ABI)

C_DEFS = \
-DUSE_STDPERIPH_DRIVER \
-DSTM32F10X_MD

C_INCLUDES = \
-IUSER \
-ISYSTEM \
-ISTM32F10x_StdPeriph_Driver/inc \
-ICMSIS/CM3/CoreSupport \
-ICMSIS/Device/ST/STM32F10x
   
C_SOURCES = \
USER/main.c \
CMSIS/Device/ST/STM32F10x/system_stm32f10x.c \
STM32F10x_StdPeriph_Driver/src/stm32f10x_gpio.c \
STM32F10x_StdPeriph_Driver/src/stm32f10x_rcc.c

ASM_SOURCES = \
CMSIS/startup/startup_stm32f10x_md.s

CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) -Wall -O0 -g

LDSCRIPT = stm32_flash.ld

all: $(TARGET).elf $(TARGET).bin

$(TARGET).elf:
	$(CC) $(CFLAGS) $(C_SOURCES) $(ASM_SOURCES) -T$(LDSCRIPT) -o $@
	$(SIZE) $@

$(TARGET).bin:
	$(OBJCOPY) -O binary $(TARGET).elf $(TARGET).bin

flash:
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program $(TARGET).elf verify reset exit"

clean:
	rm -f *.elf *.bin
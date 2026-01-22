TOOLCHAIN = C:/arm-gcc/bin
CC = "$(TOOLCHAIN)/arm-none-eabi-gcc.exe"
AS = "$(TOOLCHAIN)/arm-none-eabi-gcc.exe" -x assembler-with-cpp
CP = "$(TOOLCHAIN)/arm-none-eabi-objcopy.exe"
SZ = "$(TOOLCHAIN)/arm-none-eabi-size.exe"

PROJECT = ILI9341_Test
BUILD_DIR = build

# Список исходных файлов C
C_SOURCES = \
Core/Src/main.c \
Core/Src/gpio.c \
Core/Src/system_stm32f4xx.c \
Core/Src/stm32f4xx_it.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_cortex.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_gpio.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc_ex.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_spi.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pwr.c \
Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pwr_ex.c

# Ассемблерные файлы
ASM_SOURCES = startup_stm32f429xx.s

# Пути для include
C_INCLUDES = \
-ICore/Inc \
-IDrivers/STM32F4xx_HAL_Driver/Inc \
-IDrivers/STM32F4xx_HAL_Driver/Inc/Legacy \
-IDrivers/CMSIS/Device/ST/STM32F4xx/Include \
-IDrivers/CMSIS/Include

# Флаги компилятора
CFLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS += $(C_INCLUDES) -Og -Wall -fdata-sections -ffunction-sections
CFLAGS += -DUSE_HAL_DRIVER -DSTM32F429xx
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

# Флаги линкера
LDSCRIPT = STM32F429ZITx_FLASH.ld
LDFLAGS = $(CFLAGS) -specs=nosys.specs -T$(LDSCRIPT) -Wl,-Map="$(BUILD_DIR)/$(PROJECT).map" -Wl,--gc-sections

# Объектные файлы
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))
vpath %.s $(sort $(dir $(ASM_SOURCES)))

# Правила сборки
all: $(BUILD_DIR)/$(PROJECT).bin

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/$(PROJECT).elf: $(OBJECTS) $(BUILD_DIR)/startup.o
	$(CC) $(OBJECTS) $(BUILD_DIR)/startup.o $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/startup.o: $(ASM_SOURCES) | $(BUILD_DIR)
	$(AS) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/$(PROJECT).bin: $(BUILD_DIR)/$(PROJECT).elf
	$(CP) -O binary $< $@

$(BUILD_DIR):
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

clean:
	if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"

flash:
	@echo Use STM32CubeProgrammer to flash $(BUILD_DIR)/$(PROJECT).bin

# Включаем зависимости
-include $(wildcard $(BUILD_DIR)/*.d)

.PHONY: all clean flash
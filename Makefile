# STM32F4 AUTOSAR MCAL Makefile
# Standalone MCAL build configuration for STM32F429 Discovery

# Project name
PROJECT = stm32f4_mcal_demo

# Directories
MCAL_DIR = .
BUILD_DIR = build

# Source directories
MCAL_SRC_DIRS = Mcu Port Dio Can Det
EXAMPLE_DIR = examples

# Include directories - MCAL only with minimal CMSIS
INCLUDES = -I$(MCAL_DIR)/include \
           -I$(MCAL_DIR)/cmsis/Include \
           -I$(MCAL_DIR)/cmsis/Device/ST/STM32F4xx/Include

# Source files - MCAL with CAN demo
MCAL_SOURCES = $(foreach dir,$(MCAL_SRC_DIRS),$(wildcard $(MCAL_DIR)/$(dir)/*.c))
EXAMPLE_SOURCES = $(wildcard $(EXAMPLE_DIR)/minimal_can_test.c)
CMSIS_SOURCES = $(MCAL_DIR)/cmsis/Device/ST/STM32F4xx/Source/system_stm32f4xx.c
HAL_SOURCES = $(MCAL_DIR)/stm32f4_hal.c

# Startup file
STARTUP_FILE = $(MCAL_DIR)/startup/startup_stm32f429zitx.s

ALL_SOURCES = $(MCAL_SOURCES) $(EXAMPLE_SOURCES) $(CMSIS_SOURCES) $(HAL_SOURCES)

# Object files
OBJECTS = $(ALL_SOURCES:%.c=$(BUILD_DIR)/%.o)
STARTUP_OBJ = $(STARTUP_FILE:%.s=$(BUILD_DIR)/%.o)

ALL_OBJECTS = $(OBJECTS) $(STARTUP_OBJ)

# Compiler settings
CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# MCU settings
MCU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

# Compiler flags - MCAL only with DEBUG INFO
CFLAGS = $(MCU) $(INCLUDES) -DSTM32F429xx
CFLAGS += -Wall -Wextra -Og -g3 -ffunction-sections -fdata-sections
CFLAGS += -DDEBUG

# Assembly flags
ASFLAGS = $(MCU) -g

# Linker flags - using local linker script
LDFLAGS = $(MCU) -specs=nano.specs -T$(MCAL_DIR)/linker/STM32F429ZITX_FLASH.ld
LDFLAGS += -Wl,--gc-sections -Wl,--print-memory-usage --specs=nosys.specs
LDFLAGS += -Wl,-Map,$(BUILD_DIR)/$(PROJECT).map

# Default target
all: $(BUILD_DIR)/$(PROJECT).elf $(BUILD_DIR)/$(PROJECT).hex $(BUILD_DIR)/$(PROJECT).map

# Build ELF file and generate MAP file
$(BUILD_DIR)/$(PROJECT).elf: $(ALL_OBJECTS)
	@echo "Linking $@"
	@$(CC) $(ALL_OBJECTS) $(LDFLAGS) -o $@
	@$(SIZE) $@
	@echo "Memory map generated: $(BUILD_DIR)/$(PROJECT).map"

# Generate MAP file (created automatically during linking)
$(BUILD_DIR)/$(PROJECT).map: $(BUILD_DIR)/$(PROJECT).elf
	@echo "Map file generated: $@"

# Build HEX file
$(BUILD_DIR)/$(PROJECT).hex: $(BUILD_DIR)/$(PROJECT).elf
	@echo "Creating $@"
	@$(OBJCOPY) -O ihex $< $@

# Compile C files
$(BUILD_DIR)/%.o: %.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# Compile assembly files
$(BUILD_DIR)/%.o: %.s
	@echo "Assembling $<"
	@mkdir -p $(dir $@)
	@$(AS) $(ASFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Phony targets
.PHONY: all clean help info

# Print help
help:
	@echo "STM32F4 AUTOSAR MCAL Build System"
	@echo ""
	@echo "Targets:"
	@echo "  all     - Build ELF and HEX files"
	@echo "  clean   - Remove build files"
	@echo "  help    - Show this help"
	@echo "  info    - Show configuration"
	@echo ""
	@echo "Output files:"
	@echo "  $(BUILD_DIR)/$(PROJECT).elf - ELF executable"
	@echo "  $(BUILD_DIR)/$(PROJECT).hex - HEX file for flashing"
	@echo "  $(BUILD_DIR)/$(PROJECT).map - Memory map file"
	@echo ""
	@echo "Requirements:"
	@echo "  - ARM GCC toolchain (arm-none-eabi-gcc)"
	@echo "  - MCAL modules (MCU, PORT, DIO, CAN)"
	@echo "  - CMSIS for STM32F4"

# Show configuration
info:
	@echo "MCAL Configuration:"
	@echo "  Project: $(PROJECT)"
	@echo "  MCAL Sources: $(MCAL_SOURCES)"
	@echo "  CMSIS Sources: $(CMSIS_SOURCES)"
	@echo "  Include Paths: $(INCLUDES)"
	@echo "  Build Directory: $(BUILD_DIR)"
	@echo "  All Objects: $(ALL_OBJECTS)"

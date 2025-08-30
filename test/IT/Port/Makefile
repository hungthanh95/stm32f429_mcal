# STM32F4 AUTOSAR MCAL - PORT Driver Integration Tests Makefile
# Copyright (C) 2025 STM32F4 Implementation

# Project Configuration
PROJECT_NAME = port_integration_test
TARGET = $(PROJECT_NAME)

# Directories
ROOT_DIR = ../../..
BUILD_DIR = build
SRC_DIR = .
PORT_SRC_DIR = $(ROOT_DIR)/Port
INCLUDE_DIR = $(ROOT_DIR)/include
HAL_DIR = $(ROOT_DIR)/stm32f4_hal
CMSIS_DIR = $(ROOT_DIR)/cmsis
STARTUP_DIR = $(ROOT_DIR)/startup
LINKER_DIR = $(ROOT_DIR)/linker

# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size
AR = $(PREFIX)ar
GDB = $(PREFIX)gdb

# MCU Configuration
MCU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

# Optimization and Debug
OPT = -Og
DEBUG = 1

# C Defines
C_DEFS = \
-DUSE_HAL_DRIVER \
-DSTM32F429xx \
-DINTEGRATION_TEST_BUILD \
-DPORT_DEV_ERROR_DETECT=STD_ON \
-DPORT_SET_PIN_DIRECTION_API=STD_ON \
-DPORT_SET_PIN_MODE_API=STD_ON \
-DPORT_VERSION_INFO_API=STD_ON

# C Includes
C_INCLUDES = \
-I$(SRC_DIR) \
-I$(INCLUDE_DIR) \
-I$(PORT_SRC_DIR) \
-I$(ROOT_DIR)/Det \
-I$(HAL_DIR) \
-I$(CMSIS_DIR)/Include \
-I$(CMSIS_DIR)/Device/ST/STM32F4xx/Include

# C Sources
C_SOURCES = \
$(SRC_DIR)/port_integration_test.c \
$(SRC_DIR)/port_it_suite.c \
$(SRC_DIR)/port_it_utils.c \
$(SRC_DIR)/uart_printf.c \
$(PORT_SRC_DIR)/Port.c \
$(ROOT_DIR)/Det/Det.c \
$(ROOT_DIR)/stm32f4_hal.c

# ASM Sources
ASM_SOURCES = \
$(STARTUP_DIR)/startup_stm32f429zitx.s

# Linker Script
LDSCRIPT = $(LINKER_DIR)/STM32F429ZITX_FLASH.ld

# Libraries
LIBS = -lc -lm -lnosys
LIBDIR = 
LDFLAGS = $(MCU) -specs=nano.specs -T$(LDSCRIPT) $(LIBDIR) $(LIBS) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections

# Compile Flags
ASFLAGS = $(MCU) $(AS_DEFS) $(AS_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

ifeq ($(DEBUG), 1)
CFLAGS += -g -gdwarf-2
endif

# Generate dependency information
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

# Default target
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

# List of objects
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))

# List of ASM program objects
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))
vpath %.s $(sort $(dir $(ASM_SOURCES)))

# Build objects from C sources
$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR) 
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(notdir $(<:.c=.lst)) $< -o $@

# Build objects from ASM sources
$(BUILD_DIR)/%.o: %.s Makefile | $(BUILD_DIR)
	$(AS) -c $(CFLAGS) $< -o $@

# Link
$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

# Generate hex file
$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(CP) -O ihex $< $@
	
# Generate binary file
$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(CP) -O binary -S $< $@

# Create build directory
$(BUILD_DIR):
	mkdir -p $@

# Clean build files
clean:
	-rm -fR $(BUILD_DIR)

# Flash using OpenOCD
flash: $(BUILD_DIR)/$(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $< verify reset exit"

# Flash using STM32CubeProgrammer
flash-stm32: $(BUILD_DIR)/$(TARGET).hex
	STM32_Programmer_CLI.exe -c port=SWD -w $< -v -rst

# Debug with GDB
debug: $(BUILD_DIR)/$(TARGET).elf
	$(GDB) -ex "target extended-remote localhost:3333" $<

# Start OpenOCD server
openocd:
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

# Run integration tests (requires hardware)
test: flash
	@echo "Integration tests flashed to board. Monitor serial output for results."

# Build and run quick test suite
quick-test: all
	@echo "Quick integration test build completed. Flash manually to run tests."

# Build different test configurations
test-basic: C_DEFS += -DIT_PORT_ENABLE_BASIC_ONLY=1
test-basic: all

test-hardware: C_DEFS += -DIT_PORT_ENABLE_HARDWARE_TESTS=1
test-hardware: all

test-performance: C_DEFS += -DIT_PORT_ENABLE_PERFORMANCE_TESTS=1
test-performance: all

# Static analysis
analyze:
	@echo "Running static analysis..."
	cppcheck --enable=all --std=c99 $(C_SOURCES)

# Code formatting
format:
	@echo "Formatting code..."
	clang-format -i $(C_SOURCES) $(SRC_DIR)/*.h

# Generate documentation
docs:
	@echo "Generating documentation..."
	doxygen Doxyfile

# Dependencies
-include $(wildcard $(BUILD_DIR)/*.d)

# Special targets
.PHONY: all clean flash flash-stm32 debug openocd test quick-test test-basic test-hardware test-performance analyze format docs

# Help target
help:
	@echo "STM32F4 PORT Driver Integration Tests Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  all              - Build all targets (default)"
	@echo "  clean            - Clean build directory"
	@echo "  flash            - Flash using OpenOCD"
	@echo "  flash-stm32      - Flash using STM32CubeProgrammer"
	@echo "  debug            - Start GDB debug session"
	@echo "  openocd          - Start OpenOCD server"
	@echo "  test             - Build and flash integration tests"
	@echo "  quick-test       - Build tests without flashing"
	@echo "  test-basic       - Build with basic tests only"
	@echo "  test-hardware    - Build with hardware tests enabled"
	@echo "  test-performance - Build with performance tests enabled"
	@echo "  analyze          - Run static code analysis"
	@echo "  format           - Format source code"
	@echo "  docs             - Generate documentation"
	@echo "  help             - Show this help message"
	@echo ""
	@echo "Debug options:"
	@echo "  DEBUG=1          - Enable debug symbols (default)"
	@echo "  DEBUG=0          - Disable debug symbols"
	@echo ""
	@echo "Optimization options:"
	@echo "  OPT=-O0          - No optimization"
	@echo "  OPT=-Og          - Debug optimization (default)"
	@echo "  OPT=-O2          - Release optimization"

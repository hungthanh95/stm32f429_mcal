# AUTOSAR Port Unit Tests Makefile
# Clean build system with build directory

# Configuration
TARGET = port_unit_tests.exe
BUILD_DIR = build
CXX = g++
CC = gcc

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -g -O0
CFLAGS = -std=c99 -Wall -g -O0 -DUNIT_TEST_BUILD

# Google Test
GTEST_LIBS = -lgtest -lgtest_main -lpthread

# Include paths
INCLUDES = -I. -I../../../include

# AUTOSAR defines
DEFINES = -DPORT_DEV_ERROR_DETECT=1 \
          -DPORT_SET_PIN_DIRECTION_API=1 \
          -DPORT_SET_PIN_MODE_API=1 \
          -DPORT_VERSION_INFO_API=1 \
          -DSTD_ON=1 -DSTD_OFF=0 \
          -DTRUE=1 -DFALSE=0 \
          -DE_OK=0x00U -DE_NOT_OK=0x01U \
          -DSTM32F4_HAL_H \
          -DUNIT_TEST_BUILD

# Source files
SOURCES = test_port.cpp mock_stm32f4_hal.cpp mock_det.cpp ../../../Port/Port.c

# Object files in build directory
OBJECTS = $(BUILD_DIR)/test_port.o $(BUILD_DIR)/mock_stm32f4_hal.o $(BUILD_DIR)/mock_det.o $(BUILD_DIR)/Port.o

# Phony targets
.PHONY: all build test clean help report

# Default target
all: $(TARGET)

# Create build directory
$(BUILD_DIR):
	-mkdir $(BUILD_DIR) 2>nul

# Build executable in UT folder using objects from build folder
$(TARGET): $(BUILD_DIR) $(OBJECTS)
	@echo Linking $(TARGET)...
	$(CXX) -o $@ $(OBJECTS) $(GTEST_LIBS)

# Compile C++ files to build directory
$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	@echo Compiling $<...
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(DEFINES) -c $< -o $@

# Compile Port.c to build directory
$(BUILD_DIR)/Port.o: ../../../Port/Port.c | $(BUILD_DIR)
	@echo Compiling Port.c...
	$(CC) $(CFLAGS) $(INCLUDES) $(DEFINES) -c $< -o $@

# Run tests
test: $(TARGET)
	@echo Running tests...
	$(TARGET)

# Generate test reports
report: $(TARGET)
	@echo Generating test reports...
	$(TARGET) --gtest_output=xml:test_results.xml
	$(TARGET) --gtest_output=json:test_results.json
	$(TARGET) > test_summary.txt 2>&1
	@echo Reports generated: test_results.xml, test_results.json, test_summary.txt

# Clean build directory and executable
clean:
	-rmdir /s /q $(BUILD_DIR) 2>nul
	-del /q $(TARGET) 2>nul
	-del /q test_results.xml test_results.json test_summary.txt 2>nul
	@echo Clean completed

# Help
help:
	@echo AUTOSAR Port Unit Tests
	@echo Targets:
	@echo   all     - Build executable
	@echo   test    - Build and run tests  
	@echo   report  - Generate XML/JSON/TXT reports
	@echo   clean   - Clean build files and reports
	@echo   help    - Show this help

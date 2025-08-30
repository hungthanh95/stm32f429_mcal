# STM32F4 AUTOSAR MCAL - PORT Driver Integration Tests

## Overview

This directory contains comprehensive Integration Tests (IT) for the PORT driver module of the STM32F4 AUTOSAR MCAL implementation. These tests verify the correct hardware integration and functionality on the STM32F429 Discovery Board.

## Test Structure

### Files Description

- **`port_integration_test.c`** - Main integration test file with complete test suite
- **`port_it_suite.c`** - Organized test suite with categorized test cases
- **`port_it_suite.h`** - Test suite header and declarations
- **`port_it_config.h`** - Test configuration and definitions
- **`port_it_utils.c`** - Test utility functions and helpers
- **`port_it_utils.h`** - Test utility headers and macros
- **`Makefile`** - Build configuration for integration tests
- **`README.md`** - This documentation file

## Test Categories

### 1. Basic API Tests (`IT_PORT_CAT_BASIC`)
- `Port_Init()` functionality
- `Port_SetPinDirection()` basic operations
- `Port_RefreshPortDirection()` functionality
- `Port_SetPinMode()` basic operations
- `Port_GetVersionInfo()` verification

### 2. Hardware Tests (`IT_PORT_CAT_HARDWARE`)
- LED control (Green LED - PG13, Red LED - PG14)
- Button reading (User Button - PA0)
- Pin toggle operations
- Multiple pin simultaneous operations
- LED blink patterns

### 3. Advanced Tests (`IT_PORT_CAT_ADVANCED`)
- Runtime direction changes
- Runtime mode changes
- Configuration persistence
- Communication pin setup (CAN, UART)
- Performance measurements

### 4. Error Handling Tests (`IT_PORT_CAT_ERROR_HANDLING`)
- Invalid pin ID handling
- Uninitialized driver usage
- NULL pointer parameter handling
- Invalid mode/direction parameters

### 5. Integration Tests (`IT_PORT_CAT_INTEGRATION`)
- Hardware integration scenarios
- Multi-module interactions
- System-level functionality

## Hardware Requirements

### STM32F429 Discovery Board Components Used

| Component | Pin | Usage |
|-----------|-----|-------|
| LD4 (Green LED) | PG13 | Output test, visual feedback |
| LD3 (Red LED) | PG14 | Output test, pattern testing |
| User Button B1 | PA0 | Input test, user interaction |
| CAN1_RX | PA11 | Communication pin testing |
| CAN1_TX | PA12 | Communication pin testing |
| USART1_TX | PA9 | Communication pin testing |
| USART1_RX | PA10 | Communication pin testing |

### Additional Test Pins
- PA1, PA2 - General purpose test pins
- PB0, PC0 - Additional GPIO test pins

## Test Execution

### Running All Tests
```c
IT_Port_TestResult_t result = IT_Port_RunAllTests();
```

### Running Specific Categories
```c
// Run only basic tests
IT_Port_TestResult_t result = IT_Port_RunCategoryTests(IT_PORT_CAT_BASIC);

// Run hardware tests
IT_Port_TestResult_t result = IT_Port_RunCategoryTests(IT_PORT_CAT_HARDWARE);
```

### Test Configuration
```c
IT_Port_TestConfig_t config = {
    .enabledCategories = IT_PORT_CAT_BASIC | IT_PORT_CAT_HARDWARE,
    .verboseOutput = TRUE,
    .hardwareLoopback = FALSE,
    .manualVerification = TRUE,
    .maxExecutionTimeMs = 10000
};
IT_Port_Utils_SetConfig(&config);
```

## Build Instructions

### Prerequisites
- STM32F4 HAL Library
- ARM GCC Toolchain
- Make utility
- OpenOCD (for flashing)

### Building Tests
```bash
# Build integration tests
cd test/IT/Port
make clean
make

# Flash to board
make flash
```

### Build Configuration
The tests can be built with different configurations:

```makefile
# Enable debug output
CFLAGS += -DDEBUG_OUTPUT=1

# Enable performance measurements
CFLAGS += -DENABLE_PERFORMANCE_TESTS=1

# Set test timeout
CFLAGS += -DIT_PORT_MAX_TEST_DURATION_MS=15000
```

## Test Results Interpretation

### Expected Output Format
```
===== PORT DRIVER INTEGRATION TEST SUITE =====

--- Running: Port_Init_Valid ---
[PASS] Port_Init_Valid: Port_Init with valid configuration

--- Running: LED_Basic ---
[PASS] LED_Basic: Basic LED functionality

...

=====================================
    PORT INTEGRATION TEST SUMMARY    
=====================================
Total Tests:     23
Passed:          22
Failed:          1
Skipped:         0
Execution Time:  5420 ms
Success Rate:    95.7%
=====================================
```

### Success Criteria
- All basic API tests must pass
- Hardware tests should pass with actual hardware
- Error handling tests must demonstrate proper error detection
- Performance tests should meet timing requirements

## Manual Verification Tests

Some tests require manual verification:

1. **Button Test**: User must press the button when prompted
2. **LED Visual Test**: User should observe LED behavior
3. **Hardware Connectivity**: Visual confirmation of pin operations

## Troubleshooting

### Common Issues

1. **Hardware Not Found**
   - Verify STM32F429 Discovery Board connection
   - Check USB cable and drivers
   - Ensure proper power supply

2. **Test Timeouts**
   - Increase `IT_PORT_MAX_TEST_DURATION_MS`
   - Check hardware response times
   - Verify clock configuration

3. **LED Tests Failing**
   - Verify LED connections on board
   - Check if LEDs are functioning manually
   - Confirm pin mapping matches board revision

4. **Button Tests Failing**
   - Check button mechanical functionality
   - Verify pull-up/pull-down configuration
   - Test button with multimeter

### Debug Options

Enable verbose output for detailed test information:
```c
IT_Port_TestConfig_t config = IT_Port_Utils_GetConfig();
config.verboseOutput = TRUE;
IT_Port_Utils_SetConfig(&config);
```

## Integration with CI/CD

### Automated Testing
For continuous integration, tests can be configured to run automatically:

```bash
# Run tests with timeout and XML output
./port_integration_test --timeout=30 --output=junit.xml
```

### Test Categories for CI
- Basic API tests (always run)
- Error handling tests (always run)
- Hardware tests (run on hardware-enabled runners)
- Performance tests (run for performance regression detection)

## Compliance

### AUTOSAR Compliance
These integration tests verify compliance with:
- AUTOSAR SWS Port Driver R22-11
- AUTOSAR development error detection requirements
- AUTOSAR configuration management principles

### Safety Requirements
- Tests verify error detection mechanisms
- Hardware safety features are validated
- Configuration integrity is ensured

## Future Enhancements

1. **Extended Hardware Tests**
   - More communication protocols (SPI, I2C)
   - Analog pin testing (ADC)
   - PWM functionality testing

2. **Automated Hardware Verification**
   - Loopback testing capabilities
   - External test fixture integration
   - Automated hardware discovery

3. **Performance Benchmarking**
   - Pin switching frequency measurements
   - Memory usage analysis
   - Power consumption testing

4. **Test Coverage Analysis**
   - Code coverage reporting
   - Requirements traceability
   - Test gap analysis

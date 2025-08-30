# STM32F4 AUTOSAR MCAL - MCU Driver Integration Tests

## Overview

This directory contains comprehensive Integration Tests (IT) for the MCU driver module of the STM32F4 AUTOSAR MCAL implementation. These tests verify the correct hardware integration and functionality on the STM32F429 Discovery Board, focusing on clock management, reset handling, and low power modes.

## Test Structure

### Files Description

- **`mcu_integration_test.c`** - Main integration test file with complete test suite
- **`mcu_it_suite.c`** - Organized test suite with categorized test cases
- **`mcu_it_suite.h`** - Test suite header and declarations
- **`uart_printf.c`** - UART implementation for printf output
- **`uart_printf.h`** - UART printf header
- **`Makefile`** - Build configuration for integration tests
- **`README.md`** - This documentation file

## Test Categories

### 1. Basic API Tests
- `Mcu_Init()` functionality
- `Mcu_InitClock()` basic operations
- `Mcu_GetResetReason()` verification
- `Mcu_ClearResetFlags()` functionality
- `Mcu_GetVersionInfo()` verification

### 2. Clock Management Tests
- Clock initialization with different configurations
- Clock frequency verification
- Clock switching scenarios
- PLL configuration testing
- HSE/HSI clock source testing

### 3. Reset Handling Tests
- Reset reason detection
- Reset flag clearing
- Different reset types (power-on, external, watchdog, etc.)
- Reset persistence verification

### 4. Low Power Mode Tests
- Sleep mode entry/exit
- Stop mode functionality
- Standby mode testing
- Wake-up source verification
- Power consumption validation

### 5. Error Handling Tests
- Invalid clock configuration handling
- Uninitialized driver usage
- NULL pointer parameter handling
- Invalid mode parameters
- Development error detection

### 6. Hardware Integration Tests
- System clock verification
- HAL tick functionality
- Peripheral clock enabling
- Hardware reset scenarios
- Real-time clock integration

## Hardware Requirements

### STM32F429 Discovery Board Components Used

| Component | Usage |
|-----------|-------|
| HSE Crystal | External clock source testing |
| LSE Crystal | RTC and low power mode testing |
| User Button B1 | Wake-up source for low power tests |
| System Clock | Clock frequency verification |
| Reset Pin | External reset testing |

### Clock Sources Tested
- HSI (High Speed Internal) - 16MHz
- HSE (High Speed External) - 8MHz crystal
- PLL output frequencies
- System clock distribution

## Test Execution

### Running All Tests
```c
int main(void) {
    // Tests are executed automatically in main()
    return 0; // or 1 for failures
}
```

### Test Configuration
Tests can be configured through preprocessor defines:

```c
// Enable/disable specific test categories
#define MCU_IT_ENABLE_LOWPOWER_TESTS    STD_ON
#define MCU_IT_ENABLE_HARDWARE_TESTS    STD_ON
#define MCU_IT_ENABLE_ERROR_TESTS       STD_ON

// Test timing configuration
#define MCU_IT_CLOCK_TEST_TIMEOUT       1000U
#define MCU_IT_DELAY_TEST_DURATION      500U
#define MCU_IT_RESET_TEST_DELAY         3000U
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
cd test/IT/Mcu
make clean
make

# Flash to board
make flash
```

### Build Configurations
```bash
# Basic tests only
make test-basic

# Hardware integration tests
make test-hardware

# Low power mode tests
make test-lowpower
```

## Test Results Interpretation

### Expected Output Format
```
=== MCU Driver Integration Tests ===
Testing on STM32F429 Discovery Board

--- Testing SysTick and HAL Tick ---
Initial tick: 0
Tick after delay: 1234
Tick after HAL_Delay(100): 1334
Elapsed time: 100 ms
[PASS] SysTick and HAL tick functionality

--- Testing Mcu_Init ---
[PASS] Mcu_Init basic functionality
[PASS] Mcu_Init with NULL pointer handled

...

=== Test Results ===
PASSED: 15
FAILED: 0
TOTAL:  15

ALL TESTS PASSED!
```

### Success Criteria
- All basic API tests must pass
- Clock management tests should verify correct frequencies
- Reset handling tests must detect proper reset reasons
- Low power tests should demonstrate mode transitions
- Error handling tests must show proper DET integration

## Manual Verification Tests

Some tests require manual verification:

1. **Clock Frequency Test**: Monitor system clock frequency
2. **Low Power Mode Test**: Observe current consumption changes
3. **Reset Test**: Verify reset behavior (commented out by default)
4. **Wake-up Test**: Test wake-up from low power modes

## Troubleshooting

### Common Issues

1. **Clock Tests Failing**
   - Verify crystal oscillator connections
   - Check clock source availability
   - Confirm PLL configuration parameters

2. **Low Power Tests Failing**
   - Check wake-up source configuration
   - Verify interrupt setup for wake-up
   - Monitor power supply during mode transitions

3. **Reset Tests Failing**
   - Check RCC register access
   - Verify reset flag handling
   - Confirm reset source detection

4. **UART Output Not Working**
   - Verify UART pin connections (PA9/PA10)
   - Check baud rate configuration
   - Confirm UART clock enabling

### Debug Options

Enable verbose output for detailed test information:
```c
#define DEBUG_OUTPUT 1
```

## Integration with CI/CD

### Automated Testing
For continuous integration, tests can be configured to run automatically:

```bash
# Run tests with specific configuration
make test-hardware
make flash
# Monitor serial output for results
```

### Test Categories for CI
- Basic API tests (always run)
- Error handling tests (always run)
- Clock management tests (always run)
- Hardware integration tests (run on hardware-enabled runners)
- Low power tests (run for power management validation)

## Compliance

### AUTOSAR Compliance
These integration tests verify compliance with:
- AUTOSAR SWS MCU Driver R22-11
- AUTOSAR development error detection requirements
- AUTOSAR clock management specifications
- AUTOSAR low power mode requirements

### Safety Requirements
- Tests verify error detection mechanisms
- Clock safety features are validated
- Reset handling integrity is ensured
- Low power mode safety is confirmed

## Test Coverage

### MCU Driver APIs Tested
- [x] Mcu_Init()
- [x] Mcu_InitClock()
- [x] Mcu_GetResetReason()
- [x] Mcu_ClearResetFlags()
- [x] Mcu_PerformReset()
- [x] Mcu_GetVersionInfo()
- [x] Mcu_SetMode()
- [x] Mcu_GetPllStatus() (stub)
- [x] Mcu_DistributePllClock() (stub)

### Hardware Features Tested
- [x] System clock configuration
- [x] PLL setup and verification
- [x] Reset reason detection
- [x] Low power mode transitions
- [x] HAL tick functionality
- [x] UART communication

## Future Enhancements

1. **Extended Clock Tests**
   - More PLL configurations
   - Clock domain synchronization
   - Peripheral clock testing

2. **Advanced Low Power Tests**
   - Deep sleep mode testing
   - Backup domain preservation
   - Wake-up latency measurements

3. **Performance Benchmarking**
   - Clock switching time measurements
   - Reset recovery time analysis
   - Power mode transition timing

4. **Automated Hardware Verification**
   - External clock source validation
   - Power consumption measurement
   - Temperature impact testing

## Usage Examples

### Basic Test Execution
```c
#include "mcu_integration_test.h"

int main(void) {
    // Initialize HAL
    HAL_Init();

    // Run all tests
    run_mcu_integration_tests();

    return 0;
}
```

### Custom Test Configuration
```c
const Mcu_It_ConfigType customConfig = {
    .testTimeout = 2000,           // 2 second timeout
    .enableHardwareTests = TRUE,
    .enableErrorDetection = TRUE,
    .enableLowPowerTests = FALSE   // Skip low power tests
};

Mcu_It_Init(&customConfig);
```

This comprehensive test suite ensures the MCU driver meets all AUTOSAR requirements and functions correctly on the STM32F429 hardware platform.

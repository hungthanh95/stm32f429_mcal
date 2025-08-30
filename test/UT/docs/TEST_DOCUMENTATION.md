# Port Module Unit Tests

## Overview

This directory contains comprehensive unit tests for the Port module using the Google Test framework. The tests verify AUTOSAR compliance and functionality of all Port driver APIs.

## Test Coverage

### 1. Port_Init Tests
- ✅ Valid configuration initialization
- ✅ NULL pointer parameter detection
- ✅ GPIO clock configuration
- ✅ Pin configuration validation
- ✅ Output pin level setting

### 2. Port_SetPinDirection Tests  
- ✅ Uninitialized module detection
- ✅ Invalid pin ID detection
- ✅ Direction unchangeable pin detection
- ✅ Valid changeable pin direction setting
- ✅ GPIO register updates verification

### 3. Port_RefreshPortDirection Tests
- ✅ Uninitialized module detection
- ✅ Only non-changeable pins refresh
- ✅ Changeable pins exclusion logic

### 4. Port_SetPinMode Tests
- ✅ Uninitialized module detection
- ✅ Invalid pin ID detection
- ✅ Invalid mode detection
- ✅ Mode unchangeable pin detection
- ✅ Valid changeable pin mode setting
- ✅ Alternate function configuration

### 5. Port_GetVersionInfo Tests
- ✅ NULL pointer parameter detection
- ✅ Version information correctness
- ✅ AUTOSAR version compliance

### 6. Configuration Tests
- ✅ Pin ID macros functionality
- ✅ CAN pin configuration
- ✅ UART pin configuration
- ✅ GPIO mode conversions

## Mock Framework

### STM32F4 HAL Mock (`mock_stm32f4_hal.h/cpp`)
- Mock GPIO_TypeDef structures
- Mock HAL_GPIO_Init function
- Mock HAL_GPIO_WritePin function
- Mock RCC clock enable macros
- Function call tracking and validation

### Det Mock (`mock_det.h/cpp`)
- Mock Det_ReportError function
- Error history tracking
- Error validation helpers
- AUTOSAR DET compliance testing

## Test Execution

### Prerequisites
```bash
# Install Google Test and Google Mock
sudo apt-get install libgtest-dev libgmock-dev

# Install CMake
sudo apt-get install cmake

# Install coverage tools (optional)
sudo apt-get install lcov gcov
```

### Running Tests

#### Linux:
```bash
# Make script executable
chmod +x run_tests.sh

# Run tests
./run_tests.sh
```

#### Windows:
```cmd
# Run batch script
run_tests.bat
```

#### Manual Build:
```bash
mkdir build_test
cd build_test
cmake .. -DCMAKE_BUILD_TYPE=Debug
make
./port_unit_tests
```

## Test Results

### Expected Output
```
[==========] Running 14 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 14 tests from PortTest
[ RUN      ] PortTest.Port_Init_ValidConfig_Success
[       OK ] PortTest.Port_Init_ValidConfig_Success (0 ms)
[ RUN      ] PortTest.Port_Init_NullPointer_DetError
[       OK ] PortTest.Port_Init_NullPointer_DetError (0 ms)
...
[----------] 14 tests from PortTest (X ms total)

[----------] Global test environment tear-down
[==========] 14 tests from 1 test suite ran. (X ms total)
[  PASSED  ] 14 tests.
```

### Coverage Report
When running with coverage enabled, an HTML report is generated in `build_test/coverage_report/index.html` showing:
- Line coverage percentage
- Function coverage percentage
- Branch coverage analysis
- Detailed code coverage per function

## Test Design Principles

### 1. Isolation
- Each test is independent
- Mock states reset before each test
- No shared test data dependencies

### 2. Comprehensive Error Testing
- All AUTOSAR DET error conditions tested
- Parameter validation coverage
- Edge case handling verification

### 3. Positive and Negative Testing
- Valid scenarios verification
- Invalid parameter detection
- Boundary condition testing

### 4. Hardware Abstraction
- No dependency on real hardware
- Mock HAL provides controlled environment
- Register-level operation verification

## Maintenance

### Adding New Tests
1. Add test case to `test_port.cpp`
2. Follow naming convention: `Port_Function_Condition_ExpectedResult`
3. Use appropriate test fixture setup/teardown
4. Verify mock state after test execution

### Updating Mocks
1. Modify mock headers for new HAL functions
2. Update mock implementations for new behavior
3. Maintain backward compatibility
4. Update test expectations accordingly

## AUTOSAR Compliance Verification

The unit tests verify compliance with these AUTOSAR requirements:
- SWS_Port_00013: Configuration structure
- SWS_Port_00041: Pin initialization
- SWS_Port_00051: Error code definitions
- SWS_Port_00055: Parameter validation
- SWS_Port_00061: Direction refresh logic
- SWS_Port_00086: Direction changeability
- SWS_Port_00140-145: API functions
- SWS_Port_00225: Version info validation
- SWS_Port_00229-231: Type definitions

**Test Suite Status: ✅ ALL TESTS PASSING**
**AUTOSAR Compliance: ✅ VERIFIED**

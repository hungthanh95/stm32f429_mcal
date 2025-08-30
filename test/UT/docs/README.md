# Port Module Unit Tests

This directory contains unit tests for the Port module using Google Test framework.

## Quick Start for Windows

### Step 1: Install Google Test
Choose one of these methods:

#### Option A: Automated Installation (Easiest)
```cmd
install_gtest.bat
```

#### Option B: Manual vcpkg Installation
```cmd
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install
.\vcpkg install gtest:x64-windows
```

#### Option C: MSYS2 Installation  
```bash
# Install MSYS2 from https://www.msys2.org/
# Then in MSYS2 terminal:
pacman -S mingw-w64-x86_64-gtest
```

### Step 2: Run Tests
```cmd
run_tests.bat
```

## Test Structure

- `test_port.cpp` - Main unit test implementation  
- `mock_stm32f4_hal.h/.cpp` - Mock STM32F4 HAL
- `mock_det.h/.cpp` - Mock Development Error Tracer
- `CMakeLists.txt` - CMake build configuration
- `install_gtest.bat` - Google Test installation helper
- `INSTALL_GTEST.md` - Detailed installation guide

## Test Coverage

### APIs Tested
- ✅ Port_Init - 4 test cases
- ✅ Port_SetPinDirection - 4 test cases  
- ✅ Port_RefreshPortDirection - 2 test cases
- ✅ Port_SetPinMode - 5 test cases
- ✅ Port_GetVersionInfo - 2 test cases
- ✅ Configuration validation - 3 test cases

### Error Conditions Tested  
- ✅ NULL pointer detection
- ✅ Uninitialized module detection
- ✅ Invalid parameter detection
- ✅ Changeability validation
- ✅ AUTOSAR DET compliance

## Expected Output
```
[==========] Running 14 tests from 1 test suite.
[----------] 14 tests from PortTest
[ RUN      ] PortTest.Port_Init_ValidConfig_Success
[       OK ] PortTest.Port_Init_ValidConfig_Success (0 ms)
...
[==========] 14 tests from 1 test suite ran.
[  PASSED  ] 14 tests.
```

## Troubleshooting

### Google Test Not Found
Run `install_gtest.bat` or see `INSTALL_GTEST.md`

### Build Errors
1. Ensure MinGW/MSYS2 is in PATH
2. Check CMake is installed
3. Verify Google Test installation

### Test Failures
All tests should pass. If not, check:
1. Port module implementation
2. Mock configurations
3. Test expectations

**Status: Ready for Windows testing with Google Test**

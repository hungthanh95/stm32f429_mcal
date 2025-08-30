# AUTOSAR Port Driver Unit Tests - Clean Build System

## Tổng quan
Thư mục này chứa unit tests cho AUTOSAR Port Driver module với:
- 20 test cases bao phủ tất cả APIs
- Mock framework cho STM32F4 HAL và DET
- Clean build system với build directory

## Cấu trúc build mới
```
UT/
├── build/                    # Object files (.o)
│   ├── test_port.o
│   ├── mock_*.o
│   └── Port.o
├── port_unit_tests.exe       # Executable trong UT folder
├── Makefile                  # Clean build system
└── source files (.cpp, .h)
```

## Kết quả hiện tại
- ✅ **15/20 tests PASSED** (75% success rate)
- ❌ **5/20 tests FAILED** (cần fix)
- ✅ Clean build system hoạt động ổn định

## Cách sử dụng nhanh

### 1. Chạy tests đơn giản
```bash
run_simple.bat
```

### 2. Sử dụng Makefile
```bash
# Build và run tests
mingw32-make test

# Build only
mingw32-make all

# Clean build
mingw32-make clean

# Xem help
mingw32-make help
```

## Files quan trọng

### Core files (không xóa)
- `test_port.cpp` - 20 unit test cases
- `mock_stm32f4_hal.cpp/h` - Mock STM32F4 HAL
- `mock_det.cpp/h` - Mock DET module
- `Makefile` - Clean build system
- `run_simple.bat` - Script chạy tests

### Build output
- `build/` - Object files directory
- `port_unit_tests.exe` - Executable in UT folder
- `Makefile_stable` - Backup Makefile

## Build đã được clean
Folder đã được dọn dẹp hoàn toàn:
- ✅ Object files được tách ra `build/` directory
- ✅ Executable tạo trong UT folder  
- ✅ Xóa tất cả Makefile thừa
- ✅ Clean build system đơn giản

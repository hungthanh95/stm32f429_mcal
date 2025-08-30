# STM32F4 AUTOSAR MCAL Unit Tests

Comprehensive unit testing framework for STM32F4 AUTOSAR MCAL modules using Google Test.

## 📁 Folder Structure

```
test/UT/
├── Makefile_new              # Main Makefile with module selection
├── modules/                  # Individual module test directories
│   ├── Port/                # Port driver tests
│   │   └── test_port.cpp
│   ├── Can/                 # CAN driver tests
│   │   └── test_can.cpp
│   ├── Dio/                 # DIO driver tests
│   │   └── test_dio.cpp
│   └── Mcu/                 # MCU driver tests
│       └── test_mcu.cpp
├── common/                   # Shared test components
│   ├── mocks/               # Mock implementations
│   │   ├── mock_det.h
│   │   ├── mock_det.cpp
│   │   ├── mock_stm32f4_hal.h
│   │   └── mock_stm32f4_hal.cpp
│   └── utils/               # Test utilities
├── build/                   # Build artifacts
│   └── modules/            # Module-specific builds
├── reports/                 # Test reports and coverage
└── scripts/                # Utility scripts
    ├── install_gtest.bat
    ├── generate_reports.bat
    └── run_all_tests.bat
```

## 🚀 Quick Start

### Prerequisites
- GCC/G++ compiler
- Google Test framework
- Make utility

### Install Google Test
```bash
make install-gtest
```

### Run Tests

**Test specific module:**
```bash
# Test Port module (default)
make

# Test specific module
make MODULE=Can
make MODULE=Dio
make MODULE=Mcu
```

**Test all modules:**
```bash
make test-all
```

**Individual module tests:**
```bash
make test-port
make test-can
make test-dio
make test-mcu
```

## 📊 Reports and Analysis

**Generate HTML reports:**
```bash
make html-report
```

**Generate coverage reports:**
```bash
make coverage-report
```

**Generate all reports:**
```bash
make reports
```

## 🧪 Available Test Modules

| Module | Description | Status |
|--------|-------------|---------|
| **Port** | GPIO Port Driver | ✅ Complete |
| **Can** | CAN Controller Driver | 🚧 In Progress |
| **Dio** | Digital I/O Driver | 📝 Planned |
| **Mcu** | Microcontroller Unit Driver | 📝 Planned |

## 📋 Available Commands

```bash
# Help and information
make help                    # Show all available commands
make list-modules           # List available test modules

# Building and testing
make [MODULE=<name>]        # Build and test specified module
make test-<module>          # Test specific module
make test-all              # Test all modules

# Cleaning
make clean                 # Clean all build artifacts
make clean-<module>        # Clean specific module

# Reports
make reports              # Generate all reports
make html-report          # Generate HTML test report
make coverage-report      # Generate coverage report
```

## 🏗️ Adding New Module Tests

To add tests for a new module (e.g., `Spi`):

1. **Create module directory:**
   ```bash
   mkdir modules/Spi
   ```

2. **Create test file:**
   ```cpp
   // modules/Spi/test_spi.cpp
   #include <gtest/gtest.h>
   #include "../../common/mocks/mock_stm32f4_hal.h"
   #include "../../common/mocks/mock_det.h"
   
   extern "C" {
       #include "Spi.h"
   }
   
   class SpiTest : public ::testing::Test {
       // Test implementation
   };
   ```

3. **Add to Makefile:**
   - Add `Spi` to `AVAILABLE_MODULES`
   - Add `test-spi` target
   - Add `clean-spi` target

## 🔧 Mock Framework

The test framework provides comprehensive mocks for:

- **HAL Layer** (`mock_stm32f4_hal`):
  - GPIO operations
  - Clock management
  - Register access
  - Interrupt handling

- **Det Module** (`mock_det`):
  - Error reporting
  - Development error detection
  - Error tracking and verification

## 📈 Test Coverage

Each module test suite includes:

- ✅ **API Validation Tests** - Parameter validation and error detection
- ✅ **Functional Tests** - Core functionality verification
- ✅ **Hardware Abstraction Tests** - HAL integration testing
- ✅ **Error Handling Tests** - Det error reporting verification
- ✅ **Configuration Tests** - Module configuration validation

## 🛠️ Development Workflow

1. **Write Tests First** (TDD approach)
2. **Run Specific Module Tests** during development
3. **Generate Reports** for analysis
4. **Run All Tests** before commit
5. **Check Coverage** to ensure completeness

## 📝 Examples

**Test Port module with detailed output:**
```bash
make MODULE=Port
```

**Run all tests and generate reports:**
```bash
make test-all && make reports
```

**Clean and rebuild specific module:**
```bash
make clean-can && make test-can
```

## 🐛 Troubleshooting

**Google Test not found:**
```bash
make install-gtest
```

**Compilation errors:**
- Check include paths in Makefile
- Verify module source files exist
- Ensure mock files are up to date

**Test failures:**
- Check test reports in `reports/` directory
- Review HTML test output
- Verify mock expectations match implementation

## 📞 Support

For questions or issues:
1. Check test documentation in `reports/`
2. Review individual module test files
3. Consult AUTOSAR specification for expected behavior

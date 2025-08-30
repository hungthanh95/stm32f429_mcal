@echo off
REM STM32F4 AUTOSAR MCAL - PORT Driver Integration Tests Build Script
REM Copyright (C) 2025 STM32F4 Implementation

echo ===== PORT Driver Integration Tests Build Script =====

REM Check if make is available
where make >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Make utility not found in PATH
    echo Please install GNU Make or MSYS2
    pause
    exit /b 1
)

REM Check if ARM GCC toolchain is available
where arm-none-eabi-gcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: ARM GCC toolchain not found in PATH
    echo Please install ARM GCC toolchain for embedded development
    pause
    exit /b 1
)

echo Toolchain check: OK

REM Parse command line arguments
set BUILD_TYPE=all
set FLASH_BOARD=no
set RUN_TESTS=no

:parse_args
if "%~1"=="" goto end_parse
if /i "%~1"=="clean" set BUILD_TYPE=clean
if /i "%~1"=="basic" set BUILD_TYPE=test-basic
if /i "%~1"=="hardware" set BUILD_TYPE=test-hardware
if /i "%~1"=="performance" set BUILD_TYPE=test-performance
if /i "%~1"=="flash" set FLASH_BOARD=yes
if /i "%~1"=="test" set RUN_TESTS=yes
shift
goto parse_args
:end_parse

echo Build configuration: %BUILD_TYPE%

REM Clean previous build if requested
if /i "%BUILD_TYPE%"=="clean" (
    echo Cleaning build directory...
    make clean
    echo Clean completed
    goto end
)

REM Build the project
echo Building PORT Integration Tests...
echo.

make %BUILD_TYPE%

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Build failed!
    pause
    exit /b 1
)

echo.
echo Build completed successfully!

REM Flash to board if requested
if /i "%FLASH_BOARD%"=="yes" (
    echo.
    echo Flashing to STM32F429 Discovery Board...
    
    REM Try STM32CubeProgrammer first, then OpenOCD
    where STM32_Programmer_CLI.exe >nul 2>nul
    if %ERRORLEVEL% EQU 0 (
        echo Using STM32CubeProgrammer...
        make flash-stm32
    ) else (
        echo STM32CubeProgrammer not found, trying OpenOCD...
        where openocd >nul 2>nul
        if %ERRORLEVEL% EQU 0 (
            make flash
        ) else (
            echo ERROR: Neither STM32CubeProgrammer nor OpenOCD found
            echo Please install one of these tools to flash the board
            pause
            exit /b 1
        )
    )
    
    if %ERRORLEVEL% NEQ 0 (
        echo ERROR: Flashing failed!
        pause
        exit /b 1
    )
    
    echo Flashing completed successfully!
)

REM Run tests if requested
if /i "%RUN_TESTS%"=="yes" (
    echo.
    echo ===== RUNNING INTEGRATION TESTS =====
    echo.
    echo Tests have been flashed to the board.
    echo Please monitor the serial output for test results.
    echo.
    echo Expected serial port settings:
    echo   - Baud rate: 115200
    echo   - Data bits: 8
    echo   - Stop bits: 1
    echo   - Parity: None
    echo   - Flow control: None
    echo.
    echo You can use a terminal program like:
    echo   - PuTTY
    echo   - Tera Term
    echo   - Arduino Serial Monitor
    echo   - VS Code Serial Monitor extension
    echo.
    echo Press any key to continue...
    pause >nul
)

:end
echo.
echo ===== Available Commands =====
echo   build.bat           - Build all tests
echo   build.bat clean     - Clean build directory
echo   build.bat basic     - Build basic tests only
echo   build.bat hardware  - Build hardware tests
echo   build.bat performance - Build performance tests
echo   build.bat flash     - Build and flash to board
echo   build.bat test      - Build, flash, and run tests
echo.
echo ===== Manual Make Commands =====
echo   make help          - Show detailed help
echo   make debug         - Start debug session
echo   make analyze       - Run static analysis
echo.

if /i "%BUILD_TYPE%"=="all" (
    echo Build completed. Use 'build.bat flash test' to flash and run tests.
)

pause

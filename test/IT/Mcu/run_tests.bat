@echo off
REM STM32F4 AUTOSAR MCAL - MCU Driver Integration Tests Runner
REM Copyright (C) 2025 STM32F4 Implementation

echo STM32F4 MCU Driver Integration Tests Runner
echo ===========================================

REM Check if in correct directory
if not exist "Makefile" (
    echo ERROR: Makefile not found. Please run from test/IT/Mcu directory.
    pause
    exit /b 1
)

REM Clean previous build
echo Cleaning previous build...
make clean

REM Build integration tests
echo Building MCU integration tests...
make

if errorlevel 1 (
    echo ERROR: Build failed!
    pause
    exit /b 1
)

echo Build completed successfully!

REM Ask user if they want to flash
echo.
set /p choice="Do you want to flash the tests to the board? (y/n): "
if /i "%choice%"=="y" (
    echo Flashing to board...
    make flash

    if errorlevel 1 (
        echo ERROR: Flash failed!
        pause
        exit /b 1
    )

    echo.
    echo ===========================================
    echo Tests flashed successfully!
    echo Connect to serial port to see test results.
    echo Default UART: 115200 baud, PA9(TX)/PA10(RX)
    echo ===========================================
) else (
    echo.
    echo Tests built but not flashed.
    echo Use 'make flash' to flash manually.
)

echo.
echo Available make targets:
echo   make clean      - Clean build files
echo   make            - Build tests
echo   make flash      - Flash to board
echo   make test       - Build and flash
echo   make debug      - Start GDB debug session
echo   make openocd    - Start OpenOCD server
echo.

pause

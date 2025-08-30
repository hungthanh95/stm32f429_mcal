@echo off
REM Google Test Installation Script for Windows - MSYS2 at D:\msys64
REM Copyright (C) 2025 STM32F4 Implementation

echo ========================================
echo Google Test Installation for Windows
echo Using MSYS2 at D:\msys64
echo ========================================
echo.

REM Check if MSYS2 exists at D:\msys64
if not exist "D:\msys64\usr\bin\pacman.exe" (
    echo ERROR: MSYS2 not found at D:\msys64
    echo.
    echo Please ensure MSYS2 is installed at D:\msys64
    echo Download from: https://www.msys2.org/
    echo.
    pause
    exit /b 1
)

echo MSYS2 found at D:\msys64
echo Installing Google Test via MSYS2...
echo.

echo Installing Google Test and dependencies...
D:\msys64\usr\bin\pacman.exe -S --noconfirm mingw-w64-x86_64-gtest
D:\msys64\usr\bin\pacman.exe -S --noconfirm mingw-w64-x86_64-cmake
D:\msys64\usr\bin\pacman.exe -S --noconfirm mingw-w64-x86_64-toolchain

if %errorlevel% equ 0 (
    echo.
    echo ========================================
    echo Google Test installed successfully!
    echo ========================================
    echo.
    echo Installation complete at: D:\msys64\mingw64
    echo.
    echo To verify installation:
    echo   D:\msys64\mingw64\bin\pkg-config --exists gtest
    echo.
    echo You can now run the tests:
    echo   run_tests.bat
    echo.
) else (
    echo.
    echo ERROR: Installation failed!
    echo.
    echo Please try manual installation:
    echo 1. Open MSYS2 terminal
    echo 2. Run: pacman -S mingw-w64-x86_64-gtest
    echo 3. Run: pacman -S mingw-w64-x86_64-cmake
    echo 4. Run: pacman -S mingw-w64-x86_64-toolchain
    echo.
)

pause

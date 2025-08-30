@echo off
REM Enhanced test runner for Port Module Unit Tests  
REM Copyright (C) 2025 STM32F4 Implementation

echo === Port Module Unit Tests Build Script ===

REM Set MSYS2 path
set MSYS2_PATH=D:\msys64\mingw64\bin
set PATH=%MSYS2_PATH%;%PATH%

REM Check if Google Test is installed via MSYS2
echo Checking Google Test installation...

"D:\msys64\mingw64\bin\pkg-config.exe" --exists gtest 2>nul
if %errorlevel% equ 0 (
    echo Google Test found via MSYS2
    goto build_tests
)

REM Google Test not found
echo.
echo ERROR: Google Test not found in MSYS2!
echo.
echo Please install Google Test using MSYS2:
echo   1. Open MSYS2 terminal
echo   2. Run: pacman -S mingw-w64-x86_64-gtest
echo   3. Run: pacman -S mingw-w64-x86_64-cmake
echo.
echo Or run the automated installer:
echo   install_gtest.bat
echo.
pause
exit /b 1

:build_tests
echo.
echo Using enhanced Makefile build system...
echo.

REM Use the enhanced Makefile
mingw32-make info
echo.
echo Building and running tests...
mingw32-make test

echo.
echo === Build and Test Summary ===
if exist build\test_results.xml (
    echo ✓ Test results: build\test_results.xml
)
if exist build\port_unit_tests.exe (
    echo ✓ Executable: build\port_unit_tests.exe
)

echo.
echo For more build options, use:
echo   build.bat help
echo   mingw32-make -f Makefile_simple help

pause

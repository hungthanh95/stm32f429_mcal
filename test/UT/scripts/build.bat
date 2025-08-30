@echo off
REM Enhanced build script for Port Module Unit Tests
REM Copyright (C) 2025 STM32F4 Implementation

setlocal enabledelayedexpansion

REM Set window title
title STM32F4 AUTOSAR Port Module - Unit Tests

REM Parse command line arguments
set "ACTION=%1"
if "%ACTION%"=="" set "ACTION=help"

REM Color definitions (if supported)
set "GREEN="
set "RED="
set "YELLOW="
set "BLUE="
set "NC="

echo.
echo ============================================
echo   STM32F4 AUTOSAR Port Module Unit Tests
echo ============================================
echo.

REM Check if MSYS2 is available
if not exist "D:\msys64\mingw64\bin\gcc.exe" (
    echo ERROR: MSYS2 not found at D:\msys64
    echo Please install MSYS2 and Google Test first.
    echo.
    echo Run: install_gtest.bat
    echo.
    pause
    exit /b 1
)

REM Set MSYS2 in PATH
set "PATH=D:\msys64\mingw64\bin;%PATH%"

REM Execute the requested action
if /i "%ACTION%"=="help" goto show_help
if /i "%ACTION%"=="build" goto build
if /i "%ACTION%"=="test" goto test
if /i "%ACTION%"=="quick" goto quick_test
if /i "%ACTION%"=="clean" goto clean
if /i "%ACTION%"=="rebuild" goto rebuild
if /i "%ACTION%"=="coverage" goto coverage
if /i "%ACTION%"=="info" goto info
if /i "%ACTION%"=="debug" goto debug

REM Default action
goto build

:build
echo [BUILD] Building Port Module Unit Tests...
mingw32-make -f Makefile_simple build
if %errorlevel% equ 0 (
    echo.
    echo [SUCCESS] Build completed successfully!
    echo.
    echo Next steps:
    echo   Run tests: build.bat test
    echo   Quick test: build.bat quick
    echo   Help: build.bat help
) else (
    echo.
    echo [ERROR] Build failed! Check output above for errors.
)
goto end

:test
echo [TEST] Running full test suite with XML report...
mingw32-make -f Makefile_simple test
if %errorlevel% equ 0 (
    echo.
    echo [SUCCESS] All tests completed!
    if exist build\test_results.xml (
        echo Test results saved to: build\test_results.xml
    )
) else (
    echo.
    echo [WARNING] Some tests may have failed. Check output above.
)
goto end

:quick_test
echo [QUICK-TEST] Running tests without XML output...
mingw32-make -f Makefile_simple quick-test
goto end

:clean
echo [CLEAN] Removing build artifacts...
mingw32-make -f Makefile_simple clean
echo [SUCCESS] Clean completed!
goto end

:rebuild
echo [REBUILD] Clean and rebuild everything...
mingw32-make -f Makefile_simple rebuild
if %errorlevel% equ 0 (
    echo [SUCCESS] Rebuild completed successfully!
) else (
    echo [ERROR] Rebuild failed!
)
goto end

:coverage
echo [COVERAGE] Running tests with coverage analysis...
mingw32-make -f Makefile_simple coverage
goto end

:info
echo [INFO] Showing build environment information...
mingw32-make -f Makefile_simple info
goto end

:debug
echo [DEBUG] Showing detailed build configuration...
mingw32-make -f Makefile_simple debug
goto end

:show_help
echo Usage: build.bat [action]
echo.
echo Available actions:
echo   build     - Build the test executable (default)
echo   test      - Build and run all tests with XML report
echo   quick     - Build and run tests without XML report  
echo   clean     - Remove all build artifacts
echo   rebuild   - Clean and rebuild everything
echo   coverage  - Run tests with coverage analysis
echo   info      - Show build environment information
echo   debug     - Show detailed build configuration
echo   help      - Show this help message
echo.
echo Examples:
echo   build.bat            (build only)
echo   build.bat test       (build and test)
echo   build.bat quick      (quick test)
echo   build.bat rebuild    (clean rebuild)
echo.
echo Files generated:
echo   build\port_unit_tests.exe    - Test executable
echo   build\test_results.xml       - Test results (XML format)
echo.
goto end

:end
echo.
if not "%ACTION%"=="help" (
    echo Type "build.bat help" for more options
)
pause

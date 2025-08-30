@echo off
REM ====================================================================================================
REM STM32F4 AUTOSAR MCAL Unit Tests - Windows Wrapper Script
REM Copyright (C) 2025 STM32F4 Implementation
REM ====================================================================================================

setlocal enabledelayedexpansion

REM Check if make is available
where make >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: 'make' command not found. Please install make utility.
    echo You can install it via:
    echo   - MinGW/MSYS2: pacman -S make
    echo   - Chocolatey: choco install make
    echo   - Manual: Download from GNU Make website
    pause
    exit /b 1
)

REM Parse command line arguments
set "MODULE="
set "TARGET="
set "SHOW_HELP=0"

:parse_args
if "%~1"=="" goto end_parse
if "%~1"=="help" set "SHOW_HELP=1"
if "%~1"=="-h" set "SHOW_HELP=1"
if "%~1"=="--help" set "SHOW_HELP=1"
if "%~1"=="-m" (
    shift
    set "MODULE=%~1"
)
if "%~1"=="--module" (
    shift  
    set "MODULE=%~1"
)
if "%~1"=="test-all" set "TARGET=test-all"
if "%~1"=="test-port" set "TARGET=test-port"
if "%~1"=="test-can" set "TARGET=test-can"
if "%~1"=="test-dio" set "TARGET=test-dio"
if "%~1"=="test-mcu" set "TARGET=test-mcu"
if "%~1"=="clean" set "TARGET=clean"
if "%~1"=="reports" set "TARGET=reports"
if "%~1"=="list-modules" set "TARGET=list-modules"
shift
goto parse_args
:end_parse

REM Show help if requested
if %SHOW_HELP%==1 (
    echo STM32F4 AUTOSAR MCAL Unit Tests - Windows Wrapper
    echo ================================================
    echo.
    echo Usage: %~n0 [options] [target]
    echo.
    echo Options:
    echo   -m, --module MODULE   Specify module to test (Port, Can, Dio, Mcu)
    echo   -h, --help           Show this help message
    echo.
    echo Targets:
    echo   test-all             Run tests for all modules
    echo   test-port            Run Port module tests
    echo   test-can             Run Can module tests  
    echo   test-dio             Run Dio module tests
    echo   test-mcu             Run Mcu module tests
    echo   clean                Clean all build artifacts
    echo   reports              Generate HTML and coverage reports
    echo   list-modules         List available modules
    echo   help                 Show detailed help from Makefile
    echo.
    echo Examples:
    echo   %~n0                          # Test Port module (default)
    echo   %~n0 -m Can                   # Test Can module
    echo   %~n0 test-all                 # Test all modules
    echo   %~n0 clean                    # Clean everything
    echo   %~n0 reports                  # Generate reports
    echo.
    exit /b 0
)

REM Build the make command
set "MAKE_CMD=make -f Makefile_new"

if not "%MODULE%"=="" (
    set "MAKE_CMD=!MAKE_CMD! MODULE=%MODULE%"
)

if not "%TARGET%"=="" (
    set "MAKE_CMD=!MAKE_CMD! %TARGET%"
)

echo Running: !MAKE_CMD!
echo.

REM Execute the make command
!MAKE_CMD!

if %errorlevel% neq 0 (
    echo.
    echo Build/Test failed with error code %errorlevel%
    pause
    exit /b %errorlevel%
)

echo.
echo Operation completed successfully!
pause

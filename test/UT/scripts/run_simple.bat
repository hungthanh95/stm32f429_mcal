@echo off
REM Simple test runner for AUTOSAR Port Unit Tests
REM Clean build system with build directory

echo ====================================
echo AUTOSAR Port Unit Tests
echo ====================================
echo.

REM Check if executable exists, if not build it
if not exist "port_unit_tests.exe" (
    echo Executable not found, building...
    mingw32-make all
    if %errorlevel% neq 0 (
        echo Build failed!
        pause
        exit /b 1
    )
)

REM Run the tests
echo Running unit tests...
echo ------------------------------------
port_unit_tests.exe

REM Show results summary  
echo.
echo ====================================
echo Build Structure:
echo   Objects: build/ directory
echo   Executable: UT/ directory
echo ====================================
echo.
echo Commands:
echo   mingw32-make test   - Build and run
echo   mingw32-make clean  - Clean build
echo   mingw32-make help   - Show help
echo.
pause

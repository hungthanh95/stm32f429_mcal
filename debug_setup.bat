@echo off
echo Setting up debugging environment for STM32F429 Discovery...

REM Check if OpenOCD is available
where openocd >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: OpenOCD not found in PATH
    echo Please install OpenOCD or add it to PATH
    echo Download from: https://github.com/xpack-dev-tools/openocd-xpack/releases
    pause
    exit /b 1
)

REM Check if arm-none-eabi-gdb is available  
where arm-none-eabi-gdb >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: arm-none-eabi-gdb not found in PATH
    echo GCC ARM toolchain is required for debugging
    pause
    exit /b 1
)

echo.
echo =============================================================
echo  STM32F429 Discovery Debug Setup Ready
echo =============================================================
echo.
echo 1. Connect STM32F429 Discovery to PC via USB (ST-LINK)
echo 2. Open two terminals:
echo.
echo    Terminal 1 - Start OpenOCD server:
echo    ^> openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
echo.
echo    Terminal 2 - Start GDB session:
echo    ^> arm-none-eabi-gdb build/stm32f4_mcal_demo.elf
echo    ^> (gdb) target remote localhost:3333
echo    ^> (gdb) monitor reset halt
echo    ^> (gdb) load
echo    ^> (gdb) break main
echo    ^> (gdb) continue
echo.
echo 3. Use GDB commands to debug:
echo    - step / stepi (step into)
echo    - next / nexti (step over) 
echo    - continue (run)
echo    - print variable_name
echo    - info registers
echo    - backtrace
echo.
pause

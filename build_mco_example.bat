@echo off
REM STM32F4 AUTOSAR MCAL - MCO Example Build Script
REM Copyright (C) 2025 STM32F4 Implementation

echo STM32F4 MCO (Main Clock Output) Example Builder
echo ==============================================

REM Check if in correct directory
if not exist "examples\mco_example.c" (
    echo ERROR: mco_example.c not found in examples directory.
    echo Please run from the project root directory.
    pause
    exit /b 1
)

REM Create build directory
if not exist "build" mkdir build

REM Set toolchain path (adjust if needed)
set PREFIX=arm-none-eabi-
set CC=%PREFIX%gcc
set AS=%PREFIX%gcc -x assembler-with-cpp
set CP=%PREFIX%objcopy
set SZ=%PREFIX%size

REM MCU flags
set MCU=-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

REM Compilation flags
set C_DEFS=-DUSE_HAL_DRIVER -DSTM32F429xx -DINTEGRATION_TEST_BUILD -DMCU_DEV_ERROR_DETECT=STD_ON -DMCU_VERSION_INFO_API=STD_ON -DDET_ENABLED=STD_ON

set C_INCLUDES=-Iinclude -IDet -Istm32f4_hal -Icmsis/Include -Icmsis/Device/ST/STM32F4xx/Include -Iexamples

set CFLAGS=%MCU% %C_DEFS% %C_INCLUDES% -Og -Wall -fdata-sections -ffunction-sections -g -gdwarf-2 -MMD -MP -MF

REM Linker
set LIBS=-lc -lm -lnosys
set LDSCRIPT=linker/STM32F429ZITX_FLASH.ld
set LDFLAGS=%MCU% -specs=nano.specs -T%LDSCRIPT% %LIBS% -Wl,-Map=build/mco_example.map,--cref -Wl,--gc-sections

echo Building MCO example...

REM Compile source files
echo Compiling mco_example.c...
%CC% -c %CFLAGS% examples/mco_example.c -o build/mco_example.o

echo Compiling Mcu.c...
%CC% -c %CFLAGS% Mcu/Mcu.c -o build/Mcu.o

echo Compiling Det.c...
%CC% -c %CFLAGS% Det/Det.c -o build/Det.o

echo Compiling stm32f4_hal.c...
%CC% -c %CFLAGS% stm32f4_hal.c -o build/stm32f4_hal.o

echo Compiling uart_printf.c...
%CC% -c %CFLAGS% test/IT/Mcu/uart_printf.c -o build/uart_printf.o

echo Compiling startup_stm32f429zitx.s...
%AS% -c %MCU% startup/startup_stm32f429zitx.s -o build/startup_stm32f429zitx.o

REM Link
echo Linking...
%CC% build/mco_example.o build/Mcu.o build/Det.o build/stm32f4_hal.o build/uart_printf.o build/startup_stm32f429zitx.o %LDFLAGS% -o build/mco_example.elf

REM Generate binary files
echo Generating binary files...
%CP% -O ihex build/mco_example.elf build/mco_example.hex
%CP% -O binary build/mco_example.elf build/mco_example.bin

REM Show size
echo.
echo Build complete! Size information:
%SZ% build/mco_example.elf

echo.
echo Generated files:
echo - build/mco_example.elf
echo - build/mco_example.hex
echo - build/mco_example.bin

echo.
echo To flash the example:
echo 1. Using OpenOCD:
echo    openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program build/mco_example.elf verify reset exit"
echo.
echo 2. Using STM32CubeProgrammer:
echo    STM32_Programmer_CLI.exe -c port=SWD -w build/mco_example.hex -v -rst
echo.
echo 3. Connect oscilloscope to:
echo    - PA8 (MCO1) for various clock outputs
echo    - PC9 (MCO2) for HSE/2 output
echo.
echo Expected frequencies:
echo - HSI: 16MHz on PA8
echo - PLL/4: ~25MHz on PA8
echo - HSE/2: 4MHz on PC9

pause

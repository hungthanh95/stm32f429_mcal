@echo off
echo Flashing STM32F429 Discovery...

REM Build first
@REM make clean
@REM make

REM Check if build successful
if not exist "build\stm32f4_mcal_demo.hex" (
    echo Build failed! No HEX file found.
    pause
    exit /b 1
)

echo Build successful! Output files:
echo   - build\stm32f4_mcal_demo.elf (ELF executable)
echo   - build\stm32f4_mcal_demo.hex (HEX for flashing)
echo   - build\stm32f4_mcal_demo.map (Memory map)
echo.

REM Flash using STM32CubeProgrammer
echo Flashing HEX file...
"D:\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe" -c port=SWD -w build\stm32f4_mcal_demo.hex -v -rst

if %ERRORLEVEL% EQU 0 (
    echo Flashing successful!
) else (
    echo Flashing failed!
)

pause

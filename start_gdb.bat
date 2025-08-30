@echo off
echo Starting GDB debug session...
echo Make sure OpenOCD is running in another terminal first!
echo.

arm-none-eabi-gdb -x gdbinit

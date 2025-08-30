@echo off
echo Starting OpenOCD server for STM32F429 Discovery...
echo.
echo Keep this terminal open while debugging
echo OpenOCD will provide GDB server on port 3333
echo.

openocd -f openocd.cfg

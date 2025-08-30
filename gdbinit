# GDB initialization script for STM32F429 debugging
set confirm off
set pagination off

# Connect to OpenOCD
target remote localhost:3333

# Load symbols and program
file build/stm32f4_mcal_demo.elf
monitor reset halt
load

# Set useful breakpoints
break main
break Error_Handler
break HardFault_Handler if $pc != 0

# Enable pretty printing
set print pretty on

# Useful aliases
define reset_and_run
  monitor reset halt
  load
  continue
end

define step_main
  break main
  continue
  clear main
end

echo \n=================================================
echo   STM32F429 GDB Debug Session Ready
echo =================================================
echo Available commands:
echo   step_main     - Break at main and start debugging
echo   reset_and_run - Reset MCU and restart program  
echo   step/stepi    - Step into (C level / ASM level)
echo   next/nexti    - Step over (C level / ASM level)
echo   continue      - Run until next breakpoint
echo   info locals   - Show local variables
echo   info registers - Show CPU registers
echo   backtrace     - Show call stack
echo =================================================\n

# Start debugging
step_main

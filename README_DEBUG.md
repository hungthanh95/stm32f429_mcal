# STM32F429 AUTOSAR MCAL - VSCode Debug Setup

## Prerequisites

1. **Install VSCode Extensions:**
   - Cortex-Debug (marus25.cortex-debug) - REQUIRED
   - C/C++ (ms-vscode.cpptools) - REQUIRED
   - ARM (dan-c-underwood.arm) - Optional but helpful
   - Hex Editor (ms-vscode.hexeditor) - Optional

2. **Install Tools:**
   - ARM GCC Toolchain (arm-none-eabi-gcc)
   - OpenOCD
   - STM32CubeProgrammer (alternative)

## Quick Start Debug

### Method 1: VSCode Integrated Debug (Recommended)

1. **Open this folder in VSCode**
2. **Install recommended extensions** (VSCode will prompt)
3. **Connect STM32F429 Discovery** via USB
4. **Press F5** or go to Run → Start Debugging
5. **Select "Debug STM32F429 Discovery"**

VSCode will automatically:
- Build the project
- Start OpenOCD
- Flash the firmware
- Break at main()
- Show peripheral registers

### Method 2: Command Line Debug

1. **Terminal 1 - Start OpenOCD:**
   ```bash
   start_openocd.bat
   ```

2. **Terminal 2 - Start GDB:**
   ```bash
   start_gdb.bat
   ```

## Debug Features

### 🔧 Breakpoints
- Click left margin to set breakpoints
- Conditional breakpoints: Right-click → Add Conditional Breakpoint
- Logpoints: Right-click → Add Logpoint

### 📊 Variables & Registers
- **Variables panel**: See local variables and their values
- **Watch panel**: Add expressions to monitor
- **Peripheral registers**: Cortex-Debug shows STM32 peripherals (RCC, GPIO, etc.)

### 🎯 Step Controls
- **F10**: Step Over (next line)
- **F11**: Step Into (enter function)
- **Shift+F11**: Step Out (exit function)
- **F5**: Continue

### 📈 Memory & Disassembly
- **View → Command Palette → "Cortex-Debug: View Memory"**
- **View → Command Palette → "Cortex-Debug: View Disassembly"**

## Debug Configurations

### 1. Debug STM32F429 Discovery
- **Purpose**: Full debug session with reset
- **Use case**: Debug from main(), step through code
- **Automatic**: Build → Flash → Reset → Break at main()

### 2. Flash STM32F429 Discovery  
- **Purpose**: Just flash and run (no debug)
- **Use case**: Quick firmware update
- **Automatic**: Build → Flash → Reset → Run

### 3. Attach to STM32F429 (Running)
- **Purpose**: Debug already running firmware
- **Use case**: Debug crash or analyze running system
- **No reset**: Attaches to current state

## Debugging Strategy for MCAL Issue

### Current Problem: Green LED blinks 2x then hangs

**Debug Steps:**
1. **Set breakpoint at main()** - Verify entry
2. **Step through Mcu_Init()** - Check if it completes
3. **Step through Mcu_InitClock()** - Watch for crashes
4. **Monitor RCC registers** - Check clock configuration
5. **Watch simple_delay()** - See if delay loop hangs

**Key Breakpoints to Set:**
```c
main()                    // Entry point
Mcu_Init()               // MCU initialization  
Mcu_InitClock()          // Clock configuration
simple_delay()           // Delay function
Error_Handler()          // Error handler
HardFault_Handler()      // Hard fault
```

**Registers to Monitor:**
- **RCC**: Clock control registers
- **GPIOG**: LED control registers  
- **SCB**: System control block
- **PC**: Program counter
- **SP**: Stack pointer

## Troubleshooting

### OpenOCD Connection Issues
```bash
# Check if ST-LINK detected
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "init; targets; exit"
```

### GDB Connection Issues
```bash
# Manual GDB connection
arm-none-eabi-gdb build/stm32f4_mcal_demo.elf
(gdb) target remote localhost:3333
```

### Build Issues
```bash
# Clean build
make clean && make
```

## Tips

- **Use SWO trace** for printf-style debugging
- **Monitor peripheral registers** in real-time
- **Set data breakpoints** to catch register changes
- **Use memory view** to inspect stack/heap
- **Check call stack** when crashed

## Success Criteria

When debugging is working correctly, you should see:
1. **Breakpoint hits at main()**
2. **Step through code line by line**
3. **Variable values updating**
4. **Peripheral registers accessible**
5. **No connection errors**

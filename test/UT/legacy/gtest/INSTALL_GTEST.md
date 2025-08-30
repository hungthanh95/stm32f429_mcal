# Google Test Installation Guide for Windows

## Method 1: Using vcpkg (Recommended)

### Step 1: Install vcpkg
```cmd
# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Integrate with Visual Studio (optional)
.\vcpkg integrate install
```

### Step 2: Install Google Test
```cmd
# Install gtest for x64-windows
.\vcpkg install gtest:x64-windows

# Install gtest for x86-windows (if needed)
.\vcpkg install gtest:x86-windows

# Install gmock as well
.\vcpkg install gmock:x64-windows
```

### Step 3: Set Environment Variables
Add to your system PATH or set in your terminal:
```cmd
set VCPKG_ROOT=C:\path\to\vcpkg
set CMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake
```

## Method 2: Using MSYS2 (Alternative)

### Step 1: Install MSYS2
Download and install MSYS2 from: https://www.msys2.org/

### Step 2: Install Google Test via pacman
```bash
# Update package database
pacman -Syu

# Install Google Test
pacman -S mingw-w64-x86_64-gtest

# Install additional tools
pacman -S mingw-w64-x86_64-cmake
pacman -S mingw-w64-x86_64-make
```

### Step 3: Add MSYS2 to PATH
Add to Windows PATH: `C:\msys64\mingw64\bin`

## Method 3: Build from Source (Manual)

### Step 1: Download Google Test
```cmd
git clone https://github.com/google/googletest.git
cd googletest
```

### Step 2: Build with CMake
```cmd
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_INSTALL_PREFIX=C:\googletest
mingw32-make
mingw32-make install
```

### Step 3: Set Environment Variables
```cmd
set GTEST_ROOT=C:\googletest
set GTEST_DIR=C:\googletest
```

## Verification

Test if Google Test is properly installed:
```cmd
# Check if pkg-config can find gtest
pkg-config --cflags --libs gtest

# Or check if libraries exist
dir C:\vcpkg\installed\x64-windows\lib\*gtest*
```

## Next Steps

After installation, you can:
1. Update CMakeLists.txt with proper paths
2. Run the unit tests using the provided scripts
3. Verify all tests pass

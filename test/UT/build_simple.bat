@echo off
REM Ensure MSYS2 MinGW toolchain is first in PATH to avoid GnuWin32/Anaconda conflicts
set "OLDPATH=%PATH%"
set "PATH=D:\msys64\mingw64\bin;%PATH%"
where g++
where mingw32-make

REM Build using the pinned toolchain and Makefile_nogtest
mingw32-make -f Makefile_nogtest test-simple

REM Restore PATH if needed
set "PATH=%OLDPATH%"

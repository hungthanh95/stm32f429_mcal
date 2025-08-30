@echo off
REM Run Unit Tests for a specific module (currently supports: Port, Dio)
REM Usage: run_UT.bat Port [gtest]
REM        run_UT.bat Port gtest  (use Google Test framework)
REM        run_UT.bat Port        (use simple framework)
setlocal
pushd %~dp0

if "%~1"=="" goto :usage
set "MODULE=%~1"
set "FRAMEWORK=%~2"

REM Pin MSYS2 MinGW toolchain (adjust if installed elsewhere)
set "TOOLCHAIN_DIR=D:\msys64\mingw64\bin"
if not exist "%TOOLCHAIN_DIR%\g++.exe" (
  echo [ERROR] g++.exe not found at %TOOLCHAIN_DIR%
  echo Update TOOLCHAIN_DIR inside run_UT.bat to your MSYS2 path.
  popd & endlocal & exit /b 1
)

set "OLDPATH=%PATH%"
set "PATH=%TOOLCHAIN_DIR%;%PATH%"

if /I "%MODULE%"=="Port" (
  if /I "%FRAMEWORK%"=="gtest" (
    echo [INFO] Running UT for module: Port (Google Test)
    "%TOOLCHAIN_DIR%\mingw32-make.exe" -f Makefile_gtest TOOLCHAIN_DIR=%TOOLCHAIN_DIR% test-port
  ) else (
    echo [INFO] Running UT for module: Port (Simple Test)
    "%TOOLCHAIN_DIR%\mingw32-make.exe" -f Makefile_nogtest TOOLCHAIN_DIR=%TOOLCHAIN_DIR% test-simple
  )
  set "RC=%ERRORLEVEL%"
  set "PATH=%OLDPATH%"
  popd & endlocal & exit /b %RC%
) else (
  if /I "%MODULE%"=="Dio" (
    echo [INFO] Running UT for module: Dio
    "%TOOLCHAIN_DIR%\mingw32-make.exe" -f Makefile_nogtest TOOLCHAIN_DIR=%TOOLCHAIN_DIR% test-dio
    set "RC=%ERRORLEVEL%"
    set "PATH=%OLDPATH%"
    popd & endlocal & exit /b %RC%
  ) else (
    echo [ERROR] Unsupported module: %MODULE%
    echo Supported modules: 
    echo   Port      - use simple framework
    echo   Port gtest - use Google Test framework  
    echo   Dio       - use simple framework
    set "PATH=%OLDPATH%"
    popd & endlocal & exit /b 2
  )
)

:usage
echo Usage: run_UT.bat MODULE [FRAMEWORK]
echo.
echo Examples:
echo   run_UT.bat Port        - Run Port tests with simple framework
echo   run_UT.bat Port gtest  - Run Port tests with Google Test framework
echo   run_UT.bat Dio         - Run Dio tests with simple framework
popd
endlocal
exit /b 1

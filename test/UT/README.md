# STM32F4 MCAL Unit Tests (UT)

A tidy, modular UT setup for AUTOSAR MCAL on Windows (MSYS2 MinGW). Default path uses a simple test framework (no Google Test) to avoid toolchain/DLL issues.

## Quick start

- Build & run simple tests (Port):

```cmd
run_UT.bat Port
```

- Build & run simple tests (Dio):

```cmd
run_UT.bat Dio
```

- Clean build outputs (keep reports):

```cmd
clean_ut.bat
```

- Clean all (including reports):

```cmd
clean_all_ut.bat
```

## Structure

- `Makefile_nogtest`: Single makefile for simple tests; pinned to MSYS2 MinGW toolchain.
- `run_UT.bat`: Main interface to build and run tests by module (Port, Dio)
- `modules/`
  - `Port/` – `simple_test.cpp` (active, 5 tests passing)
  - `Dio/` – `simple_test.cpp` (active, 2 tests)
  - `Can/`, `Mcu/` – `simple_test.cpp` (stubs ready for implementation)
- `common/mocks/` – canonical mocks for DET and STM32F4 HAL
- `scripts/` – report generators and utility scripts
- `docs/` – final documentation and test specifications
- `legacy/` – archived makefiles, gtest installers, old tests/mocks
- `reports/` – generated test reports (if any)

## Build details

By default, the makefile uses the MSYS2 MinGW toolchain at `D:/msys64/mingw64/bin` and links only against mocks + target module sources.

- Run directly with mingw make:

```cmd
D:\msys64\mingw64\bin\mingw32-make.exe -f Makefile_nogtest test-simple
```

- Override toolchain path if your MSYS2 is elsewhere:

```cmd
mingw32-make -f Makefile_nogtest TOOLCHAIN_DIR=C:/msys64/mingw64/bin test-simple
```

- Clean via make:

```cmd
mingw32-make -f Makefile_nogtest clean
```

## Extending tests

- Port simple tests are active (`modules/Port/simple_test.cpp`) - 5 tests passing.
- Dio simple tests are active (`modules/Dio/simple_test.cpp`) - 2 tests ready.
- Can/Mcu have placeholder simple tests ready for implementation.
- To add tests: create test functions in the respective `modules/<Module>/simple_test.cpp` following the Port pattern, then add a Makefile target if needed.

## Troubleshooting

- Popup: `cc1plus.exe – Entry Point Not Found (clock_gettime64)`
  - Cause: PATH/DLL mismatch (GnuWin32/Anaconda ahead of MSYS2) or wrong toolchain.
  - Fix: Use `run_UT.bat <Module>` (it prepends `D:\msys64\mingw64\bin`), or set `TOOLCHAIN_DIR` as shown above.

- Executable disappears right after link
  - Likely antivirus/Defender. Add an exclusion for this UT folder: `d:\My_Project\Autosar\stm32f4_autoas\stm32f4_mcal\test\UT`.

- Duplicate symbols for DET
  - Ensure `../../Det/Det.c` is not linked; we link `common/mocks/mock_det.cpp` instead (already handled by `Makefile_nogtest`).

## Notes

- Environment: Windows + MSYS2 (MinGW), terminal `cmd.exe`.
- AUTOSAR defines are set via makefile; simple tests avoid redefining Std_Types macros.
- Documentation: see `docs/` for detailed design and restructure notes.

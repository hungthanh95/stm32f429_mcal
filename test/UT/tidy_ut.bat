@echo off
REM Tidy UT folder: group legacy files, docs and scripts non-destructively
setlocal
pushd %~dp0

REM Create target folders
if not exist legacy mkdir legacy
if not exist legacy\makefiles mkdir legacy\makefiles
if not exist legacy\gtest mkdir legacy\gtest
if not exist legacy\old_tests mkdir legacy\old_tests
if not exist legacy\old_mocks mkdir legacy\old_mocks
if not exist docs mkdir docs
if not exist scripts mkdir scripts
if not exist reports mkdir reports

REM Move docs
for %%F in (README.md README_NEW.md README_FINAL.md RESTRUCTURE_SUMMARY.md TEST_DOCUMENTATION.md) do (
  if exist "%%F" move /y "%%F" docs\ >nul
)
if exist INSTALL_GTEST.md move /y INSTALL_GTEST.md legacy\gtest\ >nul

REM Move auxiliary scripts
for %%F in (build.bat generate_enhanced_report.py generate_html_report.py generate_html_simple.bat generate_reports.bat run_simple.bat run_tests.bat run_tests_new.bat run_tests.sh) do (
  if exist "%%F" move /y "%%F" scripts\ >nul
)
if exist install_gtest.bat move /y install_gtest.bat legacy\gtest\ >nul

REM Keep main Makefile_nogtest, archive others
for %%F in (Makefile Makefile_final Makefile_new Makefile_simple Makefile_simple_test Makefile_stable Makefile_working) do (
  if exist "%%F" move /y "%%F" legacy\makefiles\ >nul
)

REM Move old tests at root (now live under modules/*)
for %%F in (hello_test.cpp test_port.cpp test_simple.cpp test_runner.cpp test_makefile test_output.txt) do (
  if exist "%%F" move /y "%%F" legacy\old_tests\ >nul
)

REM Move root mocks (canonical versions are under common\mocks)
for %%F in (mock_det.cpp mock_det.h mock_stm32f4_hal.cpp mock_stm32f4_hal.h) do (
  if exist "%%F" move /y "%%F" legacy\old_mocks\ >nul
)

REM Move generated reports if lying in root
for %%F in (test_report.html test_results.json test_results.xml) do (
  if exist "%%F" move /y "%%F" reports\ >nul
)

REM Remove stray empty folder if exists
if exist Port rmdir Port 2>nul

popd
endlocal
@echo UT tidied.

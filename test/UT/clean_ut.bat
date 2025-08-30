@echo off
REM Clean UT build artifacts and reports safely (Windows cmd)
setlocal
pushd %~dp0

REM Remove build outputs
if exist build rmdir /s /q build
if exist working rmdir /s /q working

REM Remove top-level test exes
for %%F in (*.exe) do del /q "%%F"

REM Keep reports by default; pass /reports to delete
if /I "%1"=="/reports" (
  if exist reports rmdir /s /q reports
)

popd
endlocal
@echo UT cleaned.

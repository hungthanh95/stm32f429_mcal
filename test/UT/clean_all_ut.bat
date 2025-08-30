@echo off
REM Comprehensive cleaner for UT folder with safe flags
REM Usage examples:
REM   clean_all_ut.bat                  (default: /build)
REM   clean_all_ut.bat /all             (build+reports+legacy+scripts)
REM   clean_all_ut.bat /all /docs       (also remove docs)
REM   clean_all_ut.bat /bats            (remove .bat helper files except cleaners)
REM   clean_all_ut.bat /dryrun /all     (show what would be removed)

setlocal ENABLEDELAYEDEXPANSION
pushd %~dp0

set DO_BUILD=
set DO_REPORTS=
set DO_DOCS=
set DO_LEGACY=
set DO_SCRIPTS=
set DO_BATS=
set DRYRUN=

if "%~1"=="" set DO_BUILD=1
:parse
if "%~1"=="" goto after_parse
if /I "%~1"=="/build" set DO_BUILD=1
if /I "%~1"=="/reports" set DO_REPORTS=1
if /I "%~1"=="/docs" set DO_DOCS=1
if /I "%~1"=="/legacy" set DO_LEGACY=1
if /I "%~1"=="/scripts" set DO_SCRIPTS=1
if /I "%~1"=="/bats" set DO_BATS=1
if /I "%~1"=="/all" (
  set DO_BUILD=1
  set DO_REPORTS=1
  set DO_LEGACY=1
  set DO_SCRIPTS=1
)
if /I "%~1"=="/dryrun" set DRYRUN=1
shift
goto parse

:after_parse
REM Configure deletion commands for dry-run vs actual
set "RM=rmdir /s /q"
set "DELFILE=del /q"
if defined DRYRUN (
  set "RM=echo rmdir /s /q"
  set "DELFILE=echo del /q"
)

echo [CLEAN] UT root: %CD%

if defined DO_BUILD (
  echo [CLEAN] build outputs (*.exe, build/, working/)
  if exist build %RM% build
  if exist working %RM% working
  for %%F in (*.exe) do %DELFILE% "%%F"
)

if defined DO_REPORTS (
  echo [CLEAN] reports/
  if exist reports %RM% reports
)

if defined DO_LEGACY (
  echo [CLEAN] legacy/
  if exist legacy %RM% legacy
)

if defined DO_SCRIPTS (
  echo [CLEAN] scripts/
  if exist scripts %RM% scripts
)

if defined DO_DOCS (
  echo [CLEAN] docs/
  if exist docs %RM% docs
)

if defined DO_BATS (
  echo [CLEAN] batch files in UT root (keeping cleaners)
  for %%F in (*.bat) do (
    set "F=%%~nxF"
    if /I not "!F!"=="clean_all_ut.bat" if /I not "!F!"=="clean_ut.bat" (
  %DELFILE% "%%F"
    )
  )
)

echo [DONE]
popd
endlocal

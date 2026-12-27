@echo off
setlocal

set "PRESET=default"
set "RUN_TESTS=0"

:parse_args
if "%~1"=="" goto build

if "%~1"=="-p" (
    set "PRESET=%~2"
    shift
    shift
    goto parse_args
)

if "%~1"=="--preset" (
    set "PRESET=%~2"
    shift
    shift
    goto parse_args
)

if "%~1"=="-t" (
    set "RUN_TESTS=1"
    shift
    goto parse_args
)

if "%~1"=="--test" (
    set "RUN_TESTS=1"
    shift
    goto parse_args
)

if "%~1"=="-h" goto help
if "%~1"=="--help" goto help

echo Error: Unknown option '%~1'
exit /b 1

:build
echo Configuring using preset: %PRESET%
cmake --preset "%PRESET%"
if errorlevel 1 exit /b %errorlevel%

echo Building using preset: %PRESET%
cmake --build --preset "%PRESET%"
if errorlevel 1 exit /b %errorlevel%

if "%RUN_TESTS%"=="1" goto test
exit /b 0

:test
if "%PRESET%"=="default" set "BUILD_DIR=build/debug"
if "%PRESET%"=="release" set "BUILD_DIR=build/release"

if not defined BUILD_DIR (
    echo Error: Unknown build directory for preset "%PRESET%".
    exit /b 1
)

echo Running tests...
ctest --test-dir "%BUILD_DIR%" --output-on-failure
exit /b %errorlevel%

:help
echo Usage: build.bat [OPTIONS]
echo.
echo Options:
echo   -p, --preset PRESET   CMake preset (default: default)
echo   -t, --test            Build and run tests
echo   -h, --help            Show this help
exit /b 0

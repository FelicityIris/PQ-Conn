@echo off
cmake --preset default
if errorlevel 1 exit /b %errorlevel%
cmake --build --preset default

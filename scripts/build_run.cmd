@echo off
setlocal
call "%~dp0msvc.cmd" cmake --build --preset %1 --target %2
if errorlevel 1 exit /b %errorlevel%
"%~dp0..\build\%1\%3"

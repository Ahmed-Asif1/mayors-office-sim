@echo off
cd /d "%~dp0"
if exist "build\SeedCheck.exe" (
    cd /d "%~dp0build"
)
echo Running SeedCheck.exe and SimBot.exe...
echo.
SeedCheck.exe --no-pause
echo.
SimBot.exe --no-pause
echo.
pause

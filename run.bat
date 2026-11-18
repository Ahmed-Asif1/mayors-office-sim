@echo off
setlocal
set "PATH=C:\msys64\ucrt64\bin;C:\msys64\usr\bin;%PATH%"

if not exist "%~dp0build\MayorsOffice.exe" (
    echo MayorsOffice.exe not found. Building first...
    call "%~dp0build.bat"
)

cd /d "%~dp0build"
start "" "%~dp0build\MayorsOffice.exe"

@echo off
setlocal
set "PATH=C:\msys64\ucrt64\bin;C:\msys64\usr\bin;%PATH%"

echo =========================================================
echo  Building Mayor's Office (MayorsOffice, SeedCheck, SimBot)
echo =========================================================

cmake -S "%~dp0." -B "%~dp0build" -G Ninja -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo [ERROR] CMake configuration failed.
    exit /b 1
)

cmake --build "%~dp0build" --parallel
if errorlevel 1 (
    echo [ERROR] Build failed.
    exit /b 1
)

echo.
echo [INFO] Copying runtime codec DLLs next to executables...
for %%D in (
    libfreetype-6.dll
    libFLAC.dll
    libvorbis-0.dll
    libvorbisenc-2.dll
    libvorbisfile-3.dll
    libogg-0.dll
    libgcc_s_seh-1.dll
    libstdc++-6.dll
    libwinpthread-1.dll
    libharfbuzz-0.dll
    libpng16-16.dll
    zlib1.dll
    libbz2-1.dll
    libbrotlidec.dll
    libbrotlicommon.dll
    libgraphite2.dll
    libglib-2.0-0.dll
    libintl-8.dll
    libiconv-2.dll
    libpcre2-8-0.dll
) do (
    if exist "C:\msys64\ucrt64\bin\%%D" (
        copy /Y "C:\msys64\ucrt64\bin\%%D" "%~dp0build\" >nul
    )
)

echo.
echo [INFO] Running SeedCheck validator...
"%~dp0build\SeedCheck.exe" --no-pause
if errorlevel 1 exit /b 1

echo.
echo [INFO] Running SimBot 10,000-run balance simulator...
"%~dp0build\SimBot.exe" --no-pause
if errorlevel 1 exit /b 1

echo.
echo =========================================================
echo  BUILD AND ALL AUTOMATED CHECKS SUCCEEDED!
echo  Run the game with: run.bat  (or build\MayorsOffice.exe)
echo =========================================================

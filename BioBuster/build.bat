@echo off
setlocal
cd /d "%~dp0"

set "VCVARS="
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" (
    set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
)

if defined VCVARS (
    call "%VCVARS%" >nul
    if not exist build mkdir build
    cl /nologo /std:c++17 /O2 /EHsc /W4 /DUNICODE /D_UNICODE ^
        /Fobuild\ /FeBioBuster.exe ^
        src\main.cpp src\Renderer.cpp src\Audio.cpp src\Sprites.cpp src\Level.cpp src\Entities.cpp src\Game.cpp ^
        user32.lib gdi32.lib winmm.lib
    if errorlevel 1 exit /b 1
    echo Build succeeded: BioBuster.exe
    exit /b 0
)

where g++ >nul 2>&1
if %errorlevel%==0 (
    g++ -std=c++17 -O2 -Wall -Wextra -mwindows ^
        src\main.cpp src\Renderer.cpp src\Audio.cpp src\Sprites.cpp src\Level.cpp src\Entities.cpp src\Game.cpp ^
        -luser32 -lgdi32 -lwinmm -o BioBuster.exe
    if errorlevel 1 exit /b 1
    echo Build succeeded: BioBuster.exe
    exit /b 0
)

echo Could not find MSVC vcvars64.bat or g++. Please open a Developer Command Prompt for VS 2022.
exit /b 1

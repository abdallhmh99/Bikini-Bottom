@echo off
setlocal
pushd "%~dp0" || exit /b 1
windres assets.rc -O coff -o assets.o
if errorlevel 1 exit /b 1
g++ -std=c++17 -O2 -Wall -Wextra -static -s -mwindows src\*.cpp assets.o -o SeaFloor.exe -lopengl32 -lglu32 -lgdi32 -luser32 -ldsound
if errorlevel 1 (
    echo Build failed. Check the compiler output above.
    if /i not "%~1"=="run" pause
    popd
    exit /b 1
)
echo Built SeaFloor.exe
if /i "%~1"=="run" SeaFloor.exe
set "result=%errorlevel%"
popd
exit /b %result%

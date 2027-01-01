@echo off
setlocal
pushd "%~dp0" || exit /b 1
set "common=..\..\Underwater\src"
windres assets.rc -O coff -o assets.o
if errorlevel 1 exit /b 1
g++ -std=c++17 -Wall -Wextra -O2 -static -s -mwindows -I"%common%" main.cpp TestScene.cpp Harbor.cpp Rocket.cpp "%common%\Shapes.cpp" "%common%\Model.cpp" assets.o -o Harbor.exe -lopengl32 -lglu32 -lgdi32 -luser32
if errorlevel 1 exit /b 1
echo Built Harbor.exe
if /i "%~1"=="run" Harbor.exe
popd

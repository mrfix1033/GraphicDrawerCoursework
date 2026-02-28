cd D:\\programing\\cpp\\GraphicDrawer\\build
cmake -G "MinGW Makefiles" ..
cmake --build .
set cmake_exit_code=%ERRORLEVEL%
cd ..
if %cmake_exit_code% equ 0 (
    "build/bin/main.exe"
)
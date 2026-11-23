@echo off
echo ========================================================
echo  Compiling PRISM Pure C++ Desktop GUI Edition with g++
echo ========================================================

g++ -std=c++14 -Wall -Wextra ^
    -I src/imgui ^
    src/main.cpp ^
    src/core/Json.cpp ^
    src/core/Task.cpp ^
    src/core/Mode.cpp ^
    src/core/TaskRunner.cpp ^
    src/core/ConfigLoader.cpp ^
    src/gui/AppWindow.cpp ^
    src/imgui/imgui.cpp ^
    src/imgui/imgui_draw.cpp ^
    src/imgui/imgui_tables.cpp ^
    src/imgui/imgui_widgets.cpp ^
    src/imgui/imgui_impl_win32.cpp ^
    src/imgui/imgui_impl_dx9.cpp ^
    -ld3d9 ^
    -lgdi32 ^
    -lole32 ^
    -ladvapi32 ^
    -o PRISM.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================================
    echo  Build Successful! Generated PRISM.exe
    echo  Run PRISM.exe or double-click your Desktop shortcut!
    echo ========================================================
) else (
    echo.
    echo [ERROR] Compilation failed with error code %ERRORLEVEL%
)

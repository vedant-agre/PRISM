@echo off
echo ========================================================
echo  Compiling PRISM Pure C++ Desktop GUI Edition with g++
echo ========================================================

g++ -std=c++14 -Wall -Wextra ^
    -I src/imgui ^
    src/main.cpp ^
    src/Json.cpp ^
    src/Task.cpp ^
    src/Mode.cpp ^
    src/TaskRunner.cpp ^
    src/ConfigLoader.cpp ^
    src/gui/UIManager.cpp ^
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

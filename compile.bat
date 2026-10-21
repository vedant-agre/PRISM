@echo off
echo ========================================================
echo  Compiling PRISM (C++ Edition) with g++
echo ========================================================

g++ -std=c++14 -Wall -Wextra ^
    src/main.cpp ^
    src/Json.cpp ^
    src/Task.cpp ^
    src/Mode.cpp ^
    src/TaskRunner.cpp ^
    src/ConfigLoader.cpp ^
    src/HttpServer.cpp ^
    -lws2_32 ^
    -o PRISM.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================================
    echo  Build Successful! Generated PRISM.exe
    echo  Run PRISM.exe to launch the application.
    echo ========================================================
) else (
    echo.
    echo [ERROR] Compilation failed with error code %ERRORLEVEL%
)

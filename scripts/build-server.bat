@echo off
title Сборка сервера Robocopy Manager

echo Сборка сервера Robocopy Manager...

if not exist "..\build\server" mkdir "..\build\server"
cd ..\build\server

cmake ..\.. -G "Visual Studio 16 2019" -A x64 -DCMAKE_TOOLCHAIN_FILE=..\..\vcpkg\scripts\buildsystems\vcpkg.cmake
if errorlevel 1 (
    echo Ошибка конфигурации CMake
    pause
    exit /b 1
)

cmake --build . --config Release
if errorlevel 1 (
    echo Ошибка сборки
    pause
    exit /b 1
)

echo.
echo Сборка сервера завершена успешно!
echo Исполняемый файл: ..\build\server\Release\RobocopyServer.exe
pause
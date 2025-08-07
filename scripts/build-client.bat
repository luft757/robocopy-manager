@echo off
title Сборка клиента Robocopy Manager

echo Сборка клиента Robocopy Manager...

if not exist "..\build\client" mkdir "..\build\client"
cd ..\build\client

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
echo Сборка клиента завершена успешно!
echo Исполняемый файл: ..\build\client\Release\RobocopyClient.exe
pause
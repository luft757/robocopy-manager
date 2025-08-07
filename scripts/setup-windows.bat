@echo off
title Установка зависимостей Robocopy Manager

echo ========================================
echo Установка зависимостей для Robocopy Manager
echo ========================================

REM Проверяем наличие vcpkg
if not exist "..\vcpkg" (
    echo Клонируем vcpkg...
    git clone https://github.com/Microsoft/vcpkg.git ..\vcpkg
    if errorlevel 1 (
        echo Ошибка при клонировании vcpkg
        pause
        exit /b 1
    )
    cd ..\vcpkg
    call bootstrap-vcpkg.bat
    if errorlevel 1 (
        echo Ошибка при установке vcpkg
        pause
        exit /b 1
    )
) else (
    echo vcpkg уже установлен
    cd ..\vcpkg
)

REM Устанавливаем зависимости
echo Устанавливаем Boost...
call vcpkg install boost-asio:x64-windows
if errorlevel 1 (
    echo Ошибка при установке Boost
    pause
    exit /b 1
)

echo.
echo ========================================
echo Установка завершена успешно!
echo ========================================
pause
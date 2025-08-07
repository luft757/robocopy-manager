# Robocopy Manager для Windows

Клиент-серверная система управления robocopy задачами с веб-интерфейсом.

## 📋 Требования

- Windows 10/11 или Windows Server 2016+
- Visual Studio 2019/2022 с C++ support
- CMake 3.15+
- Node.js 14+

## 🚀 Быстрый старт

1. Распакуйте архив
2. Запустите `scripts\setup-windows.bat` для установки зависимостей
3. Запустите `scripts\build-client.bat` и `scripts\build-server.bat`
4. Запустите сервер: `build\server\Release\RobocopyServer.exe`
5. Запустите веб-интерфейс: `cd web-ui && npm install && npm start`
6. Установите клиент как службу: `build\client\Release\RobocopyClient.exe install`

## 📁 Структура

- `client/` - Windows-служба клиента
- `server/` - Серверное приложение
- `web-ui/` - Веб-интерфейс
- `scripts/` - Скрипты сборки и установки

## 📄 Лицензия

MIT License
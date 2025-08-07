#include <windows.h>
#include <boost/asio.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>

#define SERVICE_NAME L"RobocopyClientService"
#define DISPLAY_NAME L"Robocopy Client Service"

SERVICE_STATUS ServiceStatus;
SERVICE_STATUS_HANDLE hStatus;

std::string serverAddress = "127.0.0.1";
std::string serverPort = "8080";
std::string clientId;

void WriteLog(const std::string& message) {
    std::ofstream log("C:\\ProgramData\\RobocopyClient\\client.log", std::ios::app);
    if (log.is_open()) {
        log << "[" << __DATE__ << " " << __TIME__ << "] " << message << std::endl;
        log.close();
    }
}

std::string ReadConfig() {
    std::ifstream config("config.ini");
    std::string line;
    if (std::getline(config, line)) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            serverAddress = line.substr(pos + 1);
        }
    }
    if (std::getline(config, line)) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            serverPort = line.substr(pos + 1);
        }
    }
    return serverAddress + ":" + serverPort;
}

void SaveConfig(const std::string& address, const std::string& port) {
    std::ofstream config("config.ini");
    config << "server=" << address << std::endl;
    config << "port=" << port << std::endl;
    serverAddress = address;
    serverPort = port;
}

bool ConnectToServer() {
    try {
        boost::asio::io_context io_context;
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(serverAddress, serverPort);
        boost::asio::ip::tcp::socket socket(io_context);
        boost::asio::connect(socket, endpoints);
        
        std::string msg = "CLIENT_HELLO|" + clientId + "\n";
        boost::asio::write(socket, boost::asio::buffer(msg));
        
        boost::asio::streambuf buf;
        boost::asio::read_until(socket, buf, "\n");
        std::istream is(&buf);
        std::string command;
        std::getline(is, command);
        
        WriteLog("Received command: " + command);
        
        // Выполняем robocopy команду
        if (command.substr(0, 8) == "ROBOCOPY") {
            int result = system(command.c_str());
            WriteLog("Command executed with exit code: " + std::to_string(result));
            
            // Отправляем результат обратно
            std::string resultMsg = "RESULT|" + std::to_string(result) + "\n";
            boost::asio::write(socket, boost::asio::buffer(resultMsg));
        }
        
        return true;
    } catch (std::exception& e) {
        WriteLog("Connection error: " + std::string(e.what()));
        return false;
    }
}

void ServiceMain(int argc, char** argv) {
    ServiceStatus.dwServiceType = SERVICE_WIN32;
    ServiceStatus.dwCurrentState = SERVICE_START_PENDING;
    ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN;
    
    hStatus = RegisterServiceCtrlHandler(SERVICE_NAME, (LPHANDLER_FUNCTION)ServiceCtrlHandler);
    
    if (hStatus == (SERVICE_STATUS_HANDLE)0) {
        return;
    }
    
    // Инициализация
    clientId = "client_" + std::to_string(GetCurrentProcessId());
    ReadConfig();
    
    ServiceStatus.dwCurrentState = SERVICE_RUNNING;
    SetServiceStatus(hStatus, &ServiceStatus);
    
    // Создаем директорию для логов
    CreateDirectoryA("C:\\ProgramData\\RobocopyClient", NULL);
    
    WriteLog("Service started");
    
    // Основной цикл службы
    while (ServiceStatus.dwCurrentState == SERVICE_RUNNING) {
        ConnectToServer();
        Sleep(30000); // 30 секунд
    }
    
    WriteLog("Service stopped");
}

void ServiceCtrlHandler(DWORD request) {
    switch(request) {
        case SERVICE_CONTROL_STOP:
        case SERVICE_CONTROL_SHUTDOWN:
            ServiceStatus.dwCurrentState = SERVICE_STOPPED;
            SetServiceStatus(hStatus, &ServiceStatus);
            return;
        default:
            break;
    }
    SetServiceStatus(hStatus, &ServiceStatus);
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        if (strcmp(argv[1], "install") == 0) {
            char path[MAX_PATH];
            GetModuleFileNameA(NULL, path, MAX_PATH);
            std::wstring wpath(path, path + strlen(path));
            
            if (ServiceInstaller::InstallService(SERVICE_NAME, DISPLAY_NAME, wpath)) {
                std::cout << "Service installed successfully\n";
            } else {
                std::cout << "Failed to install service\n";
            }
            return 0;
        } else if (strcmp(argv[1], "remove") == 0) {
            if (ServiceInstaller::RemoveService(SERVICE_NAME)) {
                std::cout << "Service removed successfully\n";
            } else {
                std::cout << "Failed to remove service\n";
            }
            return 0;
        } else if (strcmp(argv[1], "start") == 0) {
            if (ServiceInstaller::StartService(SERVICE_NAME)) {
                std::cout << "Service started successfully\n";
            } else {
                std::cout << "Failed to start service\n";
            }
            return 0;
        } else if (strcmp(argv[1], "stop") == 0) {
            if (ServiceInstaller::StopService(SERVICE_NAME)) {
                std::cout << "Service stopped successfully\n";
            } else {
                std::cout << "Failed to stop service\n";
            }
            return 0;
        }
    }
    
    SERVICE_TABLE_ENTRY ServiceTable[2];
    ServiceTable[0].lpServiceName = SERVICE_NAME;
    ServiceTable[0].lpServiceProc = (LPSERVICE_MAIN_FUNCTION)ServiceMain;
    ServiceTable[1].lpServiceName = NULL;
    ServiceTable[1].lpServiceProc = NULL;
    
    StartServiceCtrlDispatcher(ServiceTable);
    
    return 0;
}
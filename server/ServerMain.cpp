#include "RobocopyServer.h"
#include <iostream>
#include <thread>
#include <csignal>

bool server_running = true;

void signalHandler(int signal) {
    std::cout << "\nShutting down server..." << std::endl;
    server_running = false;
}

int main() {
    try {
        // Установка обработчика сигналов
        signal(SIGINT, signalHandler);
        signal(SIGTERM, signalHandler);
        
        boost::asio::io_context io_context;
        RobocopyServer server(io_context, 8080);
        
        server.start();
        
        // Запуск io_context в отдельном потоке
        std::thread server_thread([&io_context]() {
            io_context.run();
        });
        
        std::cout << "Press Ctrl+C to stop the server" << std::endl;
        
        // Ожидание завершения
        while (server_running) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        
        io_context.stop();
        if (server_thread.joinable()) {
            server_thread.join();
        }
        
        std::cout << "Server stopped" << std::endl;
        
    } catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
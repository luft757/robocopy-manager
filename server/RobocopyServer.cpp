#include "RobocopyServer.h"
#include "Database.h"
#include <iostream>
#include <sstream>

RobocopyServer::RobocopyServer(boost::asio::io_context& io_context, short port)
    : io_context_(io_context),
      acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {
    db_ = std::make_unique<Database>("robocopy.db");
}

void RobocopyServer::start() {
    do_accept();
    std::cout << "Robocopy Server started on port 8080" << std::endl;
    std::cout << "Web interface will be available at http://localhost:3000" << std::endl;
}

void RobocopyServer::do_accept() {
    auto new_socket = std::make_shared<tcp::socket>(io_context_);
    
    acceptor_.async_accept(*new_socket,
        [this, new_socket](boost::system::error_code ec) {
            if (!ec) {
                std::cout << "Client connected from " 
                         << new_socket->remote_endpoint().address().to_string() 
                         << ":" << new_socket->remote_endpoint().port() << std::endl;
                
                handle_client(new_socket);
            }
            do_accept();
        });
}

void RobocopyServer::handle_client(std::shared_ptr<tcp::socket> socket) {
    auto buffer = std::make_shared<boost::asio::streambuf>();
    
    boost::asio::async_read_until(*socket, *buffer, "\n",
        [this, socket, buffer](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                std::istream is(buffer.get());
                std::string message;
                std::getline(is, message);
                
                std::cout << "Received: " << message << std::endl;
                process_message(message, socket);
                
                // Продолжаем слушать сообщения от клиента
                handle_client(socket);
            } else {
                std::cout << "Client disconnected" << std::endl;
            }
        });
}

void RobocopyServer::process_message(const std::string& message, std::shared_ptr<tcp::socket> socket) {
    if (message.substr(0, 12) == "CLIENT_HELLO") {
        std::string clientId = message.substr(13);
        std::string clientIp = socket->remote_endpoint().address().to_string();
        
        db_->addClient(clientId, clientIp);
        
        std::cout << "Client registered: " << clientId << std::endl;
        
        // Отправляем тестовую задачу
        std::string task = "ROBOCOPY C:\\Temp D:\\Backup /MIR /LOG:C:\\robocopy.log\n";
        
        boost::asio::async_write(*socket, boost::asio::buffer(task),
            [clientId](boost::system::error_code ec, std::size_t length) {
                if (!ec) {
                    std::cout << "Task sent to client: " << clientId << std::endl;
                } else {
                    std::cout << "Failed to send task to client: " << clientId << std::endl;
                }
            });
    }
}
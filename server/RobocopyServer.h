#ifndef ROBOCOPY_SERVER_H
#define ROBOCOPY_SERVER_H

#include <boost/asio.hpp>
#include <string>
#include <memory>
#include <map>

using boost::asio::ip::tcp;

class Database;

class RobocopyServer {
private:
    boost::asio::io_context& io_context_;
    tcp::acceptor acceptor_;
    std::unique_ptr<Database> db_;
    std::string buffer_;

public:
    RobocopyServer(boost::asio::io_context& io_context, short port);
    void start();

private:
    void do_accept();
    void handle_client(std::shared_ptr<tcp::socket> socket);
    void process_message(const std::string& message, std::shared_ptr<tcp::socket> socket);
};

#endif
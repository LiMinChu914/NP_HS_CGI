#pragma once

#include <boost/asio.hpp>
#include <memory>
#include <string>
#include <iostream>
#include <sstream>

#include "generate_panel_html.h"
#include "console_w.h"

using boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket, const std::string& server_port);
    void start(boost::asio::io_context& io_context);

private:
    void set_env(const char* name, const char* value);
    void do_read(boost::asio::io_context& io_context);
    void parse_request(std::size_t length);
    void handle_request(boost::asio::io_context& io_context);
    void send_response(const std::string& response);

    tcp::socket socket_;
    std::string server_port_;
    enum { max_length = 1024 };
    char data_[max_length];

    std::string method_;
    std::string uri_;
    std::string protocol_;
    std::string host_;
    std::string host_name;
    std::string query_string_;
};

class Server {
public:
    Server(boost::asio::io_context& io_context, short port);

private:
    void do_accept(boost::asio::io_context& io_context);

    tcp::acceptor acceptor_;
    std::string server_port_;
};
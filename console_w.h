#pragma once

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <memory>
#include <sstream>
#include <vector>
#include <boost/asio.hpp>
#include <boost/algorithm/string.hpp>

//#include "debugger.h"

#define N_SERVERS 5

using boost::asio::ip::tcp;

class np_console{
public:
    np_console(boost::asio::io_context& io_context, tcp::socket socket): socket_client(std::move(socket)) {
        for(int i = 0; i < N_SERVERS; i++){
            socket_[i] = std::make_shared<tcp::socket>(io_context);
        }
    }

    void output_shell(const std::string& session, const std::string& content);
    void output_command(const std::string& session, const std::string& content);
    void read_file(int i);
    void writeToServer(int i, std::string msg);
    void readFromServer(int i);
    void connect(boost::asio::io_context& io_context, int i);
    void client(boost::asio::io_context& io_context);
    void run(boost::asio::io_context& io_context);

private:
    void parse_query_string(const std::string& query_string);

    std::shared_ptr<tcp::socket> socket_[N_SERVERS];
    tcp::socket socket_client;

    std::vector<std::string> hosts_;
    std::vector<std::string> ports_;
    std::vector<std::string> files_;
    enum { max_length = 1024 };
    char data_[N_SERVERS][max_length];
    std::string message[N_SERVERS];

    std::stringstream ss[N_SERVERS];
};

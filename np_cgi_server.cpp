#include "np_cgi_server.h"
//#include "debugger.h"
#define PRINT_FILE_LINE(expression)
//#define PRINT_FILE_LINE(expression) (std::cerr << __FILE__ << ":" << __LINE__ << " " << expression << std::endl)

Session::Session(tcp::socket socket, const std::string& server_port)
    : socket_(std::move(socket)), server_port_(server_port) {}

void Session::start(boost::asio::io_context& io_context) {
    do_read(io_context);
}

void Session::set_env(const char* name, const char* value) {
    int result = _putenv_s(name, value);
    if (result != 0) {
        std::cerr << "Failed to set environment variable: " << name << std::endl;
    }
}

void Session::do_read(boost::asio::io_context& io_context) {
    auto self(shared_from_this());
    socket_.async_read_some(boost::asio::buffer(data_, max_length),
        [this, self, &io_context](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                PRINT_FILE_LINE("");
                parse_request(length);
                PRINT_FILE_LINE("");
                handle_request(io_context);
                PRINT_FILE_LINE("");
            }
        });
}

void Session::parse_request(std::size_t length) {
    PRINT_FILE_LINE("");
    std::istringstream request_stream(std::string(data_, length));
    request_stream >> method_ >> uri_ >> protocol_;
    //std::cout << request_stream.str() << std::endl;
    PRINT_FILE_LINE("");

    std::string header;

    while (std::getline(request_stream, header)) {
        PRINT_FILE_LINE("");
        if (header.find("Host: ") == 0) {
            host_ = header.substr(6);
            size_t pos = host_.find(":");
            if(pos != std::string::npos){
                host_name = host_.substr(0, pos);
            }
            //std::cout << host_ << std::endl << host_name << std::endl;
        }
    }
    // Extract query string from URI
    auto pos = uri_.find('?');
    PRINT_FILE_LINE("");
    if (pos != std::string::npos) {
        query_string_ = uri_.substr(pos + 1);
        uri_ = uri_.substr(0, pos);
    }
    PRINT_FILE_LINE("");
}

void Session::handle_request(boost::asio::io_context& io_context) {
    PRINT_FILE_LINE("");
    if (method_ != "GET" || uri_.substr(0, 1) != "/" || uri_.find(".cgi") == std::string::npos) {
        send_response("400 Bad Request");
        return;
    }
    PRINT_FILE_LINE("");
    std::string cgi_name = "." + uri_;  // Assuming CGI scripts are in the current directory
    PRINT_FILE_LINE("");

    tcp::resolver resolver(io_context);
    tcp::resolver::query query(host_name, "");
    tcp::resolver::iterator iter = resolver.resolve(query);
    tcp::resolver::iterator end;
    std::string addr;
    PRINT_FILE_LINE("");
    while (iter != end){
        tcp::endpoint ep = *iter++;
        addr = ep.address().to_string();
        //std::cout << std::string(ep) << std::endl;
    }
    PRINT_FILE_LINE("");
    auto pos = addr.find(':');
    PRINT_FILE_LINE("");
    if (pos != std::string::npos) {
        addr = addr.substr(pos);
    }
    PRINT_FILE_LINE("");
    set_env("REQUEST_METHOD", method_.c_str());
    set_env("REQUEST_URI", (uri_ + "?" + query_string_).c_str());
    set_env("QUERY_STRING", query_string_.c_str());
    set_env("SERVER_PROTOCOL", protocol_.c_str());
    set_env("HTTP_HOST", host_.c_str());
    set_env("SERVER_ADDR", addr.c_str());
    set_env("SERVER_PORT", server_port_.c_str());  // Use server_port_ member
    set_env("REMOTE_ADDR", socket_.remote_endpoint().address().to_string().c_str());
    set_env("REMOTE_PORT", std::to_string(socket_.remote_endpoint().port()).c_str());

    PRINT_FILE_LINE("");
    std::string response = "HTTP/1.1 200 OK\r\n";
    boost::asio::async_write(socket_, boost::asio::buffer(response.c_str(), response.size()),
        [this](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                
            }
        });
    PRINT_FILE_LINE("");
    if(uri_ == "/panel.cgi"){
        std::string panel_html = generate_panel_html();
        PRINT_FILE_LINE("");
        boost::asio::async_write(socket_, boost::asio::buffer(panel_html.c_str(), panel_html.size()),
            [this](boost::system::error_code ec, std::size_t length) {
                if (!ec) {

                }
            });
    }
    else if(uri_ == "/console.cgi"){
        np_console cgi(io_context, std::move(socket_));
        cgi.run(io_context);
    }
    //std::cout << "HTTP/1.1 200 OK\r\n" << std::flush;

}

void Session::send_response(const std::string& response) {
    auto self(shared_from_this());
    boost::asio::async_write(socket_, boost::asio::buffer(response),
        [this, self](boost::system::error_code ec, std::size_t /*length*/) {
            if (!ec) {
                socket_.shutdown(tcp::socket::shutdown_both, ec);
            }
        });
}

Server::Server(boost::asio::io_context& io_context, short port)
    : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)), server_port_(std::to_string(port)) {
    do_accept(io_context);
}

void Server::do_accept(boost::asio::io_context& io_context) {
    PRINT_FILE_LINE("");
    acceptor_.async_accept(
        [this, &io_context](boost::system::error_code ec, tcp::socket socket) {
            PRINT_FILE_LINE("");
            if (!ec) {
                std::make_shared<Session>(std::move(socket), server_port_)->start(io_context);
            }
            PRINT_FILE_LINE("");
            do_accept(io_context);
        });
}
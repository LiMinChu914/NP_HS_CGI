#include "np_http_server.h"
#include "debugger.h"

Session::Session(tcp::socket socket, const std::string& server_port)
    : socket_(std::move(socket)), server_port_(server_port) {}

void Session::start(boost::asio::io_context& io_context) {
    do_read(io_context);
}

void Session::do_read(boost::asio::io_context& io_context) {
    auto self(shared_from_this());
    socket_.async_read_some(boost::asio::buffer(data_, max_length),
        [this, self, &io_context](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                parse_request(length);
                handle_request(io_context);
            }
        });
}

void Session::parse_request(std::size_t length) {
    // Parse HTTP request headers here
    std::istringstream request_stream(std::string(data_, length));
    request_stream >> method_ >> uri_ >> protocol_;
    //std::cout << request_stream.str() << std::endl;

    std::string header;

    while (std::getline(request_stream, header)) {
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
    if (pos != std::string::npos) {
        query_string_ = uri_.substr(pos + 1);
        uri_ = uri_.substr(0, pos);
    }
}

void Session::handle_request(boost::asio::io_context& io_context) {
    if (method_ != "GET" || uri_.substr(0, 1) != "/" || uri_.find(".cgi") == std::string::npos) {
        send_response("400 Bad Request");
        return;
    }
    PRINT_FILE_LINE("");
    std::string cgi_name = "." + uri_;  // Assuming CGI scripts are in the current directory
    PRINT_FILE_LINE("");

    io_context.notify_fork(boost::asio::io_context::fork_prepare);
    if (fork() == 0) {  // Child process
        io_context.notify_fork(boost::asio::io_context::fork_child);
        tcp::resolver resolver(io_context);
        tcp::resolver::query query(host_name, "");
        tcp::resolver::iterator iter = resolver.resolve(query);
        tcp::resolver::iterator end;
        std::string addr;
        while (iter != end){
            tcp::endpoint ep = *iter++;
            addr = ep.address().to_string();
            //std::cout << std::string(ep) << std::endl;
        }
        auto pos = addr.find(':');
        if (pos != std::string::npos) {
            addr = addr.substr(pos);
        }

        
        setenv("REQUEST_METHOD", method_.c_str(), 1);
        setenv("REQUEST_URI", (uri_ + "?" + query_string_).c_str(), 1);
        setenv("QUERY_STRING", query_string_.c_str(), 1);
        setenv("SERVER_PROTOCOL", protocol_.c_str(), 1);
        setenv("HTTP_HOST", host_.c_str(), 1);

        setenv("SERVER_ADDR", addr.c_str(), 1);
        setenv("SERVER_PORT", server_port_.c_str(), 1);  // Use server_port_ member
        setenv("REMOTE_ADDR", socket_.remote_endpoint().address().to_string().c_str(), 1);
        setenv("REMOTE_PORT", std::to_string(socket_.remote_endpoint().port()).c_str(), 1);

        dup2(socket_.native_handle(), STDOUT_FILENO);
        socket_.close();
        std::cout << "HTTP/1.1 200 OK\r\n" << std::flush;  // Redirect stdout to socket
        execlp(cgi_name.c_str(), cgi_name.c_str(), nullptr);
        exit(1);  // If exec fails
    } else {  // Parent process
        io_context.notify_fork(boost::asio::io_context::fork_parent);
        socket_.close();
    }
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
    acceptor_.async_accept(
        [this, &io_context](boost::system::error_code ec, tcp::socket socket) {

            if (!ec) {
                std::make_shared<Session>(std::move(socket), server_port_)->start(io_context);
            }
            do_accept(io_context);
        });
}
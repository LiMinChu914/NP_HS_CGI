#include "console_w.h"

//#define PRINT_FILE_LINE(expression) (std::cerr << __FILE__ << ":" << __LINE__ << " " << expression << std::endl)
#define PRINT_FILE_LINE(expression)
using boost::asio::ip::tcp;

void np_console::output_shell(const std::string& session, const std::string& content) {
    PRINT_FILE_LINE("");
    std::ostringstream escaped_content;
    for(char c : content) {
        switch(c) {
            case '\r': escaped_content << "";           break;
            case '&':  escaped_content << "&amp;";       break;
            case '\"': escaped_content << "&quot;";      break;
            case '\'': escaped_content << "&apos;";      break;
            case '<':  escaped_content << "&lt;";        break;
            case '>':  escaped_content << "&gt;";        break;
            default:   escaped_content << c;             break;
        }
    }
    PRINT_FILE_LINE("");
    std::string formatted_content;
    for (char c : escaped_content.str()) {
        if (c == '\n') {
            formatted_content += "&NewLine;";
        } else {
            formatted_content += c;
        }
    }
    PRINT_FILE_LINE("");
    
    std::string output = "<script>document.getElementById('" + session + "').innerHTML += '" + formatted_content + "';</script>\n";
    boost::asio::async_write(socket_client, boost::asio::buffer(output.c_str(), output.size()),
        [this](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                
            }
        });
}

void np_console::output_command(const std::string& session, const std::string& content) {
    std::ostringstream escaped_content;
    for (char c : content) {
        switch (c) {
            case '\r': escaped_content << "";           break;
            case '&':  escaped_content << "&amp;";       break;
            case '\"': escaped_content << "&quot;";      break;
            case '\'': escaped_content << "&apos;";      break;
            case '<':  escaped_content << "&lt;";        break;
            case '>':  escaped_content << "&gt;";        break;
            default:   escaped_content << c;             break;
        }
    }
    PRINT_FILE_LINE("");
    std::string formatted_content;
    for (char c : escaped_content.str()) {
        if (c == '\n') {
            formatted_content += "&NewLine;";
        } else {
            formatted_content += c;
        }
    }
    PRINT_FILE_LINE(formatted_content.find('\n'));
    std::string output =  "<script>document.getElementById('" + session + "').innerHTML += '<b>" + formatted_content + "</b>';</script>\n";
    boost::asio::async_write(socket_client, boost::asio::buffer(output.c_str(), output.size()),
        [this](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                
            }
        });
}

void np_console::read_file(int i){
    std::ifstream file("./test_case/" + files_[i]);

    ss[i] << file.rdbuf();
    PRINT_FILE_LINE(ss[i].str());

    file.close();
}

void np_console::writeToServer(int i, std::string msg){
    PRINT_FILE_LINE(i);
    boost::asio::async_write(*socket_[i], boost::asio::buffer(msg.c_str(), msg.size()),
        [this, i](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                
            }
        });
}

void np_console::readFromServer(int i){
    socket_[i]->async_read_some(boost::asio::buffer(data_[i], max_length),
        [this, i](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                message[i] += std::string(data_[i], length);
                if(message[i].find("% ") != std::string::npos){
                    std::string session = std::string("s") + std::to_string(i);
                    PRINT_FILE_LINE(i);
                    output_shell(session , message[i]);
                    message[i].clear();
                    PRINT_FILE_LINE(i);
                    std::string buf;
                    PRINT_FILE_LINE(i);
                    PRINT_FILE_LINE(ss[i].str());
                    getline(ss[i], buf);
                    buf += "\n";
                    PRINT_FILE_LINE(buf);
                    output_command(session, buf);
                    PRINT_FILE_LINE(i);
                    writeToServer(i, buf);
                    PRINT_FILE_LINE(i);
                }
                PRINT_FILE_LINE(i);
                readFromServer(i);

            }
        });
}

void np_console::connect(boost::asio::io_context& io_context, int i){
    PRINT_FILE_LINE("");
    auto query_ = tcp::resolver::query(hosts_[i], ports_[i]);
    PRINT_FILE_LINE("");
    tcp::resolver resolver_(io_context);
    PRINT_FILE_LINE("");

    boost::asio::async_connect(*(socket_[i]), resolver_.resolve(query_),
        [this, i, &io_context](const boost::system::error_code& error, const tcp::endpoint& /* endpoint */) {
            PRINT_FILE_LINE("");
            if (!error) {
                PRINT_FILE_LINE("");
                readFromServer(i);
                PRINT_FILE_LINE(i);
            } else {
                std::cerr << "Error connecting: h:" << hosts_[i]  << ", p: " << ports_[i] << " " << error.message() << std::endl;
            }
        }
    );
}

void np_console::client(boost::asio::io_context& io_context){
    //boost::asio::io_service io_service_;
    PRINT_FILE_LINE("");
    for(int i = 0; i < hosts_.size(); i++){
        read_file(i);
        PRINT_FILE_LINE("");
        connect(io_context, i);
        PRINT_FILE_LINE("");
    }
    io_context.run();
}

void np_console::run(boost::asio::io_context& io_context) {
    const char* query_string_cstr = std::getenv("QUERY_STRING");
    if (!query_string_cstr) {
        std::cerr << "No QUERY_STRING environment variable set." << std::endl;
        return;
    }
    PRINT_FILE_LINE("");
    std::string query_string(query_string_cstr);
    PRINT_FILE_LINE(query_string);

    parse_query_string(query_string);
    PRINT_FILE_LINE("");
    std::string output;

    output += "Content-type: text/html\r\n\r\n";
    PRINT_FILE_LINE("");
    output += R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>NP Project 3 Sample Console</title>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@4.5.3/dist/css/bootstrap.min.css" integrity="sha384-TX8t27EcRE3e/ihU7zmQxVncDAy5uIKz4rEkgIXeMed4M0jlfIDPvg6uqKI2xXr2" crossorigin="anonymous">
    <link href="https://fonts.googleapis.com/css?family=Source+Code+Pro" rel="stylesheet">
    <link rel="icon" type="image/png" href="https://cdn0.iconfinder.com/data/icons/small-n-flat/24/678068-terminal-512.png">
    <style>
        * {
            font-family: 'Source Code Pro', monospace;
            font-size: 1rem !important;
        }
        body {
            background-color: #212529;
        }
        pre {
            color: #cccccc;
        }
        b {
            color: #01b468;
        }
    </style>
</head>
<body>
    <table class="table table-dark table-bordered">
        <thead>
            <tr>
)";
    PRINT_FILE_LINE("");
    for (size_t i = 0; i < hosts_.size(); ++i) {
        output += ("                <th scope=\"col\">" + hosts_[i] + ":" + ports_[i] + "</th>\n");
    }
    PRINT_FILE_LINE("");

    output += R"(
            </tr>
        </thead>
        <tbody>
            <tr>
)";

    PRINT_FILE_LINE("");
    for (size_t i = 0; i < hosts_.size(); ++i) {
        output += ("                <td><pre id=\"s" + std::to_string(i) + "\" class=\"mb-0\"></pre></td>\n");
    }
    PRINT_FILE_LINE("");
    output += R"(
            </tr>
        </tbody>
    </table>
</body>
</html>
)";
    boost::asio::async_write(socket_client, boost::asio::buffer(output.c_str(), output.size()),
        [this](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                
            }
        });  

    client(io_context);
}

void np_console::parse_query_string(const std::string& query_string) {
    PRINT_FILE_LINE("");
    hosts_.clear();
    ports_.clear();
    files_.clear();

    std::vector<std::string> pairs;
    PRINT_FILE_LINE("");
    boost::split(pairs, query_string, boost::is_any_of("&"));
    PRINT_FILE_LINE("");
    PRINT_FILE_LINE("");
    for (const auto& pair : pairs) {
        std::vector<std::string> kv;
        PRINT_FILE_LINE("");
        boost::split(kv, pair, boost::is_any_of("="));
        PRINT_FILE_LINE("");
        if (kv.size() == 2) {
            PRINT_FILE_LINE("");
            if (kv[0].front() == 'h') {
                if(kv[1] == "")
                    break;
                PRINT_FILE_LINE("");
                hosts_.push_back(kv[1]);
                PRINT_FILE_LINE(kv[1]);
            } else if (kv[0].front() == 'p') {
                PRINT_FILE_LINE("");
                ports_.push_back(kv[1]);
                PRINT_FILE_LINE(kv[1]);
            } else if (kv[0].front() == 'f') {
                PRINT_FILE_LINE("");
                files_.push_back(kv[1]);
                PRINT_FILE_LINE(kv[1]);
            }
            PRINT_FILE_LINE("");
        }
    }
}
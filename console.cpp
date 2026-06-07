#include "np_console.h"

int main() {
    boost::asio::io_context io_context;
    np_console cgi(io_context);
    cgi.run(io_context);

    return 0;
}
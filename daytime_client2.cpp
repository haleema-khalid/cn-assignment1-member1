#include "net.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string host = "127.0.0.1";
    std::string port = "1313";

    if (argc >= 2) host = argv[1];
    if (argc >= 3) port = argv[2];

    std::string err;
    int fd = netlab::tcp_connect(host, port, err);
    if (fd < 0) {
        std::cerr << "Connection error to " << host << ":" << port << " -> " << err << "\n";
        return 1;
    }

    std::string data = netlab::recv_all(fd);
    netlab::close_fd(fd);

    if (data.empty()) {
        std::cerr << "Empty response from server\n";
        return 1;
    }

    std::cout << "Received from " << host << ":" << port << " -> " << data;
    if (data.back() != '\n') {
        std::cout << "\n";
    }
    return 0;
}

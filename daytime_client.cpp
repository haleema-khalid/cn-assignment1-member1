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
        std::cerr << "Connect failed (" << host << ":" << port << "): " << err << "\n";
        return 1;
    }

    std::string response = netlab::recv_all(fd);
    netlab::close_fd(fd);

    std::cout << "Server time: " << response;
    if (!response.empty() && response.back() != '\n') {
        std::cout << "\n";
    }
    return 0;
}

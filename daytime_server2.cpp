#include "net.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    int port = 1313;
    if (argc >= 2) {
        port = std::atoi(argv[1]);
    }
    if (port <= 0 || port > 65535) {
        std::cerr << "Invalid port: " << port << "\n";
        return 1;
    }

    std::string err;
    int listen_fd = netlab::tcp_listen(port, 16, err);
    if (listen_fd < 0) {
        std::cerr << "Listen failed on port " << port << ": " << err << "\n";
        return 1;
    }

    std::cout << "daytime_server2 listening on port " << port << "...\n";

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_fd < 0) {
            if (errno == EINTR) continue;
            std::cerr << "Accept failed: " << std::strerror(errno) << "\n";
            break;
        }

        char ip_str[INET_ADDRSTRLEN]{};
        ::inet_ntop(AF_INET, &client_addr.sin_addr, ip_str, sizeof(ip_str));
        uint16_t client_port = ntohs(client_addr.sin_port);

        std::time_t now = std::time(nullptr);
        std::string ts = std::ctime(&now);
        if (!ts.empty() && ts.back() == '\n') {
            ts.pop_back();
        }
        std::string payload = "Daytime v2 [" + ts + "]\n";

        netlab::send_all(client_fd, payload);
        netlab::close_fd(client_fd);

        std::cout << "Served client " << ip_str << ":" << client_port << " -> " << ts << "\n";
    }

    netlab::close_fd(listen_fd);
    return 0;
}

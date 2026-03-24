#pragma once
#pragma once
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <functional>
#include <thread>
#include <vector>
#include <memory>
#include <iostream>
#pragma comment(lib, "ws2_32.lib")
class Server {
public:
    Server(int port) : port_(port) {}

    void start(std::function<void(int)> handle_client) {
        sock_ = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port = htons(port_);

        bind(sock_, (struct sockaddr*)&addr, sizeof(addr));
        listen(sock_, 5);

        std::thread([this, handle_client] {
            while (true) {
                int client_sock = accept(sock_, nullptr, nullptr);
                if (client_sock >= 0)
                    std::thread(handle_client, client_sock).detach();
            }
            }).detach();
    }

    ~Server() { if (sock_ >= 0) closesocket(sock_); }

private:
    int sock_{ -1 };
    int port_;
};
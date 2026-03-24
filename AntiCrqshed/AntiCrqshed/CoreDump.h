#pragma once
#include <string>
#include <WinSock2.h>
#include  <WS2tcpip.h>

#include <memory>
#pragma comment(lib, "ws2_32.lib")
class Client {
public:
    Client(const std::string& host, int port)
        : host_(host), port_(port) {
    }

    bool connect_server() {
        sock_ = socket(AF_INET, SOCK_STREAM, 0);
        if (sock_ < 0) return false;

        sockaddr_in serv_addr{};
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port_);
        inet_pton(AF_INET, host_.c_str(), &serv_addr.sin_addr);

        return ::connect(sock_, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) >= 0;
    }

    void send_msg(const std::string& msg) {
        ::send(sock_, msg.c_str(), msg.size(), 0);
    }

    ~Client() { if (sock_ >= 0) closesocket(sock_); }

private:
    int sock_{ -1 };
    std::string host_;
    int port_;
};
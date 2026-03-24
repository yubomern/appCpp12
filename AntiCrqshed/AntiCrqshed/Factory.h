#pragma once
#pragma once
#include <memory>
#include "CoreDump.h"
#include "Server.h"

class Factory {
public:
    static std::unique_ptr<Client> create_client(const std::string& host, int port) {
        return std::make_unique<Client>(host, port);
    }

    static std::unique_ptr<Server> create_server(int port) {
        return std::make_unique<Server>(port);
    }
};
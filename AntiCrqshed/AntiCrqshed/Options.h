#pragma once
#include <string>

struct Options {
    int port = 8087;
    std::string host = "127.0.0.1";
    bool verbose = true;
};
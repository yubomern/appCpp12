#pragma once
#pragma once
#include <string>
#include <memory>
#include <array>
#include <iostream>
#include  <cstdio>

class CommandRunner {
public:
    static std::string run(const std::string& cmd) {
        std::array<char, 128> buffer{};
        std::string result;
        std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(cmd.c_str(), "r"), _pclose);
        if (!pipe) throw std::runtime_error("popen() failed!");

        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
            result += buffer.data();
        }
        return result;
    }
};
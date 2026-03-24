#pragma once
#include <iostream>
#include <mutex>
#include <memory>

class Logger {
public:
    static Logger& instance() {
        static Logger logger;
        return logger;
    }

    void log(const std::string& msg) {
        std::lock_guard<std::mutex> lock(mu_);
        std::cout << "[LOG] " << msg << std::endl;
    }

private:
    Logger() = default;
    std::mutex mu_;
};
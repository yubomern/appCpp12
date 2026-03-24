#pragma once
// Logger.cpp
#include <iostream>
#include <fstream>
#include <mutex>
#include <string>
#include <chrono>
#include <thread>

class Logger {
public:
    static Logger& instance() {
        static Logger logger;
        return logger;
    }

    void log(const std::string& msg) {
        std::lock_guard<std::mutex> lock(mu_);
        std::ofstream ofs("log.txt", std::ios::app);
        if (ofs) {
            ofs << msg << std::endl;
        }
        std::cout << msg << std::endl;
    }

private:
    Logger() {
        // clear old logs
        std::ofstream ofs("log.txt", std::ios::trunc);
    }
    std::mutex mu_;
};

// Example usage
int main() {
    for (int i = 0; i < 20; ++i) {
        Logger::instance().log("Log message #" + std::to_string(i));
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    return 0;
}
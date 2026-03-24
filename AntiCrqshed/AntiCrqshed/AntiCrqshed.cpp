#include "Platform.h"
#include "SystemMetrics.h"
#include "Factory.h"
#include "CommandRunner.h"
#include "Options.h"
#include <iostream>
#include <iostream>
#include <thread>
#include <vector>
#include <fstream>
#include "ThreadSafeQueue.h"
#include <memory>

void producer(ThreadSafeQueue<std::string>& queue) {
    for (int i = 1; i <= 5; ++i) {
        std::string msg = "Message " + std::to_string(i);
        std::cout << "[Producer] Pushing: " << msg << std::endl;
        queue.push(msg);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void consumer(ThreadSafeQueue<std::string>& queue) {
    for (int i = 0; i < 5; ++i) {
        auto msg = queue.pop();
        std::cout << "[Consumer] Popped: " << *msg << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

void file_writer(const std::string& filename, const std::vector<std::string>& lines) {
    std::ofstream ofs(filename, std::ios::out);
    if (!ofs) {
        std::cerr << "Cannot open file for writing: " << filename << std::endl;
        return;
    }
    for (const auto& line : lines) {
        ofs << line << std::endl;
    }
    ofs.close();
}

void file_reader(const std::string& filename) {
    std::ifstream ifs(filename, std::ios::in);
    if (!ifs) {
        std::cerr << "Cannot open file for reading: " << filename << std::endl;
        return;
    }
    std::string line;
    while (std::getline(ifs, line)) {
        std::cout << "[FileReader] " << line << std::endl;
    }
    ifs.close();
}

int mainsafe() {
    // Thread-safe queue example
    ThreadSafeQueue<std::string> queue;

    std::thread prod(producer, std::ref(queue));
    std::thread cons(consumer, std::ref(queue));

    prod.join();
    cons.join();

    // Smart pointers example
    std::shared_ptr<std::string> shared_msg = std::make_shared<std::string>("Hello Shared Pointer!");
    std::unique_ptr<std::string> unique_msg = std::make_unique<std::string>("Hello Unique Pointer!");

    std::cout << *shared_msg << std::endl;
    std::cout << *unique_msg << std::endl;

    // File write/read example
    std::vector<std::string> data = { "Line 1", "Line 2", "Line 3" };
    std::string filename = "log.txt";
    file_writer(filename, data);
    file_reader(filename);

    return 0;
}
int main() {
    Options opt;

    Logger::instance().log("Starting server...");

    auto server = Factory::create_server(opt.port);

    std::this_thread::sleep_for(std::chrono::microseconds(500));
    server->start([](int client_sock) {
        Logger::instance().log("New client connected!");
        // handle client (simple echo)
        char buffer[1024];
        int n = recv(client_sock, buffer, sizeof(buffer),0);
        if (n > 0) send(client_sock, buffer, n,0);
        closesocket(client_sock);
        });
    std::this_thread::sleep_for(std::chrono::microseconds(500));
    mainsafe();
    ThreadPool pool(4);
    pool.enqueue([] {
        Logger::instance().log("ThreadPool task running.");
        });
    std::this_thread::sleep_for(std::chrono::microseconds(500));
    std::string ls_output = CommandRunner::run("python main.py");
    Logger::instance().log("Command output:\n" + ls_output);
    std::string ls_output_v = CommandRunner::run("python queue.py 127.0.0.1 8085");
    std::this_thread::sleep_for(std::chrono::microseconds(500));
    std::string ls_output_log = CommandRunner::run("python log.py");
    std::this_thread::sleep_for(std::chrono::microseconds(500));
    std::string ls_output_logv = CommandRunner::run("python app_tcp.py");
    while (true) { std::this_thread::sleep_for(std::chrono::seconds(1)); }
    return 0;
}
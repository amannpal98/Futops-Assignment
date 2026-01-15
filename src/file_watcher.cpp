#include "file_watcher.h"
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>

void FileWatcher::watch(const std::string& path,
                        BlockingQueue<std::string>& queue) {

    std::ifstream file(path);
    if (!file) {
        std::cerr << "Log file missing: " << path << std::endl;
        exit(2);
    }

    std::string line;
    while (true) {
        while (std::getline(file, line)) {
            queue.push(line);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
        file.clear();
    }
}


#include "log_worker.h"
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <ctime>

static std::string extractLevel(const std::string& log) {
    if (log.find("INFO") != std::string::npos) return "INFO";
    if (log.find("WARNING") != std::string::npos) return "WARNING";
    if (log.find("DEBUG") != std::string::npos) return "DEBUG";
    if (log.find("ERROR") != std::string::npos) return "ERROR";
    return "INVALID";
}

void LogWorker::process(BlockingQueue<std::string>& queue) {

    std::unordered_map<std::string, int> stats;
    std::ofstream errorOut("logs/error.log", std::ios::app);
    time_t lastReport = time(nullptr);

    while (true) {
        std::string entry = queue.take();
        std::string level = extractLevel(entry);

        stats[level]++;

        if (level == "ERROR") {
            errorOut << entry << std::endl;
        }

        if (time(nullptr) - lastReport >= 10) {
            std::cout << "\n=== Live Log Summary ===\n";
            for (auto& s : stats)
                std::cout << s.first << " -> " << s.second << std::endl;
            lastReport = time(nullptr);
        }
    }
}


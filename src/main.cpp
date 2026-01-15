#include <iostream>
#include <thread>
#include <csignal>

#include "file_watcher.h"
#include "log_worker.h"

void onExit(int) {
    std::cout << "\nService stopped safely\n";
    exit(0);
}

int main() {
    signal(SIGINT, onExit);

    BlockingQueue<std::string> queue;
    FileWatcher watcher;
    LogWorker worker;

    std::thread t1(&FileWatcher::watch, &watcher,
                   "logs/app.log", std::ref(queue));
    std::thread t2(&LogWorker::process, &worker, std::ref(queue));

    t1.join();
    t2.join();
    return 0;
}


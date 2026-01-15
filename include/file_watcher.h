#pragma once
#include <string>
#include "blocking_queue.h"

class FileWatcher {
public:
    void watch(const std::string& path, BlockingQueue<std::string>& queue);
};


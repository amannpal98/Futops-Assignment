#pragma once
#include <string>
#include "blocking_queue.h"

class LogWorker {
public:
    void process(BlockingQueue<std::string>& queue);
};


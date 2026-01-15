#ifndef BLOCKING_QUEUE_H
#define BLOCKING_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>

template<typename T>
class BlockingQueue {
private:
    std::queue<T> buffer;
    std::mutex lock;
    std::condition_variable notifier;

public:
    void push(const T& item) {
        {
            std::lock_guard<std::mutex> guard(lock);
            buffer.push(item);
        }
        notifier.notify_one();
    }

    T take() {
        std::unique_lock<std::mutex> guard(lock);
        notifier.wait(guard, [&] { return !buffer.empty(); });
        T item = buffer.front();
        buffer.pop();
        return item;
    }
};

#endif


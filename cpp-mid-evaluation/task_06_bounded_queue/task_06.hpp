#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>
#include <utility>

template <typename T>
class BoundedQueue
{
public:
    explicit BoundedQueue(std::size_t capacity)
        : capacity_(capacity)
    {
        if (capacity == 0)
            throw std::invalid_argument("zero");
    }
    bool push(T value);
    std::optional<T> pop();
    void close();

private:
    std::size_t capacity_;

    bool _closed = false;

    std::queue<T> _queue;

    std::condition_variable _cv;
    std::mutex _mtx;
};

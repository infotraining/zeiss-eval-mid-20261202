#include "task_06.hpp"

template <typename T>
bool BoundedQueue<T>::push(T value)
{
    std::unique_lock<std::mutex> lock(_mtx);

    _cv.wait(lock, [this] { return _queue.size() < capacity_ || _closed; });

    if (_closed)
        return false;

    _queue.push(value);
    _cv.notify_all();
    return true;
}

template <typename T>
std::optional<T> BoundedQueue<T>::pop()
{
    std::unique_lock<std::mutex> lock(_mtx);

    _cv.wait(lock, [this] { return !_queue.empty() || _closed; });

    if (_queue.empty())
        return std::nullopt;

    auto t = _queue.front();
    _queue.pop();
    _cv.notify_all();
    return t;
}

template <typename T>
void BoundedQueue<T>::close()
{
    std::lock_guard<std::mutex> lock(_mtx);
    _closed = true;
    _cv.notify_all();
}

template class BoundedQueue<int>;

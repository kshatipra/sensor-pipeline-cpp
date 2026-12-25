#pragma once

#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <optional>
#include <utility>

// A queue that two threads can use at the same time.
// When it is full, the OLDEST item is dropped: for a sensor, new data matters most.
template <typename T>
class SafeQueue
{
public:
    explicit SafeQueue(std::size_t max_size) : max_size_(max_size) {}

    void push(T item)
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (items_.size() == max_size_) {
                items_.pop_front();
                ++dropped_;
            }
            items_.push_back(std::move(item));
        }  // unlock first, then wake the waiting thread
        item_added_.notify_one();
    }

    // Waits until there is an item. Returns nothing once the queue is closed and empty.
    std::optional<T> pop()
    {
        std::unique_lock<std::mutex> lock(mutex_);
        item_added_.wait(lock, [this] { return !items_.empty() || closed_; });
        if (items_.empty()) {
            return std::nullopt;
        }
        T item = std::move(items_.front());
        items_.pop_front();
        return item;
    }

    // Says that no more items will come, so that a waiting thread can finish.
    void close()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            closed_ = true;
        }
        item_added_.notify_all();
    }

    std::size_t dropped() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return dropped_;
    }

private:
    const std::size_t max_size_;
    mutable std::mutex mutex_;
    std::condition_variable item_added_;
    std::deque<T> items_;
    std::size_t dropped_ = 0;
    bool closed_ = false;
};

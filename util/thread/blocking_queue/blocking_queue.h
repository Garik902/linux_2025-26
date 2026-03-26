#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <stdexcept>

template<typename T>
class blocking_queue {
private:
    std::queue<T> q;
    size_t cap;
    std::mutex mutex_;
    std::condition_variable ne;
    std::condition_variable nf;
    bool stopped_ = false;

public:
    explicit blocking_queue(size_t cap)
        : cap(cap) {}

    void push(const T& value) {
        std::unique_lock<std::mutex> lock(mutex_);
        nf.wait(lock, [this]{
            return q.size() < cap || stopped_;
        });
        if (stopped_) return;
        q.push(value);
        ne.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        ne.wait(lock, [this]{
            return !q.empty() || stopped_;
        });
        if (stopped_ && q.empty())
            throw std::runtime_error("queue stopped");
        T value = q.front();
        q.pop();
        nf.notify_one();
        return value;
    }

    void stop() {
        std::unique_lock<std::mutex> lock(mutex_);
        stopped_ = true;
        ne.notify_all();
        nf.notify_all();
    }

    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(mutex_);
        if(q.empty()) return false;
        value = q.front();
        q.pop();
        nf.notify_one();
        return true;
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(mutex_);
        return q.size();
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mutex_);
        return q.empty();
    }

    bool full() {
        std::lock_guard<std::mutex> lock(mutex_);
        return q.size() == cap;
    }
};
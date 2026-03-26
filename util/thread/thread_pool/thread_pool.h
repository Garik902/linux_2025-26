#pragma once
#include <thread>
#include <vector>
#include <future>
#include <functional>
#include "../blocking_queue/blocking_queue.h"

class thread_pool {
private:
    std::vector<std::thread> workers_;
    blocking_queue<std::function<void()>> tasks_{1024};

public:
    thread_pool() {
        size_t num_threads = std::thread::hardware_concurrency();
        for (size_t i = 0; i < num_threads; ++i) {
            workers_.emplace_back([this] {
                while (true) {
                    try {
                        auto task = tasks_.pop();
                        task();
                    } catch (...) {
                        return; // queue was stopped, exit thread
                    }
                }
            });
        }
    }

    template<typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args)
        -> std::future<typename std::result_of<F(Args...)>::type>
    {
        using return_type = typename std::result_of<F(Args...)>::type;

        auto task = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );

        std::future<return_type> result = task->get_future();
        tasks_.push([task]() { (*task)(); });
        return result;
    }

    ~thread_pool() {
        tasks_.stop();
        for (auto& worker : workers_)
            worker.join();
    }
};
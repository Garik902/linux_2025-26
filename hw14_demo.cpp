#include <iostream>
#include "util/thread/thread_pool/thread_pool.h"

int main() {
    thread_pool pool;

    auto f1 = pool.enqueue([](int a, int b) { return a + b; }, 3, 4);
    auto f2 = pool.enqueue([]() {
        return std::string("hello from thread pool");
    });

    std::cout << "3 + 4 = " << f1.get() << std::endl;
    std::cout << f2.get() << std::endl;

    return 0;
}

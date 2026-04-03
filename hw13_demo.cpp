#include <iostream>
#include <thread>
#include "util/thread/blocking_queue/blocking_queue.h"

blocking_queue<int> q(5);

void producer() {
    for(int i = 1; i <= 10; i++) {
        q.push(i);
        std::cout << "Produced: " << i << std::endl;
    }
}

void consumer() {
    for(int i = 1; i <= 10; i++) {
        int v = q.pop();
        std::cout << "Consumed: " << v << std::endl;
    }
}

int main() {

    std::thread p(producer);
    std::thread c(consumer);

    p.join();
    c.join();

    return 0;
}
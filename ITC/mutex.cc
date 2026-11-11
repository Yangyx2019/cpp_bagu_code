// Linux: g++ -std=c++17 -Wall -Wextra -pthread 03_mutex.cpp -o mutex && ./mutex
// std::mutex：同一时刻只允许一个线程进入临界区。
#include <cassert>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    std::mutex mutex;
    int counter = 0;
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 10000; ++j) {
                // 构造时 lock()，离开作用域时 unlock()，包括异常退出。
                std::lock_guard<std::mutex> guard(mutex);
                ++counter;
            }
        });
    }
    for (auto& t : threads) t.join();
    // join 后没有其他线程再修改 counter，此时读取不必加锁。
    assert(counter == 40000);
    std::cout << "counter = " << counter << " (expected 40000)\n";
    // mutex 自动析构；不能在仍有线程使用它时析构。
}

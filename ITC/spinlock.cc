// Linux: g++ -std=c++17 -Wall -Wextra -pthread 02_spinlock.cpp -o spinlock && ./spinlock
// 自旋锁：竞争时忙等待。临界区要短，锁内不要做 sleep、I/O 等耗时操作。
#include <pthread.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <vector>

void check(int rc) {
    if (rc != 0) {
        std::fprintf(stderr, "pthread error: %s\n", std::strerror(rc));
        std::exit(EXIT_FAILURE);
    }
}

int main() {
    pthread_spinlock_t lock;
    // PROCESS_PRIVATE 表示仅在同一进程的线程之间使用。
    check(pthread_spin_init(&lock, PTHREAD_PROCESS_PRIVATE));
    int counter = 0;
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 10000; ++j) {
                check(pthread_spin_lock(&lock));
                ++counter; // ++ 不是原子操作，必须保护
                check(pthread_spin_unlock(&lock));
            }
        });
    }
    for (auto& t : threads) t.join();
    assert(counter == 40000);
    std::printf("counter = %d (expected 40000)\n", counter);
    check(pthread_spin_destroy(&lock));
}
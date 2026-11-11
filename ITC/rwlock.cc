// Linux: g++ -std=c++17 -Wall -Wextra -pthread 01_rwlock.cpp -o rwlock && ./rwlock
// 读写锁：多个读者可以同时持锁；写者与所有读者、其他写者互斥。
#include <pthread.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <vector>

// pthread 接口直接返回错误码，不应使用 perror() 解释它。
void check(int rc) {
    if (rc != 0) {
        std::fprintf(stderr, "pthread error: %s\n", std::strerror(rc));
        std::exit(EXIT_FAILURE);
    }
}

int main() {
    pthread_rwlock_t lock;
    check(pthread_rwlock_init(&lock, nullptr));
    int number = 0;
    int twice = 0; // 始终应满足 twice == 2 * number
    std::vector<std::thread> threads;

    for (int i = 0; i < 2; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 10000; ++j) {
                check(pthread_rwlock_wrlock(&lock)); // 写锁：独占
                ++number;
                twice = 2 * number;
                check(pthread_rwlock_unlock(&lock));
            }
        });
    }
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 10000; ++j) {
                check(pthread_rwlock_rdlock(&lock)); // 读锁：允许其他读者进入
                assert(twice == 2 * number);
                // 持有读锁时不能修改共享数据；读取两个变量都必须在锁内。
                check(pthread_rwlock_unlock(&lock));
            }
        });
    }
    for (auto& t : threads) t.join();
    assert(number == 20000);
    std::printf("number = %d, twice = %d (expected 20000, 40000)\n", number, twice);
    // 所有使用者结束后，才可以销毁锁。
    check(pthread_rwlock_destroy(&lock));
}
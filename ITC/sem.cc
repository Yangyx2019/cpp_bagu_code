// Linux: g++ -std=c++17 -Wall -Wextra -pthread 04_semaphore.cpp -o semaphore && ./semaphore
// 一个生产者、一个消费者，共享一个槽位。两个信号量实现双向交接。
#include <semaphore.h>
#include <cerrno>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <thread>

void check(int rc) {
    if (rc == -1) {
        std::perror("semaphore"); // sem_* 用 errno 报错
        std::exit(EXIT_FAILURE);
    }
}

void wait_sem(sem_t* sem) {
    int rc;
    do {
        rc = sem_wait(sem); // 计数 > 0 时减一；为 0 时阻塞
    } while (rc == -1 && errno == EINTR); // 被信号中断则重试
    check(rc);
}

int main() {
    sem_t empty;
    sem_t ready;
    // pshared=0：同一进程的线程之间共享。
    // 跨进程使用需要 pshared!=0，且 sem_t 本身必须放在共享内存中。
    check(sem_init(&empty, 0, 1)); // 初始有一个空槽
    check(sem_init(&ready, 0, 0)); // 初始没有可读数据
    int slot = 0;
    int sum = 0;

    std::thread producer([&] {
        for (int value = 1; value <= 5; ++value) {
            wait_sem(&empty); // 消费者读完，才能覆盖旧数据
            slot = value;
            check(sem_post(&ready)); // 加一，通知有数据
        }
    });
    std::thread consumer([&] {
        for (int i = 0; i < 5; ++i) {
            wait_sem(&ready); // 生产者写完，才能读取
            int value = slot;
            check(sem_post(&empty)); // 已复制到局部变量，可释放槽位
            sum += value;
            std::printf("consumed: %d\n", value);
        }
    });
    producer.join();
    consumer.join();
    assert(sum == 15);
    std::printf("sum = %d (expected 15)\n", sum);
    check(sem_destroy(&ready));
    check(sem_destroy(&empty));
    // 信号量没有“必须由加锁线程解锁”的所有权限制，可以跨线程 post。
}
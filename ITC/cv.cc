// Linux: g++ -std=c++17 -Wall -Wextra -pthread 05_condition_variable.cpp -o condition_variable && ./condition_variable
// 正确名称是 condition_variable。示例：生产任务，消费者等待任务并处理。
#include <cassert>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

int main() {
    std::mutex mutex;
    std::condition_variable cv;
    std::queue<int> tasks;
    bool done = false;
    int sum = 0;

    std::thread consumer([&] {
        while (true) {
            int value;
            {
                std::unique_lock<std::mutex> lock(mutex);
                // 条件不成立时：原子地释放锁并等待；返回前重新获取锁。
                // 使用谓词处理虚假唤醒。tasks 和 done 都由同一把 mutex 保护。
                cv.wait(lock, [&] { return done || !tasks.empty(); });
                // 即使生产结束，也要先取完队列中的剩余任务。
                if (done && tasks.empty()) break;
                value = tasks.front();
                tasks.pop();
            } // 解锁后处理任务，避免长时间占有队列锁
            sum += value;
            std::cout << "consumed: " << value << '\n';
        }
    });
    std::thread producer([&] {
        for (int value = 1; value <= 5; ++value) {
            {
                std::lock_guard<std::mutex> lock(mutex);
                tasks.push(value);
            }
            cv.notify_one(); // 修改状态后通知；此处在解锁后通知
        }
        {
            std::lock_guard<std::mutex> lock(mutex);
            done = true;
        }
        cv.notify_all(); // 唤醒等待者，让它检查结束条件
    });
    producer.join();
    consumer.join();
    assert(sum == 15);
    std::cout << "sum = " << sum << " (expected 15)\n";
    // 通知本身不累计次数。状态才是依据，先通知后 wait 也会检查谓词。
}
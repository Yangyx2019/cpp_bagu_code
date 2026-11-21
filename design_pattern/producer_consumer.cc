
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <vector>

template <typename T>
class BlockingQueue {
public:
    explicit BlockingQueue(size_t capacity)
        : capacity_(capacity) {}

    // 生产者
    void push(const T& value) {
        std::unique_lock<std::mutex> lock(mtx_);

        // 队列满了就等待
        notFull_.wait(lock, [&] {
            return queue_.size() < capacity_;
        });

        queue_.push(value);

        // 通知消费者
        notEmpty_.notify_one();
    }

    // 消费者
    T pop() {
        std::unique_lock<std::mutex> lock(mtx_);

        // 队列为空就等待
        notEmpty_.wait(lock, [&] {
            return !queue_.empty();
        });

        T value = queue_.front();
        queue_.pop();

        // 通知生产者
        notFull_.notify_one();

        return value;
    }

private:
    std::queue<T> queue_;
    size_t capacity_;

    std::mutex mtx_;

    std::condition_variable notEmpty_;
    std::condition_variable notFull_;
};

int main() {
    BlockingQueue<int> queue(5);

    // 生产者
    std::thread producer([&] {
        for (int i = 0; i < 10; ++i) {
            queue.push(i);
            std::cout << "produce: " << i << std::endl;
        }
    });

    // 消费者
    std::thread consumer([&] {
        for (int i = 0; i < 10; ++i) {
            int value = queue.pop();
            std::cout << "consume: " << value << std::endl;
        }
    });

    producer.join();
    consumer.join();

    return 0;
}

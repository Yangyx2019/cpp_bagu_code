#include <iostream>
#include <memory>

// 状态接口
class ConnectionState {
public:
    virtual void send() = 0;
    virtual ~ConnectionState() = default;
};

class DisconnectedState : public ConnectionState {
public:
    void send() override {
        std::cout << "未连接，无法发送\n";
    }
};

class ConnectedState : public ConnectionState {
public:
    void send() override {
        std::cout << "已连接，发送数据\n";
    }
};

// 上下文：连接对象
class Connection {
    std::unique_ptr<ConnectionState> state_;

public:
    Connection()
        : state_(std::make_unique<DisconnectedState>()) {}

    void connect() {
        // 示例假设连接成功
        state_ = std::make_unique<ConnectedState>();
    }

    void close() {
        state_ = std::make_unique<DisconnectedState>();
    }

    void send() {
        state_->send();
    }
};

int main() {
    Connection connection;

    connection.send(); // 未连接，无法发送

    connection.connect();
    connection.send(); // 已连接，发送数据

    connection.close();
    connection.send(); // 未连接，无法发送
}
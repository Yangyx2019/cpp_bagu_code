#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Request {
    bool loggedIn;
    std::string body;
};

class Handler {
protected:
    std::unique_ptr<Handler> next_;

    bool passToNext(const Request& request) {
        if (next_) {
            return next_->handle(request);
        }
        return true;
    }

public:
    void setNext(std::unique_ptr<Handler> next) {
        next_ = std::move(next);
    }

    virtual bool handle(const Request& request) = 0;
    virtual ~Handler() = default;
};

class AuthHandler : public Handler {
public:
    bool handle(const Request& request) override {
        if (!request.loggedIn) {
            std::cout << "鉴权失败，终止处理\n";
            return false;
        }

        std::cout << "鉴权通过\n";
        return passToNext(request);
    }
};

class ParameterHandler : public Handler {
public:
    bool handle(const Request& request) override {
        if (request.body.empty()) {
            std::cout << "参数为空，终止处理\n";
            return false;
        }

        std::cout << "参数检查通过\n";
        return passToNext(request);
    }
};

int main() {
    auto chain = std::make_unique<AuthHandler>();
    chain->setNext(std::make_unique<ParameterHandler>());

    Request request{true, "hello"};

    if (chain->handle(request)) {
        std::cout << "开始业务处理\n";
    }
}
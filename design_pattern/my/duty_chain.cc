#include <iostream>

using namespace std;

class Handler {
// 因为has a uniqur_ptr 所以Handler的拷贝被编译器禁用了
public:
    virtual ~Handler() = default;
    virtual bool handle() = 0;
    void setNext(std::unique_ptr<Handler> next) {
        next_ = std::move(next);
    }

    bool passtoNext() {
        if (next_ != nullptr) {
            return next_->handle();
        }
        return true;
    }

private:
    std::unique_ptr<Handler> next_;
};

class AuthHandler : public Handler {
public:
    bool handle() override {
        cout << "auto ok" << endl;
        return passtoNext();
    };
};


class NormOpHandler : public Handler {
public:
    bool handle() override {
        cout << "norm op ok" << endl;
        return passtoNext();
    };
};

int main() {
    auto ahPtr = std::make_unique<AuthHandler>();
    auto nhPtr = std::make_unique<NormOpHandler>();
    ahPtr->setNext(std::move(nhPtr));

    ahPtr->handle();
}
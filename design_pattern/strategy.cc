#include <iostream>
#include <memory>
#include <utility>

// 策略接口
class PaymentStrategy {
public:
    virtual void pay(int amount) = 0;
    virtual ~PaymentStrategy() = default;
};

// 具体策略：支付宝
class Alipay : public PaymentStrategy {
public:
    void pay(int amount) override {
        std::cout << "支付宝支付：" << amount << " 元\n";
    }
};

// 具体策略：微信
class WechatPay : public PaymentStrategy {
public:
    void pay(int amount) override {
        std::cout << "微信支付：" << amount << " 元\n";
    }
};

// 使用策略的业务类
class PaymentService {
    std::unique_ptr<PaymentStrategy> strategy_;

public:
    explicit PaymentService(std::unique_ptr<PaymentStrategy> strategy)
        : strategy_(std::move(strategy)) {}

    void setStrategy(std::unique_ptr<PaymentStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    void checkout(int amount) {
        // 示例约定 strategy_ 始终非空
        strategy_->pay(amount);
    }
};

int main() {
    PaymentService service(std::make_unique<Alipay>());
    service.checkout(100);

    service.setStrategy(std::make_unique<WechatPay>());
    service.checkout(200);
}
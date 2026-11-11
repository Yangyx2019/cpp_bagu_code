#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Coffee {
public:
    virtual int price() const = 0;
    virtual std::string description() const = 0;
    virtual ~Coffee() = default;
};

class PlainCoffee : public Coffee {
public:
    int price() const override {
        return 10;
    }

    std::string description() const override {
        return "咖啡";
    }
};

// 牛奶装饰器：自己也是 Coffee，同时包着一个 Coffee
class Milk : public Coffee {
    std::unique_ptr<Coffee> inner_;

public:
    explicit Milk(std::unique_ptr<Coffee> inner)
        : inner_(std::move(inner)) {}

    int price() const override {
        return inner_->price() + 5;
    }

    std::string description() const override {
        return inner_->description() + "+牛奶";
    }
};

// 糖装饰器
class Sugar : public Coffee {
    std::unique_ptr<Coffee> inner_;

public:
    explicit Sugar(std::unique_ptr<Coffee> inner)
        : inner_(std::move(inner)) {}

    int price() const override {
        return inner_->price() + 2;
    }

    std::string description() const override {
        return inner_->description() + "+糖";
    }
};

int main() {
    std::unique_ptr<Coffee> coffee =
        std::make_unique<PlainCoffee>();

    coffee = std::make_unique<Milk>(std::move(coffee));
    coffee = std::make_unique<Sugar>(std::move(coffee));

    std::cout << coffee->description() << "\n";
    std::cout << coffee->price() << " 元\n";
}
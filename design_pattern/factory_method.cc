#include <iostream>
#include <memory>

/**
 * 工厂方法模式定义一个创建对象的接口，让子类决定实例化哪个具体类。
 * 使用对象的业务代码依赖产品接口，通过工厂方法获取对象，
 * 从而减少业务流程对具体产品类型的依赖。
 * 
 */

// ---------- 产品：运输工具 ----------

class Transport {
public:
    virtual void deliver() = 0;
    virtual ~Transport() = default;
};

class Truck : public Transport {
public:
    void deliver() override {
        std::cout << "使用卡车运输\n";
    }
};

class Ship : public Transport {
public:
    void deliver() override {
        std::cout << "使用轮船运输\n";
    }
};

// ---------- 工厂：物流公司 ----------

class Logistics {
public:
    virtual ~Logistics() = default;

    // 所有物流公司共用的业务流程
    void deliverOrder() {
        std::cout << "准备货物\n";

        auto transport = createTransport(); // 具体创建什么，由子类决定
        transport->deliver();

        std::cout << "完成订单\n";
    }

protected:
    // 这个虚函数，就是“工厂方法”
    virtual std::unique_ptr<Transport> createTransport() = 0;
};

// 陆运公司：创建卡车
class RoadLogistics : public Logistics {
protected:
    std::unique_ptr<Transport> createTransport() override {
        return std::make_unique<Truck>();
    }
};

// 海运公司：创建轮船
class SeaLogistics : public Logistics {
protected:
    std::unique_ptr<Transport> createTransport() override {
        return std::make_unique<Ship>();
    }
};

int main() {
    std::unique_ptr<Logistics> company =
        std::make_unique<RoadLogistics>();

    company->deliverOrder();

    std::cout << "----- 切换为海运公司 -----\n";

    company = std::make_unique<SeaLogistics>();
    company->deliverOrder();
}
#include <iostream>
#include <memory>

using namespace std;

class Transport {
public:
    virtual void doDeliver() = 0;
    virtual ~Transport() = default;
};

class Trunk : public Transport {
    void doDeliver() override {
        cout << "trunk do deliver" << endl;
    }
};

class Ship : public Transport {
    void doDeliver() override {
        cout << "ship do deliver" << endl;
    }
};

class Company {
public:
    virtual ~Company() = default;
    void deliver() {
        std::cout << "准备货物" << endl;
        auto trans = getTransport();
        trans->doDeliver();
        std::cout << "完成" << endl;
    }
private:
    // virtual Transport getTransport() = 0; 这是一个典型错误，不能设计这个返回值，会发生对象切片，要么返回指针要么返回引用
    virtual std::unique_ptr<Transport> getTransport() = 0;
};


class ShipCompany : public Company {
    std::unique_ptr<Transport> getTransport() override {
        return std::make_unique<Ship>();
    }
};

class TrunkCompany : public Company {
    
    std::unique_ptr<Transport> getTransport() override {
        return std::make_unique<Trunk>();
    }
};

int main() {
    auto trunkC = TrunkCompany();
    trunkC.deliver();
    auto shipC = ShipCompany();
    shipC.deliver();
    return 0;
}

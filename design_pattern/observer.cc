#include <iostream>
#include <memory>
#include <vector>

// 观察者接口
class Observer {
public:
    virtual void update(int temperature) = 0;
    virtual ~Observer() = default;
};

class Display : public Observer {
public:
    void update(int temperature) override {
        std::cout << "显示屏：当前温度 " << temperature << "\n";
    }
};

class Alarm : public Observer {
public:
    void update(int temperature) override {
        if (temperature > 30) {
            std::cout << "报警器：温度过高！\n";
        }
    }
};

// 被观察者：温度传感器
class TemperatureSensor {
    std::vector<std::shared_ptr<Observer>> observers_;

public:
    void subscribe(std::shared_ptr<Observer> observer) {
        observers_.push_back(observer);
    }

    void setTemperature(int temperature) {
        // 状态发生变化，通知全部订阅者
        for (const auto& observer : observers_) {
            observer->update(temperature);
        }
    }
};

int main() {
    TemperatureSensor sensor;

    sensor.subscribe(std::make_shared<Display>());
    sensor.subscribe(std::make_shared<Alarm>());

    sensor.setTemperature(25);
    sensor.setTemperature(35);
}
#include <iostream>
#include <string>

// 业务期望的接口
class Printer {
public:
    virtual void print(const std::string& text) = 0;
    virtual ~Printer() = default;
};

// 已有的第三方组件，假设不能修改
class LegacyPrinter {
public:
    void oldPrint(const std::string& text) {
        std::cout << "旧打印机：" << text << "\n";
    }
};

// 适配器：对外提供新接口，对内调用旧接口
class PrinterAdapter : public Printer {
    LegacyPrinter& legacy_;

public:
    explicit PrinterAdapter(LegacyPrinter& legacy)
        : legacy_(legacy) {}

    void print(const std::string& text) override {
        legacy_.oldPrint(text);
    }
};

// 业务代码只认识 Printer
void printReport(Printer& printer) {
    printer.print("季度报表");
}

int main() {
    LegacyPrinter legacy;
    PrinterAdapter adapter(legacy);

    printReport(adapter);
}
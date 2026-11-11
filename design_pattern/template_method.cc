#include <iostream>

class ReportExporter {
public:
    virtual ~ReportExporter() = default;

    // 模板方法：规定流程及步骤顺序
    void exportReport() {
        readData();
        formatData();
        saveResult();
    }

protected:
    // 变化的步骤交给子类
    virtual void formatData() = 0;

private:
    void readData() {
        std::cout << "读取报表数据\n";
    }

    void saveResult() {
        std::cout << "保存导出结果\n";
    }
};

class CsvExporter : public ReportExporter {
protected:
    void formatData() override {
        std::cout << "转换为 CSV 格式\n";
    }
};

class PdfExporter : public ReportExporter {
protected:
    void formatData() override {
        std::cout << "转换为 PDF 格式\n";
    }
};

int main() {
    CsvExporter csv;
    csv.exportReport();

    std::cout << "-----\n";

    PdfExporter pdf;
    pdf.exportReport();
}
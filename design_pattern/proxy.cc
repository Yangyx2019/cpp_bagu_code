#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Image {
public:
    virtual void display() = 0;
    virtual ~Image() = default;
};

// 真实对象
class RealImage : public Image {
    std::string filename_;

public:
    explicit RealImage(std::string filename)
        : filename_(std::move(filename)) {
        std::cout << "从磁盘加载图片：" << filename_ << "\n";
    }

    void display() override {
        std::cout << "显示图片：" << filename_ << "\n";
    }
};

// 代理对象
class ImageProxy : public Image {
    std::string filename_;
    std::unique_ptr<RealImage> real_;

public:
    explicit ImageProxy(std::string filename)
        : filename_(std::move(filename)) {}

    void display() override {
        if (!real_) {
            real_ = std::make_unique<RealImage>(filename_);
        }

        real_->display();
    }
};

int main() {
    ImageProxy proxy("photo.png");

    std::cout << "代理已创建，图片尚未加载\n";

    Image& image = proxy;
    image.display(); // 第一次：加载并显示
    image.display(); // 第二次：直接显示
}
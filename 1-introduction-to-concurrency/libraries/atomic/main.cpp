#include <atomic>

class MyClass
{
public:
    int value{};
};

int main() {
    std::atomic<int> a;
    std::atomic<double> b{};
    std::atomic<MyClass> mc{};

    return 0;
}
#include <iostream>
#include <mutex>
#include <thread>

class MyDeadlock
{
public:
    std::mutex m1;
    std::mutex m2;
    int value1{};
    int value2{};
    
    void incrementValue1(int num) {
        for (int i = 0; i < num; i++) {
            m1.lock();
            m2.lock();
            value1++;
            m2.unlock();
            m1.unlock();            
        }
    }

    void incrementValue2(int num) {
        for (int i = 0; i < num; i++) {
            m1.lock();
            m2.lock();
            value2++;
            m2.unlock();
            m1.unlock();
        }
    }
};

int main() {
    MyDeadlock dl{};

    std::thread t1{ &MyDeadlock::incrementValue1, &dl, 1000 };
    std::thread t2{ &MyDeadlock::incrementValue2, &dl, 1000 };

    t1.join();
    t2.join();

    std::cout << dl.value1 << std::endl;
    std::cout << dl.value2 << std::endl;

    return 0;
}
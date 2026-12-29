#include <mutex>
#include <thread>
#include <chrono>
#include <iostream>

std::mutex m1;
std::mutex m2;
int value1{};
int value2{};

void incrementValue1(int num) {
    for (int i = 0; i < num; i++) {
        m1.lock();
        std::this_thread::sleep_for(std::chrono::nanoseconds(100));
        value1++;
        m1.unlock();
    }
}

void incrementValue2(int num) {
    for (int i = 0; i < num; i++) {
        m2.lock();
        value2++;
        m2.unlock();
    }
}

int main() {
    std::thread t1(incrementValue1, 1'000);
    std::thread t2(incrementValue2, 1'000);

    t1.join();
    t2.join();
    
    std::cout << value1 << std::endl;
    std::cout << value2 << std::endl;

    return 0;
}
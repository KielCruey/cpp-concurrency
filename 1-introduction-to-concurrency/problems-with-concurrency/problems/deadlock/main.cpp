#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>

std::mutex m1;
std::mutex m2;
int value1{};
int value2{};

void incrementValue1(int num) {
    for (int i = 0; i < num; i++) {
        m1.lock();
        // incrementValue1 function locks mutex1 (m1) then 
        // incrementValue2 function locks mutex2 (m2)
        // m1 and m2 are waiting for each other to finish,
        // and no unlocking function is next in line for both functions
        std::this_thread::sleep_for(std::chrono::seconds(1)); 
        m2.lock();
        value1++;
        m2.unlock();
        m1.unlock();
    }
}

void incrementValue2(int num) {
    for (int i = 0; i < num; i++) {
        m2.lock();
        m1.lock();
        value2++;
        m1.unlock();
        m2.unlock();
    }
}

int main() {
    std::thread t1(incrementValue1, 1'000'000);
    std::thread t2(incrementValue2, 1'000'000);

    t1.join();
    t2.join();

    // program never executes these lines
    std::cout << value1 << std::endl;
    std::cout << value2 << std::endl;

    return 0;
}
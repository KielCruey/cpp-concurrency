#include <thread>
#include <mutex>
#include <iostream>

// mutexes help preserve the critical section of read-modify-write (RMW) as well

std::mutex m;
int counter{};

void count() {
    for (int i = 0; i < 1'000'000; i++) {
        m.lock();
        counter += 1;
        m.unlock();
    }
}

int main() {
    std::thread t1{count};
    std::thread t2{count};

    t1.join();
    t2.join();

    std::cout << counter;

	return 0;
}
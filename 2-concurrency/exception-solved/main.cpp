#include <thread>
#include <mutex>
#include <iostream>
#include <exception>

// using lock guards help with exception handling without the program to deadlock

std::mutex m;
int counter{};

void count() {
    try {
        for (int i = 0; i < 1'000'000; i++) {
            std::lock_guard<std::mutex> lg(m);
            counter += 1;

            if (counter == 100'000)
                throw std::invalid_argument("error");
        }
    }
    catch (const std::exception &e) {
        std::cout << "counting error\n";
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
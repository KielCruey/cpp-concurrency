#include <thread>
#include <mutex>
#include <iostream>
#include <exception>

// shows the main issue using standard lock()/unlock() functions during an exceptions

std::mutex m;
int counter{};

void count() {
    try {
        for (int i = 0; i < 1'000'000; i++) {
            m.lock();
            counter += 1;

            // when this exception occurs, the unlock() function doesn't happen
            // causing the program to deadlock on an exception
            if (counter == 100'000)
                throw std::invalid_argument("error");
            
            m.unlock();
        }
    }
    catch (const std::exception& e) {
        std::cout << "counting error\n";
    }
}

int main() {
    std::thread t1{ count };
    std::thread t2{ count };

    t1.join();
    t2.join();

    std::cout << counter;

    return 0;
}
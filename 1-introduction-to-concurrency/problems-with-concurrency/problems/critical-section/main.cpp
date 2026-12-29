#include <thread>
#include <iostream>

// program should increment counter to 2 million, however it doesn't.
// proper concurrency mechanisms aren't used which causes this issue
int counter{};

void count() {
    for (int i = 0; i < 1'000'000; i++) {
        counter++;
    }
}

int main() {
    // we are calling the global counter to count to 1 million twice
    std::thread t1{count};
    std::thread t2{count};

    t1.join();
    t2.join();

    std::cout << counter;

    return 0;
}
#include <thread>
#include <mutex>
#include <iostream>

std::mutex m;
int counter{};

void count() {
    for (int i = 0; i < 1'000'000; i++) {
        std::lock_guard<std::mutex> lg(m);
        counter += 1;
    }
}

int main() {
    {
        std::jthread t1{ count };
        std::jthread t2{ count };
    }
    
    std::cout << counter;

	return 0;
}
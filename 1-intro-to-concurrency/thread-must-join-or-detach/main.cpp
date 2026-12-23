#include <thread>
#include <iostream>
#include <chrono>

// when you detach a thread, you can never reference it again

int counter{};

static void backgroundTask() {
    using namespace std::chrono_literals;

    while (true) {
        std::cout << "background task incomplete\n";
        std::this_thread::sleep_for(1s); // sleeps for 1 second
    }
}

static void count() {
    using namespace std::chrono_literals;
    for (int i = 0; i <= 10; i++) {
        std::cout << i << "\n";
        std::this_thread::sleep_for(0.5s);
    }
}

int main() {
    std::thread t1(backgroundTask); 
    std::thread t2(count);

    t1.detach(); // detached thread will last until the lifetime of the program
    t2.join(); // joined thread will complete its task and terminate

	return 0;
}
#include <mutex>
#include <thread>
#include <iostream>

// get_id, hardware_concurrency, native_handle, joinable

int counter{};

void count() {
    for (int i = 0; i < 1'000'000; i++) {
        counter++;
    }
}

int main() {
    std::thread t(count);

    std::thread::id id = t.get_id(); // thread's identification
    int hw = std::thread::hardware_concurrency(); // the maximum number of threads on your OS
    auto nh = t.native_handle(); // the operating system's address for the given thread

    std::cout << "is thread joinable? " << t.joinable() << "\n"; // 1 is false
    t.join();
    std::cout << "is thread joinable? " << t.joinable() << "\n"; // 0 is true

    std::cout << "counter: " << counter << "\n";
    std::cout << "id: " << id << "\n";
    std::cout << "hw threads: " << hw << "\n";
    std::cout << "native handle:" << nh << "\n";

    return 0;
}
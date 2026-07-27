#include <mutex>
#include <thread>
#include <iostream>

// mutex functions: lock, try_lock, lock

int exclusiveCounter{};
int sharedCounter{};

std::mutex em{}; // exclusive mutex
std::mutex sm{}; // shared mutex

void sharedCount() {
    for (int i = 0; i < 100; i++) {
        sm.lock();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        sharedCounter++;
        sm.unlock();

        std::cout << "sharedCounter:" << sharedCounter << "\n";
    }
}

void exclusiveCount() {
    // if try_lock succeeds, then the mutex automatically locks
    while (true) {
        if (sm.try_lock()) {
            sharedCounter++;
            sm.unlock();
        }
        else{
            em.lock();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            exclusiveCounter++;
            em.unlock();

            std::cout << "exclusiveCounter:" << exclusiveCounter << "\n";
        }
    }
}

int main() {
    std::thread et(exclusiveCount);
    std::thread st(sharedCount);

    et.detach(); // works in the background -- lifetime of the program
    st.join();

    return 0;
}
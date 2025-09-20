#include <iostream>
#include <vector>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <thread>
class Semaphore {
    std::mutex mtx;
    std::condition_variable cv;
    int count;
public:
    Semaphore(int initial_count) : count(initial_count) {}
    void acquire() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this] { return count > 0; });
        --count;
    }
    void release() {
        std::lock_guard<std::mutex> lock(mtx);
        ++count;
        cv.notify_one();
    }
};
std::vector<int> buffer;
std::mutex mtx;
Semaphore empty(5);
Semaphore full(0);
void producer(int id) {
    for (int i = 0; i < 5; ++i) {
        empty.acquire();
        std::lock_guard<std::mutex> lock(mtx);
        buffer.push_back(i);
        std::cout << "Producer " << id << " produced item: " << i << std::endl;
        full.release();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}
void consumer(int id) {
    for (int i = 0; i < 5; ++i) {
        full.acquire();
        std::lock_guard<std::mutex> lock(mtx);
        int item = buffer.back();
        buffer.pop_back();
        std::cout << "Consumer " << id << " consumed item: " << item << std::endl;
        empty.release();
        std::this_thread::sleep_for(std::chrono::milliseconds(700));
    }
}
int main() {
    std::thread producer1(producer, 1);
    std::thread producer2(producer, 2);
    std::thread consumer1(consumer, 1);
    std::thread consumer2(consumer, 2);
    producer1.join();
    producer2.join();
    consumer1.join();
    consumer2.join();
    return 0;
}

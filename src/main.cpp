#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

#include "ThreadSafeQueue.h"

int main() {
    ThreadSafeQueue<int> queue;
    std::mutex printMutex;

    auto worker = [&](int id) {
        while (auto item = queue.pop()) {
            std::lock_guard<std::mutex> lock(printMutex);
            std::cout << "Worker: " << id << " processed reading " << *item << '\n';
            std::this_thread::sleep_for(std::chrono::milliseconds(10)); 
        }
    };
    std::vector<std::thread> workers;
    for (int i = 0; i < 2; ++i) workers.emplace_back(worker, i);

    for (int i = 1; i <= 10; ++i) queue.push(i);
    queue.close();

    for (auto& t : workers) t.join();
    std::cout << "All readings processed\n";
}
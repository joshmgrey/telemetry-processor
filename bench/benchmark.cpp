#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <thread>
#include <vector>

#include "AnomalyDetector.h"
#include "TelemetryReading.h"
#include "ThreadSafeQueue.h"

namespace {

// Simulates per-reading processing cost (parsing, validation, etc.)
double simulateWork(const TelemetryReading& r) {
    double x = r.batteryPercent;
    for (int i = 0; i < 500; ++i) x = std::sqrt(x + i);
    return x;
}

double runBenchmark(int workerCount, int readingCount) {
    ThreadSafeQueue<TelemetryReading> queue;
    AnomalyDetector detector;

    auto start = std::chrono::steady_clock::now();

    std::vector<std::thread> workers;
    for (int i = 0; i < workerCount; ++i) {
        workers.emplace_back([&] {
            volatile double sink = 0;
            while (auto item = queue.pop()) {
                sink = sink + simulateWork(*item) + detector.detect(*item).size();
            }
        });
    }

    for (int i = 0; i < readingCount; ++i) {
        queue.push(TelemetryReading{1, "BenchSat", std::chrono::system_clock::now(), 
                                    50.0 + i % 50, 25.0, -70.0});
    }
    queue.close();
    for (auto& t : workers) t.join();

    std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
    return readingCount / elapsed.count();
}

} // namespace

int main() {
    constexpr int readingCount = 200000;
    std::cout << "Readings: " << readingCount
              << " | Hardware threads: " << std::thread::hardware_concurrency() << std::endl << std::endl;
    std::cout << std::left << std::setw(10) << "Workers" << "Readings/sec" << std::endl;

    for (int workers : {1, 2, 4, 8}) {
        double rate = runBenchmark(workers, readingCount);
        std::cout << std::left << std::setw(10) << workers
                  << std::fixed << std::setprecision(0) << rate << std::endl;
    }
              
}
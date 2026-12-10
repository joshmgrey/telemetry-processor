#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include <memory>
#include <atomic>

#include "AnomalyDetector.h"
#include "Satellite.h"
#include "TelemetryReading.h"
#include "ThreadSafeQueue.h"

int main() {
    ThreadSafeQueue<TelemetryReading> queue;
    std::mutex printMutex;
    AnomalyDetector detector;
    std::atomic<int> anomalyCount(0);

    auto worker = [&](int id) {
        while (auto item = queue.pop()) {
            auto anomalies = detector.detect(*item);
            {
                std::lock_guard<std::mutex> lock(printMutex);
                std::cout << "Worker " << id << ": " << *item;
                for (const auto& a : anomalies) std::cout << " [" << a << "]";
                std::cout << std::endl;
            }
            anomalyCount += static_cast<int>(anomalies.size()); 
        }
    };
    std::vector<std::thread> workers;
    for (int i = 0; i < 2; ++i) workers.emplace_back(worker, i);

    std::vector<std::unique_ptr<Satellite>> satellites;
    satellites.push_back(std::make_unique<Satellite>(1, "ISS (Zarya)", queue, 5));
    satellites.push_back(std::make_unique<Satellite>(2, "NOAA-20", queue, 5));
    satellites.push_back(std::make_unique<Satellite>(3, "Landsat 9", queue, 5));

    for (auto& s : satellites) s->start();
    for (auto& s : satellites) s-> join(); // wait for all producers first
    
    queue.close();                         // only then close the queue 

    for (auto& t : workers) t.join();
    std::cout << "Anomalies flagged: " << anomalyCount << std::endl;
    std::cout << "All readings processed" << std::endl;
}
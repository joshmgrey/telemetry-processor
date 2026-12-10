#pragma once

#include <string>
#include <thread>

#include "TelemetryReading.h"
#include "ThreadSafeQueue.h"

class Satellite {
public:
    Satellite(int id, std::string name, ThreadSafeQueue<TelemetryReading>& queue, int readingCount);
    ~Satellite();

    Satellite(const Satellite&) = delete;
    Satellite& operator=(const Satellite&) = delete;

    void start();
    void join();

private:
    void run();

    int id_;
    std::string name_;
    ThreadSafeQueue<TelemetryReading>& queue_;
    int readingCount_;
    std::thread thread_;
};
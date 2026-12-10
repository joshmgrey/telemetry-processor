#include "Satellite.h"

#include <chrono>
#include<random>

Satellite::Satellite(int id, std::string name, ThreadSafeQueue<TelemetryReading>& queue, int readingCount)
    : id_(id), name_(std::move(name)), queue_(queue), readingCount_(readingCount) {}

Satellite::~Satellite() {
    join();
}

void Satellite::start() {
    thread_ = std::thread(&Satellite::run, this);
}

void Satellite::join() {
    if (thread_.joinable()) thread_.join();
}

void Satellite::run() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<double> noise(-2.0, 2.0);

    double battery = 100.0;
    for (int i = 0; i < readingCount_; ++i) {
        battery -= 3;
        queue_.push(TelemetryReading{
            id_, name_, std::chrono::system_clock::now(),
            battery,
            25.0 + noise(rng) * 5,
            -75.0 + noise(rng)
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}
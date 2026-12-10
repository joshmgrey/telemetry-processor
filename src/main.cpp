#include <iostream>
#include <thread>

int main() {
    std::cout << "Telemetry processor starting on " 
              << std::thread::hardware_concurrency()
              << " hardware threads \n";
}
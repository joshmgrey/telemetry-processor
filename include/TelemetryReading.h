#pragma once

#include <chrono>
#include <ostream>
#include <string>
#include <iomanip>

struct TelemetryReading {
    int satelliteId;
    std::string satelliteName;
    std::chrono::system_clock::time_point timestamp;
    double batteryPercent;
    double temperatureC;
    double signalStrengthDbm;
};

inline std::ostream& operator<<(std::ostream& os, const TelemetryReading& r) {
    return os << std::fixed << std::setprecision(1) 
              << r.satelliteName
              << " | battery " << r.batteryPercent << "%"
              << " | temp " << r.temperatureC << " C"
              << " | signal " << r.signalStrengthDbm << " dBm";
}
#pragma once

#include <string>
#include <vector>

#include "TelemetryReading.h"

struct Thresholds {
    double minBatteryPercent = 20.0;
    double maxTemperatureC = 33.0;
    double minSignalDbm = -76.0;
};

class AnomalyDetector {
public:
    explicit AnomalyDetector(Thresholds thresholds = {});

    std::vector<std::string> detect(const TelemetryReading& reading) const;

private:
    Thresholds thresholds_;
};
#include "AnomalyDetector.h"

AnomalyDetector::AnomalyDetector(Thresholds thresholds) : thresholds_(thresholds) {}

std::vector<std::string> AnomalyDetector::detect(const TelemetryReading& r) const {
    std::vector<std::string> anomalies;
    if (r.batteryPercent < thresholds_.minBatteryPercent) anomalies.push_back("LOW BATTERY");
    if (r.temperatureC > thresholds_.maxTemperatureC) anomalies.push_back("HIGH TEMP");
    if (r.signalStrengthDbm < thresholds_.minSignalDbm) anomalies.push_back("WEAK SIGNAL");
    return anomalies;
}
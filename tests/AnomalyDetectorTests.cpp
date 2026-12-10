#include <gtest/gtest.h>

#include "AnomalyDetector.h"

namespace {
TelemetryReading makeReading(double battery, double temp, double signal) {
    return {1, "TestSat", std::chrono::system_clock::now(), battery, temp, signal};
}
}  // namespace

TEST(AnomalyDetectorTests, NormalReadingHasNoAnomalies) {
    AnomalyDetector detector;
    EXPECT_TRUE(detector.detect(makeReading(80.0, 25.0, -70.0)).empty());
}

TEST(AnomalyDetectorTests, FlagsLowBattery) {
    AnomalyDetector detector;
    auto result = detector.detect(makeReading(10.0, 25.0, -70.0));
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0], "LOW BATTERY");
}

TEST(AnomalyDetectorTests, FlagsMultipleAnomalies) {
    AnomalyDetector detector;
    auto result = detector.detect(makeReading(10.0, 40.0, -80.0));
    EXPECT_EQ(result.size(), 3u);
}

TEST(AnomalyDetectorTests, ValueExactlyAtThresholdIsNotFlagged) {
    AnomalyDetector detector;
    EXPECT_TRUE(detector.detect(makeReading(20.0, 33.0, -76.0)).empty());
}

TEST(AnomalyDetectorTests, UsesCustomThresholds) {
    AnomalyDetector detector(Thresholds{50.0, 30.0, -60.0});
    EXPECT_EQ(detector.detect(makeReading(40.0, 25.0, -50.0)).size(), 1u);
}
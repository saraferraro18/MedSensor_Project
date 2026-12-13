#include "HeartRateDataPoint.h"

HeartRateDataPoint::HeartRateDataPoint(std::time_t timestamp,unsigned int rate)
    : DataPoint(timestamp),heartRate(rate) {}


unsigned int HeartRateDataPoint::getHeartRate() const {
    return heartRate;
}

void HeartRateDataPoint::setHeartRate(unsigned int rate) {
    heartRate = rate;
}



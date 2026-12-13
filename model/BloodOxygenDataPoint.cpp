#include "BloodOxygenDataPoint.h"

BloodOxygenDataPoint::BloodOxygenDataPoint(std::time_t timestamp,double level)
    : DataPoint(timestamp),oxygenLevel(level) {}



double BloodOxygenDataPoint::getOxygenLevel() const {
    return oxygenLevel;
}

void BloodOxygenDataPoint::setOxygenLevel(double level) {
    oxygenLevel = level;
}






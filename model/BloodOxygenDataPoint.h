#ifndef BLOOD_OXYGEN_DATA_POINT_H
#define BLOOD_OXYGEN_DATA_POINT_H

#include "DataPoint.h"

class BloodOxygenDataPoint : public DataPoint {
private:
    double oxygenLevel;

public:
    BloodOxygenDataPoint(std::time_t timestamp, double level);
    double getOxygenLevel() const;
    void setOxygenLevel(double level);
};

#endif // BLOOD_OXYGEN_DATA_POINT_H


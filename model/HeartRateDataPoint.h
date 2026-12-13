#ifndef HEART_RATE_DATA_POINT_H
#define HEART_RATE_DATA_POINT_H

#include "DataPoint.h"

class HeartRateDataPoint : public DataPoint {
private:
    unsigned int heartRate;

public:
    HeartRateDataPoint(std::time_t timestamp,unsigned int rate);
    unsigned int getHeartRate() const;
    void setHeartRate(unsigned int rate);

};

#endif // HEART_RATE_DATA_POINT_H


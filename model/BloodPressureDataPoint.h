#ifndef BLOOD_PRESSURE_DATA_POINT_H
#define BLOOD_PRESSURE_DATA_POINT_H

#include "DataPoint.h"

class BloodPressureDataPoint : public DataPoint {
private:
    unsigned int systolic;
    unsigned int diastolic;

public:
    BloodPressureDataPoint(std::time_t timestamp,unsigned int sys, unsigned int dia);
    unsigned int getSystolic() const;
    unsigned int getDiastolic() const;
    void setSystolic(unsigned int sys);
    void setDiastolic(unsigned int dia);
};

#endif // BLOOD_PRESSURE_DATA_POINT_H

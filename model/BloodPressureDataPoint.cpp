#include "BloodPressureDataPoint.h"

BloodPressureDataPoint::BloodPressureDataPoint(std::time_t timestamp,unsigned int sys, unsigned int dia)
    : DataPoint(timestamp),systolic(sys), diastolic(dia) {}

unsigned int BloodPressureDataPoint::getSystolic() const {
    return systolic;
}

unsigned int BloodPressureDataPoint::getDiastolic() const {
    return diastolic;
}

void BloodPressureDataPoint::setSystolic(unsigned int sys) {
    systolic = sys;
}

void BloodPressureDataPoint::setDiastolic(unsigned int dia) {
    diastolic = dia;
}



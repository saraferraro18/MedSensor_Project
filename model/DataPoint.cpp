#include "DataPoint.h"
DataPoint::DataPoint() : timestamp(std::time(nullptr)) {}

DataPoint::DataPoint(std::time_t timestamp) : timestamp(timestamp) {}

std::time_t DataPoint:: getTimestamp() const { return timestamp; }
   
void DataPoint::setTimestamp(std::time_t t) { timestamp = t; }


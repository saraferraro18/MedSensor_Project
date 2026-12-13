#include "Sensor.h"

Sensor::Sensor(unsigned int id, const std::string& name)
    : id(id), sensorName(name) {}

Sensor::~Sensor() {
    for (DataPoint* dp : dataPoints) {
        delete dp;
    }
}

void Sensor::addDataPoint(DataPoint* dataPoint) {
    dataPoints.push_back(dataPoint);
}

unsigned int Sensor::getId() const {
    return id;
}

std::string Sensor::getSensorName() const {
    return sensorName;
}

void Sensor::setSensorName(const std::string& name) {
    sensorName = name;
}

const std::vector<DataPoint*>& Sensor::getDataPoints() const {
    return dataPoints;
}




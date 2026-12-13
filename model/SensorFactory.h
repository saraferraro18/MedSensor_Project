#ifndef SENSORFACTORY_H
#define SENSORFACTORY_H

#include "Sensor.h"
#include <string>


class SensorFactory {
public:
    static Sensor* createSensor(const std::string& type, unsigned int id, const std::string& name);
};

#endif // SENSORFACTORY_H

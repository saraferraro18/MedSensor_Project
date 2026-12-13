#include "SensorFactory.h"
#include "BloodOxygenSensor.h"
#include "BloodPressureSensor.h"
#include "HeartRateSensor.h"
#include <stdexcept>
// Implementazione del metodo createSensor
Sensor* SensorFactory::createSensor(const std::string& type, unsigned int id, const std::string& name) {
    if (type == "BloodOxygenSensor") {
        return new BloodOxygenSensor(id, name);
    } else if (type == "BloodPressureSensor") {
        return new BloodPressureSensor(id, name);
    } else if (type == "HeartRateSensor") {
        return new HeartRateSensor(id, name);
    } else {
        // Lancia un'eccezione se il tipo non è riconosciuto
        throw std::invalid_argument("Invalid sensor type: " + type);
    }
}


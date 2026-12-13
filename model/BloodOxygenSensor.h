#ifndef BLOODOXYGENSENSOR_H
#define BLOODOXYGENSENSOR_H

#include "Sensor.h"

class BloodOxygenSensor : public Sensor {
public:
    BloodOxygenSensor(unsigned int id, const std::string& name);
    QJsonObject exportToJson() const override;
    void importFromJson(const QJsonObject& json) override;
    void accept(SensorVisitor& visitor) override;
    void accept(SensorConstVisitor& visitor) const override;

};

#endif // BLOODOXYGENSENSOR_H

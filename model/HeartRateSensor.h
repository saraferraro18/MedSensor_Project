#ifndef HEARTRATESENSOR_H
#define HEARTRATESENSOR_H

#include "Sensor.h"

class HeartRateSensor : public Sensor {
public:
    HeartRateSensor(unsigned int id, const std::string& name);
    QJsonObject exportToJson() const override;
    void importFromJson(const QJsonObject& json) override;
    void accept(SensorVisitor& visitor) override;
    void accept(SensorConstVisitor& visitor) const override;
};

#endif // HEARTRATESENSOR_H


#ifndef BLOODPRESSURESENSOR_H
#define BLOODPRESSURESENSOR_H

#include "Sensor.h"

class BloodPressureSensor : public Sensor {
public:
    BloodPressureSensor(unsigned int id, const std::string& name);
    QJsonObject exportToJson() const override;
    void importFromJson(const QJsonObject& json) override;
    void accept(SensorVisitor& visitor) override;
    void accept(SensorConstVisitor& visitor) const override;

};

#endif // BLOODPRESSURESENSOR_H

#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include <vector>
#include "DataPoint.h"
#include "PersistenceManager.h"
#include "SensorVisitor.h"
#include "SensorConstVisitor.h"
class Sensor : public PersistenceManager  {
private:
    unsigned int id;
    std::string sensorName;
    std::vector<DataPoint*> dataPoints;

public:
    Sensor(unsigned int id, const std::string& name);
    virtual ~Sensor();
    Sensor(const Sensor& other) = delete;
    Sensor& operator=(const Sensor& other) = delete;
    Sensor& operator=(Sensor&&) = delete;
    void addDataPoint(DataPoint* dataPoint);
    void setSensorName(const std::string& name);
    unsigned int getId() const;
    std::string getSensorName() const;
    const std::vector<DataPoint*>& getDataPoints() const;
    virtual QJsonObject exportToJson() const override = 0;
    virtual void importFromJson(const QJsonObject& json) override = 0;
     virtual void accept(SensorVisitor& visitor) = 0;
    virtual void accept(SensorConstVisitor& visitor)const = 0;
};

#endif // SENSOR_H


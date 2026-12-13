#include "BloodOxygenSensor.h"
#include "BloodOxygenDataPoint.h"
#include <QJsonArray>
#include <QJsonObject>
BloodOxygenSensor::BloodOxygenSensor(unsigned int id, const std::string& name)
    : Sensor(id, name) {}

void BloodOxygenSensor::accept(SensorVisitor& visitor){
    visitor.visit(this);
}

void  BloodOxygenSensor::accept(SensorConstVisitor& visitor) const{
    visitor.visit(this);
}

QJsonObject BloodOxygenSensor::exportToJson() const {
    QJsonObject json;
    json["sensorType"] = "BloodOxygenSensor";
    json["sensorId"] = static_cast<int>(getId());
    json["sensorName"] = QString::fromStdString(getSensorName());

    QJsonArray dataPointsArray;
    for (const DataPoint* dp : getDataPoints()) {
        const BloodOxygenDataPoint* bodp = dynamic_cast<const BloodOxygenDataPoint*>(dp);
        if (bodp) {
            QJsonObject dpJson;
            dpJson["timestamp"] = static_cast<qint64>(bodp->getTimestamp());
            dpJson["oxygenLevel"] = bodp->getOxygenLevel();
            dataPointsArray.append(dpJson);
        }
    }
    json["dataPoints"] = dataPointsArray;

    return json;
}

void BloodOxygenSensor::importFromJson(const QJsonObject& json) {
    setSensorName(json["sensorName"].toString().toStdString());

    QJsonArray dataPointsArray = json["dataPoints"].toArray();
    for (const QJsonValue& dpValue : dataPointsArray) {
        QJsonObject dpJson = dpValue.toObject();
        std::time_t timestamp = static_cast<std::time_t>(dpJson["timestamp"].toVariant().toLongLong());
        double oxygenLevel = dpJson["oxygenLevel"].toDouble();
        addDataPoint(new BloodOxygenDataPoint(timestamp, oxygenLevel));
    }
}




#include "BloodPressureSensor.h"
#include "BloodPressureDataPoint.h"
#include <QJsonArray>
#include <QJsonObject>

BloodPressureSensor::BloodPressureSensor(unsigned int id, const std::string& name)
    : Sensor(id, name) {}

void BloodPressureSensor::accept(SensorVisitor& visitor){
    visitor.visit(this);
}
void BloodPressureSensor::accept(SensorConstVisitor& visitor) const{
    visitor.visit(this);
}

QJsonObject BloodPressureSensor::exportToJson() const {
    QJsonObject json;
    json["sensorType"] = "BloodPressureSensor";
    json["sensorId"] = static_cast<int>(getId());
    json["sensorName"] = QString::fromStdString(getSensorName());

    QJsonArray dataPointsArray;
    for (const DataPoint* dp : getDataPoints()) {
        const BloodPressureDataPoint* bpdp = dynamic_cast<const BloodPressureDataPoint*>(dp);
        if (bpdp) {
            QJsonObject dpJson;
            dpJson["timestamp"] = static_cast<qint64>(bpdp->getTimestamp());
            dpJson["systolic"] = static_cast<int>(bpdp->getSystolic());
            dpJson["diastolic"] = static_cast<int>(bpdp->getDiastolic());
            dataPointsArray.append(dpJson);
        }
    }
    json["dataPoints"] = dataPointsArray;

    return json;
}

void BloodPressureSensor::importFromJson(const QJsonObject& json) {
    setSensorName(json["sensorName"].toString().toStdString());

    QJsonArray dataPointsArray = json["dataPoints"].toArray();
    for (const QJsonValue& dpValue : dataPointsArray) {
        QJsonObject dpJson = dpValue.toObject();
        std::time_t timestamp = static_cast<std::time_t>(dpJson["timestamp"].toVariant().toLongLong());
        unsigned int systolic = dpJson["systolic"].toInt();
        unsigned int diastolic = dpJson["diastolic"].toInt();
        addDataPoint(new BloodPressureDataPoint(timestamp, systolic, diastolic));
    }
}






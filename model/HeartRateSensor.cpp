#include "HeartRateSensor.h"
#include "HeartRateDataPoint.h"
#include <QJsonArray>
#include <QJsonObject>

HeartRateSensor::HeartRateSensor(unsigned int id, const std::string& name)
    : Sensor(id, name) {}

void HeartRateSensor::accept(SensorVisitor& visitor){
    visitor.visit(this);
}

void HeartRateSensor::accept(SensorConstVisitor& visitor) const{
    visitor.visit(this);
}




QJsonObject HeartRateSensor::exportToJson() const {
    QJsonObject json;
    json["sensorType"] = "HeartRateSensor";
    json["sensorId"] = static_cast<int>(getId());
    json["sensorName"] = QString::fromStdString(getSensorName());

    QJsonArray dataPointsArray;
    for (const DataPoint* dp : getDataPoints()) {
        const HeartRateDataPoint* hrdp = dynamic_cast<const HeartRateDataPoint*>(dp);
        if (hrdp) {
            QJsonObject dpJson;
            dpJson["timestamp"] = static_cast<qint64>(hrdp->getTimestamp());
            dpJson["heartRate"] = static_cast<int>(hrdp->getHeartRate());
            dataPointsArray.append(dpJson);
        }
    }
    json["dataPoints"] = dataPointsArray;

    return json;
}

void HeartRateSensor::importFromJson(const QJsonObject& json) {
    setSensorName(json["sensorName"].toString().toStdString());

    QJsonArray dataPointsArray = json["dataPoints"].toArray();
    for (const QJsonValue& dpValue : dataPointsArray) {
        QJsonObject dpJson = dpValue.toObject();
        std::time_t timestamp = static_cast<std::time_t>(dpJson["timestamp"].toVariant().toLongLong());
        unsigned int heartRate = dpJson["heartRate"].toInt();
        addDataPoint(new HeartRateDataPoint(timestamp, heartRate));
    }
}

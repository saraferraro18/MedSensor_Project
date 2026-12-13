#include "User.h"
#include <sstream>
#include "BloodOxygenSensor.h"
#include "BloodPressureSensor.h"
#include "HeartRateSensor.h"
#include <QJsonArray>
#include <QJsonObject>
#include "SensorFactory.h"

User::User(const std::string& name, unsigned int age, AppDataManager* manager)
    : name(name), age(age), appDataManager(manager) {
    userId = appDataManager->getNextUserId();
}

User::~User() {
    for (Sensor* s : sensors) {
        delete s;
    }
}



Sensor* User::addSensor(const std::string& type, const std::string& name) {
    unsigned int newSensorId = appDataManager->getNextSensorId();
    Sensor* sensor = SensorFactory::createSensor(type, newSensorId, name);

    if (sensorTypeExists(sensor)) {
        delete sensor;
        throw std::runtime_error("Sensor of the same type already exists.");
    }

    sensors.push_back(sensor);
    return sensor;
}

bool User::sensorTypeExists(Sensor* sensor) const {
    for (const Sensor* existingSensor : sensors) {
        if ((dynamic_cast<const BloodOxygenSensor*>(existingSensor) && dynamic_cast<const BloodOxygenSensor*>(sensor)) ||
            (dynamic_cast<const BloodPressureSensor*>(existingSensor) && dynamic_cast<const BloodPressureSensor*>(sensor)) ||
            (dynamic_cast<const HeartRateSensor*>(existingSensor) && dynamic_cast<const HeartRateSensor*>(sensor))) {
            return true;
        }
    }
    return false;
}


 Sensor* User::getSensor(unsigned int sensorId) const {
    for ( Sensor* s : sensors) {
        if (s->getId() == sensorId) {
            return s;
        }
    }
    return nullptr;
}


void User::updateSensor(unsigned int sensorId, Sensor* newSensor) {
    for (size_t i = 0; i < sensors.size(); ++i) {
        if (sensors[i]->getId() == sensorId) {
            delete sensors[i];
            sensors[i] = newSensor;
            return;
        }
    }
}


// void User::deleteSensor(unsigned int sensorId) {
//     for (auto it = sensors.begin(); it != sensors.end(); ++it) {
//         if ((*it)->getId() == sensorId) {
//             delete *it;
//             sensors.erase(it);
//             return;
//         }
//     }
// }
void User::deleteSensor(unsigned int sensorId) {
    for (auto it = sensors.begin(); it != sensors.end(); ++it) {
        if ((*it)->getId() == sensorId) {
            qDebug() << "Deleting sensor with ID:" << sensorId;
            delete *it;
            sensors.erase(it);
            qDebug() << "Sensor with ID:" << sensorId << "deleted and removed from list.";
            return;
        }
    }
    qDebug() << "Sensor with ID:" << sensorId << "not found!";
}



// std::vector<const Sensor*> User::searchSensorById(const std::string& idSubstring) const {
//     std::vector<const Sensor*> result;

//     for (const Sensor* sensor : sensors) {
//         std::ostringstream oss;
//         oss << sensor->getId();

//         if (oss.str().find(idSubstring) != std::string::npos) {
//             result.push_back(sensor);
//         }
//     }

//     return result;
// }


// std::vector<const Sensor*> User::filterSensorsByType(const std::string& type) const {
//     std::vector<const Sensor*> result;

//     for (const Sensor* sensor : sensors) {
//         if (type == "BloodOxygen" && dynamic_cast<const BloodOxygenSensor*>(sensor)) {
//             result.push_back(sensor);
//         } else if (type == "BloodPressure" && dynamic_cast<const BloodPressureSensor*>(sensor)) {
//             result.push_back(sensor);
//         } else if (type == "HeartRate" && dynamic_cast<const HeartRateSensor*>(sensor)) {
//             result.push_back(sensor);
//         }
//     }

//     return result;
// }


unsigned int User::getUserId() const { return userId; }
std::string User::getName() const { return name; }
unsigned int User::getAge() const { return age; }
const std::vector<Sensor*>& User::getSensors() const { return sensors; }

void User::setUserName(const std::string& name) {
    this->name = name;
}

void User::setUserAge(unsigned int age) {
    this->age = age;
}


QJsonObject User::exportToJson() const {
    QJsonObject json;
    json["userId"] = static_cast<int>(userId);
    json["userName"] = QString::fromStdString(name);
    json["userAge"] = static_cast<int>(age);

    QJsonArray sensorsArray;
    for (const Sensor* sensor : sensors) {
        sensorsArray.append(sensor->exportToJson());
    }
    json["sensors"] = sensorsArray;

    return json;
}

void User::importFromJson(const QJsonObject& json) {
    userId = json["userId"].toInt();
    name = json["userName"].toString().toStdString();
    age = json["userAge"].toInt();

    // Pulisci i sensori esistenti
    for (Sensor* sensor : sensors) {
        delete sensor;
    }
    sensors.clear();

    QJsonArray sensorsArray = json["sensors"].toArray();
    for (const QJsonValue& sensorValue : sensorsArray) {
        QJsonObject sensorJson = sensorValue.toObject();
        std::string sensorType = sensorJson["sensorType"].toString().toStdString();
        unsigned int sensorId = sensorJson["sensorId"].toInt();
        std::string sensorName = sensorJson["sensorName"].toString().toStdString();

        Sensor* sensor = SensorFactory::createSensor(sensorType, sensorId, sensorName);
        if (sensor) {
            sensor->importFromJson(sensorJson);
            sensors.push_back(sensor);  // Aggiungi il sensore direttamente alla lista
        }
    }
}

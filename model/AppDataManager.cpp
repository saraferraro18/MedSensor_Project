#include "AppDataManager.h"
#include "User.h"
#include "model/BloodOxygenSensor.h"
#include "model/BloodPressureSensor.h"
#include "model/HeartRateSensor.h"
#include <QJsonDocument>
#include <QFile>
#include <QJsonObject>
#include <QJsonArray>
#include <stdexcept>
AppDataManager::AppDataManager() : userIdCounter(0), sensorIdCounter(0) {}

AppDataManager::~AppDataManager() {
    for (User* user : users) {
        delete user;
    }
}

User* AppDataManager::createUser(const std::string& name, unsigned int age) {
    User* user = new User(name, age, this);
    users.push_back(user);
    return user;
}

unsigned int AppDataManager::getNextUserId() {
    return ++userIdCounter;
}

unsigned int AppDataManager::getNextSensorId() {
    return ++sensorIdCounter;
}

const User* AppDataManager::readUser(unsigned int userId) const {
    for (const User* user : users) {
        if (user->getUserId() == userId) {
            return user;
        }
    }
    return nullptr;
}

void AppDataManager::updateUser(unsigned int userId, const std::string& newName, unsigned int newAge) {
    for (User* user : users) {
        if (user->getUserId() == userId) {
            user->setUserName(newName);
            user->setUserAge(newAge);
            return;
        }
    }
}

void AppDataManager::deleteUser(unsigned int userId) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getUserId() == userId) {
            delete *it;
            users.erase(it);
            return;
        }
    }
}

std::vector<User*> AppDataManager::searchUsers(const std::string& name) const {
    std::vector<User*> result;
    for (User* user : users) {
        if (user->getName().find(name) != std::string::npos) {
            result.push_back(user);
        }
    }
    return result;
}


std::vector<User*> AppDataManager::searchUsersByIdSubset(unsigned int idSubset) const {
    std::vector<User*> result;
    std::string idSubsetStr = std::to_string(idSubset);
    for (User* user : users) {
        std::string userId = std::to_string(user->getUserId());
        if (userId.find(idSubsetStr) != std::string::npos) {
            result.push_back(user);
        }
    }
    return result;
}

std::vector<User*> AppDataManager::getAllUsers() const {
    return users;
}

 User* AppDataManager::getUserById(unsigned int id) const {
    for (User* user : users) {
        if (user->getUserId() == id) {
            return user;
        }
    }
    return nullptr;
}

void AppDataManager::exportUserToJson(const User* user, const std::string& filename) const {
    if (!user) return;

    QJsonObject jsonUser = user->exportToJson();
    QJsonDocument doc(jsonUser);

    QFile file(QString::fromStdString(filename));
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    }
}



void AppDataManager::exportAllUsersToJson(const std::string& filename) const {
    QJsonArray usersArray;
    for (const User* user : users) {
        usersArray.append(user->exportToJson());
    }

    QJsonObject jsonData;
    jsonData["users"] = usersArray;

    QJsonDocument doc(jsonData);
    QFile file(QString::fromStdString(filename));
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    } else {
        throw std::runtime_error("Unable to open file for writing: " + filename);
    }
}

void AppDataManager::importUsersFromJson(const std::string& filename) {
    QFile file(QString::fromStdString(filename));
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Unable to open file for reading: " + filename);
    }

    QByteArray data = file.readAll();
    QJsonDocument doc(QJsonDocument::fromJson(data));
    QJsonObject jsonData = doc.object();

    if (jsonData.contains("users") && jsonData["users"].isArray()) {
        QJsonArray usersArray = jsonData["users"].toArray();
        for (const QJsonValue& userValue : usersArray) {
            QJsonObject userJson = userValue.toObject();
            User* user = new User("", 0, this);
            user->importFromJson(userJson);
            users.push_back(user);
        }
    } else {
        throw std::runtime_error("Invalid JSON format: 'users' array not found");
    }

    // Aggiorna i contatori dopo l'importazione
    updateCounters();
}

void AppDataManager::updateCounters() {
    for (const User* user : users) {
        if (user->getUserId() >= userIdCounter) {
            userIdCounter = user->getUserId();
        }
        for (const Sensor* sensor : user->getSensors()) {
            if (sensor->getId() >= sensorIdCounter) {
                sensorIdCounter = sensor->getId();
            }
        }
    }
}

std::vector<const Sensor*> AppDataManager::searchSensors(const std::string& nameSubstring) const {
    std::vector<const Sensor*> results;
    for (const User* user : users) {
        const auto& userSensors = user->getSensors();
        for (const Sensor* sensor : userSensors) {
            if (sensor->getSensorName().find(nameSubstring) != std::string::npos) {
                results.push_back(sensor);
            }
        }
    }
    return results;
}

std::vector<const Sensor*> AppDataManager::searchSensorByIdSubset(unsigned int idSubset) const {
    std::string idSubstring = std::to_string(idSubset);

    std::vector<const Sensor*> results;
    for (const User* user : users) {
        const auto& userSensors = user->getSensors();
    for (const Sensor* sensor : userSensors) {
            std::string SensorId = std::to_string(sensor->getId());
            if (SensorId.find(idSubstring) != std::string::npos) {
                results.push_back(sensor);
            }
        }
    }
    return results;
}


std::vector<const Sensor*> AppDataManager::filterSensorsByType(const std::string& type) const {

    std::vector<const Sensor*> results;
    for (const User* user : users) {
        const auto& userSensors = user->getSensors();
        for (const Sensor* sensor : userSensors) {
            if (type == "BloodOxygen" && dynamic_cast<const BloodOxygenSensor*>(sensor))
                results.push_back(sensor);
            else if (type == "BloodPressure" && dynamic_cast<const BloodPressureSensor*>(sensor))
                    results.push_back(sensor);
                 else if (type == "HeartRate" && dynamic_cast<const HeartRateSensor*>(sensor))
                         results.push_back(sensor);
        }
    }
    return results;

}

std::vector<const Sensor*> AppDataManager::getAllSensors() const {
    std::vector<const Sensor*> allSensors;
    for (User* user : users) {
        for (Sensor* sensor : user->getSensors()) {
            allSensors.push_back(sensor);
        }
    }
    return allSensors;
}

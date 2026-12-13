#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include "AppDataManager.h"
#include "Sensor.h"

class User:public PersistenceManager {
private:
    unsigned int userId;
    std::string name;
    unsigned int age;
    std::vector<Sensor*> sensors;
    bool sensorTypeExists(Sensor* sensor) const;
    AppDataManager* appDataManager;

public:
    User(const std::string& name, unsigned int age, AppDataManager* manager);
    ~User();
    Sensor* addSensor(const std::string& type, const std::string& name);
     Sensor* getSensor(unsigned int sensorId) const;
    void updateSensor(unsigned int sensorId, Sensor* newSensor);
    void deleteSensor(unsigned int sensorId);

    // std::vector<const Sensor*> searchSensorById(const std::string& idSubstring) const;
    // std::vector<const Sensor*> filterSensorsByType(const std::string& type) const;

    unsigned int getUserId() const;
    std::string getName() const;
    unsigned int getAge() const;
    const std::vector<Sensor*>& getSensors() const;
    void setUserName(const std::string& name);
    void setUserAge(unsigned int age);
    QJsonObject exportToJson() const override;
    void importFromJson(const QJsonObject& json) override;

};

#endif // USER_H


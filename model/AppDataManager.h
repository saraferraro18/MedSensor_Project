#ifndef APPDATAMANAGER_H
#define APPDATAMANAGER_H

#include "model/Sensor.h"
#include <vector>
#include <string>

class User;

class AppDataManager {
public:
    ~AppDataManager();
    AppDataManager();
    User* createUser(const std::string& name, unsigned int age);
    const User* readUser(unsigned int userId) const;
    void updateUser(unsigned int userId, const std::string& newName, unsigned int newAge);
    void deleteUser(unsigned int userId);
    std::vector<User*> searchUsers(const std::string& name) const;
    void exportUserToJson(const User* user, const std::string& filename) const;
    void exportAllUsersToJson(const std::string& filename) const;
    void importUsersFromJson(const std::string& filename);
    unsigned int getNextUserId();
    unsigned int getNextSensorId();
    std::vector<User*> searchUsersByIdSubset(unsigned int idSubset) const;
    std::vector<User*> getAllUsers() const;
    User* getUserById(unsigned int id) const;
    std::vector<const Sensor*> searchSensorByIdSubset(unsigned int idSubset) const;
    std::vector<const Sensor*> searchSensors(const std::string& nameSubstring) const;
    std::vector<const Sensor*> filterSensorsByType(const std::string& type) const;
    std::vector<const Sensor*> getAllSensors() const;
private:
    std::vector<User*> users;
    unsigned int userIdCounter;
    unsigned int sensorIdCounter;
    void updateCounters();
};

#endif // APPDATAMANAGER_H

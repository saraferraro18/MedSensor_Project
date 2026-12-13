#ifndef PERSISTENCEMANAGER_H
#define PERSISTENCEMANAGER_H
#include <QJsonObject>

class PersistenceManager {
public:
    virtual ~PersistenceManager() = default;
    virtual QJsonObject exportToJson() const = 0;
    virtual void importFromJson(const QJsonObject& json) = 0;
};

#endif // PERSISTENCEMANAGER_H

#ifndef SENSORSEARCHPANEL_H
#define SENSORSEARCHPANEL_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QVBoxLayout>
#include <QListWidget>
#include "model/AppDataManager.h"
#include "SensorListItemWidget.h"

class SensorSearchPanel : public QWidget
{
    Q_OBJECT

public:
    explicit SensorSearchPanel(AppDataManager* dataManager, QWidget *parent = nullptr);
    void clearSensorList();

public slots:
    void addSensorToList(const Sensor* sensor);
    void removeUserSensors(unsigned int userId);
    void updateSensorName(unsigned int sensorId, const QString& newName);
    void removeSensor(unsigned int sensorId);

private slots:
    void onSearch();
    void onFilter();
    void onShowAllSensors();

private:
    void performSearch(const QString &searchTerm);
    void performFilter(const QString &sensorType);
    void addSensorWidget(const Sensor* sensor);
    QListWidgetItem* findSensorItem(unsigned int sensorId);

    QLineEdit *searchLineEdit;
    QPushButton *searchButton;
    QPushButton *filterButton;
    QComboBox *sensorTypeComboBox;
    QPushButton *showAllSensorsButton;
    QListWidget *sensorListWidget;
    AppDataManager *appDataManager;
};

#endif // SENSORSEARCHPANEL_H

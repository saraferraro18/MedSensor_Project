// #ifndef GRAPHPANEL_H
// #define GRAPHPANEL_H

// #include <QWidget>
// #include <QComboBox>
// #include <QPushButton>
// #include <QLabel>
// #include "model/User.h"
// #include "model/AppDataManager.h"

// class GraphPanel : public QWidget {
//     Q_OBJECT

// public:
//     explicit GraphPanel(AppDataManager* dataManager, QWidget *parent = nullptr);
//     void setUser(User* user);

// signals:
//     void sensorNameChanged(unsigned int sensorId, const QString& newName);
//     void sensorDeleted(unsigned int sensorId);
//     void sensorAdded(Sensor* newSensor);

// private slots:
//     void onModifySensorName();
//     void onDeleteSensor();
//     void onAddSensor();
//     void updateSensorComboBox();

// private:
//     User* currentUser;
//     AppDataManager* appDataManager;

//     QLabel* userInfoLabel;
//     QComboBox* sensorComboBox;
//     QPushButton* modifyButton;
//     QPushButton* deleteButton;
//     QPushButton* addButton;

//     void setupUI();
//     void updateUserInfo();
// };

// #endif // GRAPHPANEL_H


#ifndef GRAPHPANEL_H
#define GRAPHPANEL_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QChartView>
#include <QTimer>
#include "model/User.h"
#include "model/AppDataManager.h"
#include "model/DemoSimulation.h"


    class GraphPanel : public QWidget {
    Q_OBJECT
public:
    explicit GraphPanel(AppDataManager* dataManager, QWidget *parent = nullptr);
    void setUser(User* user);
    void updateUserInfo(unsigned int userId, const QString& newName, unsigned int newAge);
    User* getCurrentUser() const;
    void clearCurrentUser();

signals:
    void sensorNameChanged(unsigned int sensorId, const QString& newName);
    void sensorDeleted(unsigned int sensorId);
    void sensorAdded(Sensor* newSensor);

private slots:
    void onModifySensorName();
    void onDeleteSensor();
    void onAddSensor();
    void onStartSimulation();
    void onStopSimulation();
    void updateChart();
    void onSensorSelected(int index);

private:
    void setupUI();
    void connectSignals();
    void displaySensor(Sensor* sensor);
    void clearGraph();
    void updateSensorComboBox();  // Aggiunta questa dichiarazione
    void updateButtonStates();


    User* currentUser;
    AppDataManager* appDataManager;
    DemoSimulation simulation;
    Sensor* currentSensor;
    bool isSimulationRunning;

    QLabel* userInfoLabel;
    QLabel* sensorInfoLabel;
    QComboBox* sensorComboBox;
    QPushButton* modifyButton;
    QPushButton* deleteButton;
    QPushButton* addButton;
    QPushButton* startButton;
    QPushButton* stopButton;
    QChartView* chartView;
    QTimer* updateTimer;
};

#endif // GRAPHPANEL_H

// #include "GraphPanel.h"
// #include <QVBoxLayout>
// #include <QHBoxLayout>
// #include <QInputDialog>
// #include <QMessageBox>
// #include "model/BloodOxygenSensor.h"
// #include "model/BloodPressureSensor.h"
// #include "model/HeartRateSensor.h"
// #include "model/SensorFactory.h"
// #include "model/HeartRateDataPoint.h"
// #include "model/BloodOxygenDataPoint.h"
// #include "model/BloodPressureDataPoint.h"

// // GraphPanel::GraphPanel(AppDataManager* dataManager, QWidget *parent)
// //     : QWidget(parent), currentUser(nullptr), appDataManager(dataManager)
// // {
// //     setupUI();
// // }

// // void GraphPanel::setupUI()
// // {
// //     QVBoxLayout* mainLayout = new QVBoxLayout(this);

// //     userInfoLabel = new QLabel(this);
// //     mainLayout->addWidget(userInfoLabel);

// //     sensorComboBox = new QComboBox(this);
// //     mainLayout->addWidget(sensorComboBox);

// //     QHBoxLayout* buttonLayout = new QHBoxLayout();
// //     modifyButton = new QPushButton("Modify Sensor Name", this);
// //     deleteButton = new QPushButton("Delete Sensor", this);
// //     addButton = new QPushButton("Add Sensor", this);

// //     buttonLayout->addWidget(modifyButton);
// //     buttonLayout->addWidget(deleteButton);
// //     buttonLayout->addWidget(addButton);

// //     mainLayout->addLayout(buttonLayout);

// //     connect(modifyButton, &QPushButton::clicked, this, &GraphPanel::onModifySensorName);
// //     connect(deleteButton, &QPushButton::clicked, this, &GraphPanel::onDeleteSensor);
// //     connect(addButton, &QPushButton::clicked, this, &GraphPanel::onAddSensor);
// // }

// void GraphPanel::setUser(User* user)
// {
//     currentUser = user;
//     updateUserInfo();
//     updateSensorComboBox();
// }

// void GraphPanel::updateUserInfo()
// {
//     if (currentUser) {
//         userInfoLabel->setText(QString("User ID: %1\nName: %2\nAge: %3")
//                                    .arg(currentUser->getUserId())
//                                    .arg(QString::fromStdString(currentUser->getName()))
//                                    .arg(currentUser->getAge()));
//     } else {
//         userInfoLabel->setText("No user selected");
//     }
// }

// void GraphPanel::updateSensorComboBox()
// {
//     sensorComboBox->clear();
//     if (currentUser) {
//         for (const Sensor* sensor : currentUser->getSensors()) {
//             sensorComboBox->addItem(QString::fromStdString(sensor->getSensorName()), QVariant(sensor->getId()));
//         }
//     }
// }

// void GraphPanel::onModifySensorName()
// {
//     if (!currentUser || sensorComboBox->count() == 0) return;

//     unsigned int sensorId = sensorComboBox->currentData().toUInt();
//     Sensor* sensor = currentUser->getSensor(sensorId);
//     if (!sensor) return;

//     bool ok;
//     QString newName = QInputDialog::getText(this, "Modify Sensor Name",
//                                             "Enter new name for the sensor:",
//                                             QLineEdit::Normal,
//                                             QString::fromStdString(sensor->getSensorName()), &ok);
//     if (ok && !newName.isEmpty()) {
//         sensor->setSensorName(newName.toStdString());
//         updateSensorComboBox();
//         emit sensorNameChanged(sensorId, newName);
//     }
// }

// void GraphPanel::onDeleteSensor()
// {
//     if (!currentUser || sensorComboBox->count() == 0) return;

//     unsigned int sensorId = sensorComboBox->currentData().toUInt();

//     QMessageBox::StandardButton reply;
//     reply = QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to delete this sensor?",
//                                   QMessageBox::Yes|QMessageBox::No);
//     if (reply == QMessageBox::Yes) {
//         currentUser->deleteSensor(sensorId);
//         updateSensorComboBox();
//         emit sensorDeleted(sensorId);
//     }
// }

// void GraphPanel::onAddSensor()
// {
//     if (!currentUser) return;

//     QStringList sensorTypes = {"BloodOxygenSensor", "BloodPressureSensor", "HeartRateSensor"};
//     QStringList availableTypes;

//     for (const QString& type : sensorTypes) {
//         bool exists = false;
//         for (const Sensor* sensor : currentUser->getSensors()) {
//             if (QString::fromStdString(typeid(*sensor).name()).contains(type)) {
//                 exists = true;
//                 break;
//             }
//         }
//         if (!exists) {
//             availableTypes << type;
//         }
//     }

//     if (availableTypes.isEmpty()) {
//         QMessageBox::information(this, "Add Sensor", "All sensor types are already present for this user.");
//         return;
//     }

//     QString type = QInputDialog::getItem(this, "Add Sensor", "Select sensor type:", availableTypes, 0, false);
//     if (type.isEmpty()) return;

//     QString name = QInputDialog::getText(this, "Add Sensor", "Enter sensor name:");
//     if (name.isEmpty()) return;

//     try {
//         Sensor* newSensor = currentUser->addSensor(type.toStdString(), name.toStdString());
//         updateSensorComboBox();
//         emit sensorAdded(newSensor);
//     } catch (const std::exception& e) {
//         QMessageBox::warning(this, "Error", QString("Failed to add sensor: %1").arg(e.what()));
//     }
// }

// // #include "GraphPanel.h"
// // #include <QVBoxLayout>
// // #include <QHBoxLayout>
// // #include <QInputDialog>
// // #include <QMessageBox>
// // #include "model/SensorFactory.h"


// GraphPanel::GraphPanel(AppDataManager* dataManager, QWidget *parent)
//     : QWidget(parent), currentUser(nullptr), appDataManager(dataManager)
// {
//     setupUI();
//     setupChart();
// }

// void GraphPanel::setupUI()
// {
//     QVBoxLayout* mainLayout = new QVBoxLayout(this);

//     userInfoLabel = new QLabel(this);
//     mainLayout->addWidget(userInfoLabel);

//     sensorComboBox = new QComboBox(this);
//     mainLayout->addWidget(sensorComboBox);

//     QHBoxLayout* buttonLayout = new QHBoxLayout();
//     modifyButton = new QPushButton("Modify Sensor Name", this);
//     deleteButton = new QPushButton("Delete Sensor", this);
//     addButton = new QPushButton("Add Sensor", this);
//     startButton = new QPushButton("Start Simulation", this);
//     stopButton = new QPushButton("Stop Simulation", this);

//     buttonLayout->addWidget(modifyButton);
//     buttonLayout->addWidget(deleteButton);
//     buttonLayout->addWidget(addButton);
//     buttonLayout->addWidget(startButton);
//     buttonLayout->addWidget(stopButton);

//     mainLayout->addLayout(buttonLayout);

//     chartView = new QChartView(this);
//     chartView->setRenderHint(QPainter::Antialiasing);
//     mainLayout->addWidget(chartView);

//     connect(modifyButton, &QPushButton::clicked, this, &GraphPanel::onModifySensorName);
//     connect(deleteButton, &QPushButton::clicked, this, &GraphPanel::onDeleteSensor);
//     connect(addButton, &QPushButton::clicked, this, &GraphPanel::onAddSensor);
//     connect(startButton, &QPushButton::clicked, this, &GraphPanel::onStartSimulation);
//     connect(stopButton, &QPushButton::clicked, this, &GraphPanel::onStopSimulation);
//     connect(sensorComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
//             [this](int index) { this->updateChart(index); });

//     updateTimer = new QTimer(this);
//     connect(updateTimer, &QTimer::timeout, this, &GraphPanel::onUpdateGraph);
// }


// void GraphPanel::setupChart()
// {
//     chart = new QChart();
//     chart->setAnimationOptions(QChart::AllAnimations);

//     heartRateSeries = new QLineSeries();
//     bloodOxygenSeries = new QLineSeries();
//     bloodPressureSeries = new QBarSeries();

//     chart->addSeries(heartRateSeries);
//     chart->addSeries(bloodOxygenSeries);
//     chart->addSeries(bloodPressureSeries);

//     chart->createDefaultAxes();
//     chart->axes(Qt::Horizontal).first()->setTitleText("Time");
//     chart->axes(Qt::Vertical).first()->setTitleText("Value");

//     chartView->setChart(chart);
// }

// void GraphPanel::clearChart()
// {
//     heartRateSeries->clear();
//     bloodOxygenSeries->clear();
//     bloodPressureSeries->clear();
//     chart->removeAllSeries();
// }

// void GraphPanel::updateChart(const Sensor* sensor)
// {
//     if (!sensor) return;

//     clearChart();
//     sensor->accept(*this);
//     chart->createDefaultAxes();
// }

// void GraphPanel::visit(const HeartRateSensor* sensor)
// {
//     chart->setTitle("Heart Rate");
//     chart->addSeries(heartRateSeries);
//     for (const DataPoint* dp : sensor->getDataPoints()) {
//         const HeartRateDataPoint* hrdp = dynamic_cast<const HeartRateDataPoint*>(dp);
//         if (hrdp) {
//             heartRateSeries->append(hrdp->getTimestamp(), hrdp->getHeartRate());
//         }
//     }
// }

// void GraphPanel::visit(const BloodOxygenSensor* sensor)
// {
//     chart->setTitle("Blood Oxygen");
//     chart->addSeries(bloodOxygenSeries);
//     for (const DataPoint* dp : sensor->getDataPoints()) {
//         const BloodOxygenDataPoint* bodp = dynamic_cast<const BloodOxygenDataPoint*>(dp);
//         if (bodp) {
//             bloodOxygenSeries->append(bodp->getTimestamp(), bodp->getOxygenLevel());
//         }
//     }
// }

// void GraphPanel::visit(const BloodPressureSensor* sensor)
// {
//     chart->setTitle("Blood Pressure");
//     chart->addSeries(bloodPressureSeries);

//     QBarSet* systolicSet = new QBarSet("Systolic");
//     QBarSet* diastolicSet = new QBarSet("Diastolic");

//     for (const DataPoint* dp : sensor->getDataPoints()) {
//         const BloodPressureDataPoint* bpdp = dynamic_cast<const BloodPressureDataPoint*>(dp);
//         if (bpdp) {
//             *systolicSet << bpdp->getSystolic();
//             *diastolicSet << bpdp->getDiastolic();
//         }
//     }

//     bloodPressureSeries->append(systolicSet);
//     bloodPressureSeries->append(diastolicSet);
// }

// void GraphPanel::onStartSimulation()
// {
//     if (!currentUser || sensorComboBox->count() == 0) return;

//     unsigned int sensorId = sensorComboBox->currentData().toUInt();
//     Sensor* sensor = currentUser->getSensor(sensorId);
//     if (!sensor) return;

//     simulation.startSimulation(sensor);
//     updateTimer->start(1000); // Update every second
// }

// void GraphPanel::onStopSimulation()
// {
//     simulation.stopSimulation();
//     updateTimer->stop();
// }

// void GraphPanel::onUpdateGraph()
// {
//     if (!currentUser || sensorComboBox->count() == 0) return;

//     unsigned int sensorId = sensorComboBox->currentData().toUInt();
//     const Sensor* sensor = currentUser->getSensor(sensorId);
//     if (!sensor) return;

//     updateChart(sensor);
// }

// void GraphPanel::updateChart(int index)
// {
//     if (!currentUser || index < 0) return;

//     unsigned int sensorId = sensorComboBox->itemData(index).toUInt();
//     const Sensor* sensor = currentUser->getSensor(sensorId);
//     if (!sensor) return;

//     clearChart();
//     sensor->accept(*this);
//     chart->createDefaultAxes();
// }


#include "GraphPanel.h"
#include "GraphGeneratorVisitor.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QDebug>

GraphPanel::GraphPanel(AppDataManager* dataManager, QWidget *parent)
    : QWidget(parent), currentUser(nullptr), appDataManager(dataManager),
    currentSensor(nullptr), isSimulationRunning(false), updateTimer(nullptr)
{
    setupUI();
    connectSignals();
}

void GraphPanel::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    userInfoLabel = new QLabel(this);
    mainLayout->addWidget(userInfoLabel);

    QHBoxLayout* sensorLayout = new QHBoxLayout();
    sensorComboBox = new QComboBox(this);
    sensorLayout->addWidget(sensorComboBox);
    addButton = new QPushButton("Add Sensor", this);
    sensorLayout->addWidget(addButton);
    mainLayout->addLayout(sensorLayout);

    QHBoxLayout* topLayout = new QHBoxLayout();
    sensorInfoLabel = new QLabel(this);
    modifyButton = new QPushButton("Modify", this);
    deleteButton = new QPushButton("Delete", this);
    topLayout->addWidget(sensorInfoLabel);
    topLayout->addWidget(modifyButton);
    topLayout->addWidget(deleteButton);
    mainLayout->addLayout(topLayout);

    chartView = new QChartView(new QChart(), this);
    chartView->setRenderHint(QPainter::Antialiasing);
    mainLayout->addWidget(chartView);

    QHBoxLayout* bottomLayout = new QHBoxLayout();
    startButton = new QPushButton("Start", this);
    stopButton = new QPushButton("Stop", this);
    bottomLayout->addWidget(startButton);
    bottomLayout->addWidget(stopButton);
    mainLayout->addLayout(bottomLayout);

    setLayout(mainLayout);
}

void GraphPanel::connectSignals()
{
    connect(sensorComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &GraphPanel::onSensorSelected);
    connect(addButton, &QPushButton::clicked, this, &GraphPanel::onAddSensor);
    connect(modifyButton, &QPushButton::clicked, this, &GraphPanel::onModifySensorName);
    connect(deleteButton, &QPushButton::clicked, this, &GraphPanel::onDeleteSensor);
    connect(startButton, &QPushButton::clicked, this, &GraphPanel::onStartSimulation);
    connect(stopButton, &QPushButton::clicked, this, &GraphPanel::onStopSimulation);
}

// void GraphPanel::setUser(User* user)
// {
//     qDebug() << "Setting user in GraphPanel";
//     currentUser = user;
//     if (user) {
//         userInfoLabel->setText(QString("User: %1 (ID: %2, Age: %3)")
//                                    .arg(QString::fromStdString(user->getName()))
//                                    .arg(user->getUserId())
//                                    .arg(user->getAge()));

//         updateSensorComboBox();
//     } else {
//         userInfoLabel->clear();
//         sensorComboBox->clear();
//         clearGraph();
//     }
//     qDebug() << "User set in GraphPanel";
// }
void GraphPanel::setUser(User* user)
{
    qDebug() << "Setting user in GraphPanel";
    currentUser = user;
    if (user) {
        userInfoLabel->setText(QString("User: %1 (ID: %2, Age: %3)")
                                   .arg(QString::fromStdString(user->getName()))
                                   .arg(user->getUserId())
                                   .arg(user->getAge()));

        updateSensorComboBox();
    } else {
        userInfoLabel->clear();
        sensorComboBox->clear();
        clearGraph();
    }
    updateButtonStates();
    qDebug() << "User set in GraphPanel";
}

void GraphPanel::updateSensorComboBox()
{
    qDebug() << "Updating sensor combo box";
    sensorComboBox->clear();
    if (currentUser) {
        for (const Sensor* sensor : currentUser->getSensors()) {
            sensorComboBox->addItem(QString::fromStdString(sensor->getSensorName()),
                                    QVariant::fromValue(sensor->getId()));
        }
    }
    updateButtonStates();
    qDebug() << "Sensor combo box updated";
}

void GraphPanel::onSensorSelected(int index)
{
    qDebug() << "Sensor selected at index:" << index;
    if (index >= 0 && currentUser) {
        unsigned int sensorId = sensorComboBox->itemData(index).toUInt();
        currentSensor = currentUser->getSensor(sensorId);
        displaySensor(currentSensor);
    } else {
        clearGraph();
    }
}

void GraphPanel::displaySensor(Sensor* sensor)
{
    qDebug() << "Displaying sensor";
    if (isSimulationRunning) {
        onStopSimulation();
    }

    if (sensor) {
        sensorInfoLabel->setText(QString("Sensor: %1 (ID: %2)")
                                     .arg(QString::fromStdString(sensor->getSensorName()))
                                     .arg(sensor->getId()));
        updateChart();
        startButton->setEnabled(true);
        stopButton->setEnabled(false);
    } else {
        clearGraph();
    }
    qDebug() << "Sensor displayed";
}

void GraphPanel::clearGraph()
{
    qDebug() << "Clearing graph";
    if (isSimulationRunning) {
        onStopSimulation();
    }

    sensorInfoLabel->clear();
    if (chartView->chart()) {
        chartView->chart()->removeAllSeries();
    }
    startButton->setEnabled(false);
    stopButton->setEnabled(false);
    qDebug() << "Graph cleared";
}

void GraphPanel::updateChart()
{
    qDebug() << "Updating chart";
    if (currentSensor) {
        GraphGeneratorVisitor visitor;
        currentSensor->accept(visitor);
        QChart* newChart = visitor.getChart();
        if (newChart) {
            if (chartView->chart()) {
                delete chartView->chart();
            }
            chartView->setChart(newChart);
            qDebug() << "Chart updated successfully";
        } else {
            qDebug() << "Failed to generate new chart";
        }
    } else {
        qDebug() << "No current sensor, chart not updated";
    }
}

void GraphPanel::onStartSimulation()
{
    qDebug() << "Starting simulation";
    if (!currentSensor) {
        QMessageBox::warning(this, "Error", "No sensor selected");
        return;
    }

    if (!isSimulationRunning) {
        simulation.startSimulation(currentSensor);
        isSimulationRunning = true;
        startButton->setEnabled(false);
        stopButton->setEnabled(true);

        if (!updateTimer) {
            updateTimer = new QTimer(this);
            connect(updateTimer, &QTimer::timeout, this, &GraphPanel::updateChart);
        }
        updateTimer->start(1000);
        qDebug() << "Simulation started";
    } else {
        simulation.restart();
        qDebug() << "Simulation restarted";
    }
}

void GraphPanel::onStopSimulation()
{
    qDebug() << "Stopping simulation";
    if (isSimulationRunning) {
        simulation.stopSimulation();
        isSimulationRunning = false;
        startButton->setEnabled(true);
        stopButton->setEnabled(false);

        if (updateTimer) {
            updateTimer->stop();
        }
        qDebug() << "Simulation stopped";
    }
}

void GraphPanel::onModifySensorName()
{
    qDebug() << "Modifying sensor name";
    if (!currentSensor) {
        QMessageBox::warning(this, "Error", "No sensor selected");
        return;
    }

    bool ok;
    QString newName = QInputDialog::getText(this, "Modify Sensor Name",
                                            "Enter new name for the sensor:",
                                            QLineEdit::Normal,
                                            QString::fromStdString(currentSensor->getSensorName()), &ok);
    if (ok && !newName.isEmpty()) {
        currentSensor->setSensorName(newName.toStdString());
        sensorInfoLabel->setText(QString("Sensor: %1 (ID: %2)")
                                     .arg(newName)
                                     .arg(currentSensor->getId()));
        sensorComboBox->setItemText(sensorComboBox->currentIndex(), newName);
        emit sensorNameChanged(currentSensor->getId(), newName);
        qDebug() << "Sensor name modified to:" << newName;
    }
}

void GraphPanel::onDeleteSensor()
{
    qDebug() << "Deleting sensor";
    if (!currentSensor) {
        QMessageBox::warning(this, "Error", "No sensor selected");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Delete Sensor",
                                                              "Are you sure you want to delete this sensor?",
                                                              QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        unsigned int sensorId = currentSensor->getId();
        currentUser->deleteSensor(sensorId);
        emit sensorDeleted(sensorId);

        int index = sensorComboBox->currentIndex();
        sensorComboBox->removeItem(index);

        if (sensorComboBox->count() > 0) {
            sensorComboBox->setCurrentIndex(0);
        } else {
            clearGraph();
        }
        updateButtonStates();
        qDebug() << "Sensor deleted, ID:" << sensorId;
    }
}

void GraphPanel::onAddSensor()
{
    qDebug() << "Adding new sensor";
    if (!currentUser) {
        QMessageBox::warning(this, "Error", "No user selected");
        return;
    }

    QStringList sensorTypes = {"BloodOxygenSensor", "BloodPressureSensor", "HeartRateSensor"};
    QString type = QInputDialog::getItem(this, "Add Sensor", "Select sensor type:", sensorTypes, 0, false);

    if (!type.isEmpty()) {
        QString name = QInputDialog::getText(this, "Add Sensor", "Enter sensor name:");
        if (!name.isEmpty()) {
            try {
                Sensor* newSensor = currentUser->addSensor(type.toStdString(), name.toStdString());
                sensorComboBox->addItem(name, QVariant::fromValue(newSensor->getId()));
                sensorComboBox->setCurrentIndex(sensorComboBox->count() - 1);
                emit sensorAdded(newSensor);
                updateButtonStates(); //---------------------------------------
                qDebug() << "New sensor added, Type:" << type << "Name:" << name;
            } catch (const std::exception& e) {
                QMessageBox::warning(this, "Error", QString("Failed to add sensor: %1").arg(e.what()));
                qDebug() << "Failed to add sensor:" << e.what();
            }
        }
    }
}

void GraphPanel::updateButtonStates()
{
    bool hasSensors = sensorComboBox->count() > 0;
    modifyButton->setEnabled(hasSensors);
    deleteButton->setEnabled(hasSensors);
    startButton->setEnabled(hasSensors);
}


void GraphPanel::updateUserInfo(unsigned int userId, const QString& newName, unsigned int newAge)
{
    if (currentUser && currentUser->getUserId() == userId) {
        currentUser->setUserName(newName.toStdString());
        currentUser->setUserAge(newAge);
        userInfoLabel->setText(QString("User: %1 (ID: %2, Age: %3)")
                                   .arg(newName)
                                   .arg(userId)
                                   .arg(newAge));
    }
}

User* GraphPanel::getCurrentUser() const { return currentUser; }
void GraphPanel::clearCurrentUser()
{
    currentUser = nullptr;
    userInfoLabel->clear();
    sensorComboBox->clear();
    clearGraph();
    updateButtonStates();
}

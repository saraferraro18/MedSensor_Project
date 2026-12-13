// // // DemoSimulation.cpp
// // #include "DemoSimulation.h"
// // #include "BloodOxygenDataPoint.h"
// // #include "BloodPressureDataPoint.h"
// // #include "HeartRateDataPoint.h"

// // DemoSimulation::DemoSimulation()
// //     : rng(std::random_device{}()),
// //     bloodOxygenDist(95.0, 100.0),
// //     systolicDist(90, 140),
// //     diastolicDist(60, 90),
// //     heartRateDist(60, 100) {}

// // void DemoSimulation::generateDataPoints(Sensor* sensor, int count) {
// //     if (BloodOxygenSensor* s = dynamic_cast<BloodOxygenSensor*>(sensor)) {
// //         generateBloodOxygenData(s, count);
// //     } else if (BloodPressureSensor* s = dynamic_cast<BloodPressureSensor*>(sensor)) {
// //         generateBloodPressureData(s, count);
// //     } else if (HeartRateSensor* s = dynamic_cast<HeartRateSensor*>(sensor)) {
// //         generateHeartRateData(s, count);
// //     }
// // }

// // void DemoSimulation::generateBloodOxygenData(BloodOxygenSensor* sensor, int count) {
// //     std::time_t timestamp = std::time(nullptr);
// //     for (int i = 0; i < count; ++i) {
// //         double oxygenLevel = bloodOxygenDist(rng);
// //         sensor->addDataPoint(new BloodOxygenDataPoint(timestamp + i * 60, oxygenLevel));
// //     }
// // }

// // void DemoSimulation::generateBloodPressureData(BloodPressureSensor* sensor, int count) {
// //     std::time_t timestamp = std::time(nullptr);
// //     for (int i = 0; i < count; ++i) {
// //         unsigned int systolic = systolicDist(rng);
// //         unsigned int diastolic = diastolicDist(rng);
// //         sensor->addDataPoint(new BloodPressureDataPoint(timestamp + i * 60, systolic, diastolic));
// //     }
// // }

// // void DemoSimulation::generateHeartRateData(HeartRateSensor* sensor, int count) {
// //     std::time_t timestamp = std::time(nullptr);
// //     for (int i = 0; i < count; ++i) {
// //         unsigned int heartRate = heartRateDist(rng);
// //         sensor->addDataPoint(new HeartRateDataPoint(timestamp + i * 60, heartRate));
// //     }
// // }

// #include "DemoSimulation.h"
// #include "BloodOxygenDataPoint.h"
// #include "BloodPressureDataPoint.h"
// #include "HeartRateDataPoint.h"
// #include "BloodOxygenSensor.h"
// #include "BloodPressureSensor.h"
// #include "HeartRateSensor.h"
// #include <chrono>
// #include <thread>

// DemoSimulation::DemoSimulation()
//     : rng(std::random_device{}()),
//     bloodOxygenDist(95.0, 100.0),
//     systolicDist(90, 140),
//     diastolicDist(60, 90),
//     heartRateDist(60, 100),
//     simulationRunning(false) {}

// void DemoSimulation::startSimulation(Sensor* sensor) {
//     simulationRunning = true;
//     simulationThread = std::thread(&DemoSimulation::generateDataPoints, this, sensor);
// }

// void DemoSimulation::stopSimulation() {
//     simulationRunning = false;
//     if (simulationThread.joinable()) {
//         simulationThread.join();
//     }
// }

// void DemoSimulation::generateDataPoints(Sensor* sensor) {
//     std::time_t timestamp = std::time(nullptr);

//     while (simulationRunning) {
//         if (BloodOxygenSensor* s = dynamic_cast<BloodOxygenSensor*>(sensor)) {
//             double oxygenLevel = bloodOxygenDist(rng);
//             s->addDataPoint(new BloodOxygenDataPoint(timestamp, oxygenLevel));
//         } else if (BloodPressureSensor* s = dynamic_cast<BloodPressureSensor*>(sensor)) {
//             unsigned int systolic = systolicDist(rng);
//             unsigned int diastolic = diastolicDist(rng);
//             s->addDataPoint(new BloodPressureDataPoint(timestamp, systolic, diastolic));
//         } else if (HeartRateSensor* s = dynamic_cast<HeartRateSensor*>(sensor)) {
//             unsigned int heartRate = heartRateDist(rng);
//             s->addDataPoint(new HeartRateDataPoint(timestamp, heartRate));
//         }

//         timestamp += 60; // Incrementa di un minuto
//         std::this_thread::sleep_for(std::chrono::seconds(1)); // Attendi un secondo prima di generare il prossimo punto
//     }
// }

#include "DemoSimulation.h"
#include "BloodOxygenDataPoint.h"
#include "BloodPressureDataPoint.h"
#include "HeartRateDataPoint.h"
#include "BloodOxygenSensor.h"
#include "BloodPressureSensor.h"
#include "HeartRateSensor.h"
#include <chrono>
#include <thread>

DemoSimulation::DemoSimulation()
    : rng(std::random_device{}()),
    bloodOxygenDist(95.0, 100.0),
    systolicDist(90, 140),
    diastolicDist(60, 90),
    heartRateDist(60, 100),
    simulationRunning(false),
    currentTimestamp(std::time(nullptr)),
    currentSensor(nullptr)
{}

void DemoSimulation::startSimulation(Sensor* sensor) {
    if (simulationRunning) return;

    currentSensor = sensor;
    simulationRunning = true;
    simulationThread = std::thread(&DemoSimulation::generateDataPoints, this, sensor);
}

void DemoSimulation::stopSimulation() {
    simulationRunning = false;
    if (simulationThread.joinable()) {
        simulationThread.join();
    }
}

void DemoSimulation::restart() {
    if (currentSensor) {
        stopSimulation();
        startSimulation(currentSensor);
    }
}


void DemoSimulation::generateDataPoints(Sensor* sensor) {
    while (simulationRunning) {
        if (BloodOxygenSensor* s = dynamic_cast<BloodOxygenSensor*>(sensor)) {
            double oxygenLevel = bloodOxygenDist(rng);
            s->addDataPoint(new BloodOxygenDataPoint(currentTimestamp, oxygenLevel));
        } else if (BloodPressureSensor* s = dynamic_cast<BloodPressureSensor*>(sensor)) {
            unsigned int systolic = systolicDist(rng);
            unsigned int diastolic = diastolicDist(rng);
            s->addDataPoint(new BloodPressureDataPoint(currentTimestamp, systolic, diastolic));
        } else if (HeartRateSensor* s = dynamic_cast<HeartRateSensor*>(sensor)) {
            unsigned int heartRate = heartRateDist(rng);
            s->addDataPoint(new HeartRateDataPoint(currentTimestamp, heartRate));
        }
        currentTimestamp += 60; // Incrementa di un minuto
        std::this_thread::sleep_for(std::chrono::seconds(1)); // Attendi un secondo prima di generare il prossimo punto
    }
}

// void DemoSimulation::generateDataPoints(Sensor* sensor) {
//     while (simulationRunning) {
//         qDebug() << "Generating new data point";
//         if (BloodOxygenSensor* s = dynamic_cast<BloodOxygenSensor*>(sensor)) {
//             double oxygenLevel = bloodOxygenDist(rng);
//             s->addDataPoint(new BloodOxygenDataPoint(currentTimestamp, oxygenLevel));
//             qDebug() << "Added Blood Oxygen data point:" << oxygenLevel;
//         } else if (BloodPressureSensor* s = dynamic_cast<BloodPressureSensor*>(sensor)) {
//             unsigned int systolic = systolicDist(rng);
//             unsigned int diastolic = diastolicDist(rng);
//             s->addDataPoint(new BloodPressureDataPoint(currentTimestamp, systolic, diastolic));
//             qDebug() << "Added Blood Pressure data point:" << systolic << "/" << diastolic;
//         } else if (HeartRateSensor* s = dynamic_cast<HeartRateSensor*>(sensor)) {
//             unsigned int heartRate = heartRateDist(rng);
//             s->addDataPoint(new HeartRateDataPoint(currentTimestamp, heartRate));
//             qDebug() << "Added Heart Rate data point:" << heartRate;
//         }
//         currentTimestamp += 60; // Incrementa di un minuto
//         std::this_thread::sleep_for(std::chrono::seconds(1)); // Attendi un secondo prima di generare il prossimo punto
//     }
// }

// #include "DemoSimulation.h"
// #include "BloodOxygenDataPoint.h"
// #include "BloodPressureDataPoint.h"
// #include "HeartRateDataPoint.h"
// #include "BloodOxygenSensor.h"
// #include "BloodPressureSensor.h"
// #include "HeartRateSensor.h"
// #include <chrono>
// #include <thread>

// DemoSimulation::DemoSimulation()
//     : rng(std::random_device{}()),
//     bloodOxygenDist(95.0, 100.0),
//     systolicDist(90, 140),
//     diastolicDist(60, 90),
//     heartRateDist(60, 100),
//     simulationRunning(false),
//     currentTimestamp(std::time(nullptr))
// {}

// void DemoSimulation::startSimulation(Sensor* sensor)
// {
//     qDebug() << "DemoSimulation::startSimulation started";

//     if (simulationRunning) {
//         qDebug() << "Simulation already running, ignoring start request";
//         return;
//     }

//     if (!sensor) {
//         qDebug() << "Error: Null sensor provided to startSimulation";
//         return;
//     }

//     qDebug() << "Starting simulation for sensor:" << QString::fromStdString(sensor->getSensorName());

//     simulationRunning = true;
//     currentTimestamp = std::time(nullptr);

//     try {
//         simulationThread = std::thread(&DemoSimulation::generateDataPoints, this, sensor);
//         qDebug() << "Simulation thread started";
//     } catch (const std::exception& e) {
//         qDebug() << "Exception caught while starting simulation thread:" << e.what();
//         simulationRunning = false;
//     }

//     qDebug() << "DemoSimulation::startSimulation completed";
// }
// void DemoSimulation::stopSimulation()
// {
//     simulationRunning = false;
//     if (simulationThread.joinable()) {
//         simulationThread.join();
//     }
// }

// void DemoSimulation::generateDataPoints(Sensor* sensor)
// {
//     qDebug() << "generateDataPoints started for sensor:" << QString::fromStdString(sensor->getSensorName());

//     while (simulationRunning) {
//         try {
//             if (BloodOxygenSensor* s = dynamic_cast<BloodOxygenSensor*>(sensor)) {
//                 double oxygenLevel = bloodOxygenDist(rng);
//                 s->addDataPoint(new BloodOxygenDataPoint(currentTimestamp, oxygenLevel));
//                 qDebug() << "Generated BloodOxygen data point:" << oxygenLevel;
//             } else if (BloodPressureSensor* s = dynamic_cast<BloodPressureSensor*>(sensor)) {
//                 unsigned int systolic = systolicDist(rng);
//                 unsigned int diastolic = diastolicDist(rng);
//                 s->addDataPoint(new BloodPressureDataPoint(currentTimestamp, systolic, diastolic));
//                 qDebug() << "Generated BloodPressure data point - Systolic:" << systolic << "Diastolic:" << diastolic;
//             } else if (HeartRateSensor* s = dynamic_cast<HeartRateSensor*>(sensor)) {
//                 unsigned int heartRate = heartRateDist(rng);
//                 s->addDataPoint(new HeartRateDataPoint(currentTimestamp, heartRate));
//                 qDebug() << "Generated HeartRate data point:" << heartRate;
//             } else {
//                 qDebug() << "Unknown sensor type, skipping data generation";
//             }

//             currentTimestamp += 60; // Incrementa di un minuto
//             std::this_thread::sleep_for(std::chrono::seconds(1)); // Attendi un secondo prima di generare il prossimo punto
//         } catch (const std::exception& e) {
//             qDebug() << "Exception caught while generating data points:" << e.what();
//         } catch (...) {
//             qDebug() << "Unknown exception caught while generating data points";
//         }
//     }

//     qDebug() << "generateDataPoints completed for sensor:" << QString::fromStdString(sensor->getSensorName());
// }

// // DemoSimulation.h
// #ifndef DEMOSIMULATION_H
// #define DEMOSIMULATION_H

// #include "Sensor.h"
// #include "BloodOxygenSensor.h"
// #include "BloodPressureSensor.h"
// #include "HeartRateSensor.h"
// #include <random>
// #include <ctime>

//     class DemoSimulation {
// public:
//     DemoSimulation();
//     void generateDataPoints(Sensor* sensor, int count);

// private:
//     std::mt19937 rng;
//     std::uniform_real_distribution<> bloodOxygenDist;
//     std::uniform_int_distribution<> systolicDist;
//     std::uniform_int_distribution<> diastolicDist;
//     std::uniform_int_distribution<> heartRateDist;

//     void generateBloodOxygenData(BloodOxygenSensor* sensor, int count);
//     void generateBloodPressureData(BloodPressureSensor* sensor, int count);
//     void generateHeartRateData(HeartRateSensor* sensor, int count);
// };

// #endif


// #ifndef DEMOSIMULATION_H
// #define DEMOSIMULATION_H

// #include <random>
// #include <thread>
// #include <atomic>
// #include "model/Sensor.h"

// class DemoSimulation {
// public:
//     DemoSimulation();


//     void startSimulation(Sensor* sensor);
//     void stopSimulation();

// private:
//     void generateDataPoints(Sensor* sensor);

//     std::mt19937 rng;
//     std::uniform_real_distribution<> bloodOxygenDist;
//     std::uniform_int_distribution<> systolicDist;
//     std::uniform_int_distribution<> diastolicDist;
//     std::uniform_int_distribution<> heartRateDist;

//     std::thread simulationThread;
//     std::atomic<bool> simulationRunning;
// };

// #endif // DEMOSIMULATION_H


#ifndef DEMOSIMULATION_H
#define DEMOSIMULATION_H

#include <random>
#include <thread>
#include <atomic>
#include "Sensor.h"

class DemoSimulation {
public:
    DemoSimulation();
    void startSimulation(Sensor* sensor);
    void stopSimulation();
    void restart();


private:
    void generateDataPoints(Sensor* sensor);

    std::mt19937 rng;
    std::uniform_real_distribution<> bloodOxygenDist;
    std::uniform_int_distribution<> systolicDist;
    std::uniform_int_distribution<> diastolicDist;
    std::uniform_int_distribution<> heartRateDist;
    std::atomic<bool> simulationRunning;
    std::thread simulationThread;
    std::atomic<std::time_t> currentTimestamp;
    Sensor* currentSensor;
};

#endif // DEMOSIMULATION_H

// #ifndef DEMOSIMULATION_H
// #define DEMOSIMULATION_H

// #include <random>
// #include <thread>
// #include <atomic>
// #include "Sensor.h"

// class DemoSimulation {
// public:
//     DemoSimulation();
//     void startSimulation(Sensor* sensor);
//     void stopSimulation();

// private:
//     void generateDataPoints(Sensor* sensor);

//     std::mt19937 rng;
//     std::uniform_real_distribution<> bloodOxygenDist;
//     std::uniform_int_distribution<> systolicDist;
//     std::uniform_int_distribution<> diastolicDist;
//     std::uniform_int_distribution<> heartRateDist;
//     std::atomic<bool> simulationRunning;
//     std::thread simulationThread;
//     std::atomic<std::time_t> currentTimestamp;
// };

// #endif // DEMOSIMULATION_H

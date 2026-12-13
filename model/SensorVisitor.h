#ifndef SENSORVISITOR_H
#define SENSORVISITOR_H

class BloodOxygenSensor;
class HeartRateSensor;
class BloodPressureSensor;

class SensorVisitor {
public:
    virtual void visit(BloodOxygenSensor* sensor) = 0;
    virtual void visit(HeartRateSensor* sensor) = 0;
    virtual void visit(BloodPressureSensor* sensor) = 0;
    virtual ~SensorVisitor() = default;
};

#endif // SENSORVISITOR_H

#ifndef SENSORCONSTVISITOR_H
#define SENSORCONSTVISITOR_H


class HeartRateSensor;
class BloodOxygenSensor;
class BloodPressureSensor;


class SensorConstVisitor {
public:
    virtual ~SensorConstVisitor() {};
    virtual void visit(const HeartRateSensor* heartRateSensor) = 0;
    virtual void visit(const BloodOxygenSensor* bloodOxygenSensor) = 0;
    virtual void visit(const BloodPressureSensor* bloodPressureSensor) = 0;

};



#endif // SENSORCONSTVISITOR_H

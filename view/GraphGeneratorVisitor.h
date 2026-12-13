#ifndef GRAPHGENERATORVISITOR_H
#define GRAPHGENERATORVISITOR_H

#include <QtCharts>
#include "model/SensorConstVisitor.h"
#include "model/HeartRateSensor.h"
#include "model/BloodOxygenSensor.h"
#include "model/BloodPressureSensor.h"



    class GraphGeneratorVisitor : public SensorConstVisitor {
public:
    GraphGeneratorVisitor(QChart* existingChart = nullptr);
    virtual ~GraphGeneratorVisitor();

    void visit(const HeartRateSensor* sensor) override;
    void visit(const BloodOxygenSensor* sensor) override;
    void visit(const BloodPressureSensor* sensor) override;

    QChart* getChart() const;

private:
    QChart* chart;
    void setupChart(const QString& title);
    void updateHeartRateChart(const HeartRateSensor* sensor);
    void updateBloodOxygenChart(const BloodOxygenSensor* sensor);
    void updateBloodPressureChart(const BloodPressureSensor* sensor);
};

#endif // GRAPHGENERATORVISITOR_H

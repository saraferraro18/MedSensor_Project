#ifndef SENSORLISTITEMWIDGET_H
#define SENSORLISTITEMWIDGET_H

#include <QWidget>
#include <QLabel>
#include "model/Sensor.h"
#include "model/SensorConstVisitor.h"

class SensorListItemWidget : public QWidget, public SensorConstVisitor
{
    Q_OBJECT

public:
    explicit SensorListItemWidget(const Sensor* sensor, QWidget *parent = nullptr);

    // Implementazione dei metodi del Visitor
    void visit(const HeartRateSensor*) override;
    void visit(const BloodOxygenSensor*) override;
    void visit(const BloodPressureSensor*) override;

    const Sensor* getSensor() const;
    void updateSensorName(const QString& newName);

private:
    QLabel* iconLabel;
    QLabel* idLabel;
    QLabel* typeLabel;
    QLabel* nameLabel;
    const Sensor* sensor;

    void setupUI();
    void setIcon(const QString& iconPath);
};

#endif // SENSORLISTITEMWIDGET_H

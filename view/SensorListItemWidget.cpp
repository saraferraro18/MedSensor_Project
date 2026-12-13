#include "SensorListItemWidget.h"
#include <QHBoxLayout>
#include "model/HeartRateSensor.h"
#include "model/BloodOxygenSensor.h"
#include "model/BloodPressureSensor.h"

SensorListItemWidget::SensorListItemWidget(const Sensor* sensor, QWidget *parent)
    : QWidget(parent), sensor(sensor)
{
    setupUI();
    sensor->accept(*this);
}

void SensorListItemWidget::setupUI()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    iconLabel = new QLabel(this);
    idLabel = new QLabel(QString("ID: %1").arg(sensor->getId()), this);
    typeLabel = new QLabel(this);
    nameLabel = new QLabel(QString::fromStdString(sensor->getSensorName()), this);

    mainLayout->addWidget(iconLabel);
    mainLayout->addWidget(idLabel);
    mainLayout->addWidget(typeLabel);
    mainLayout->addWidget(nameLabel);


    idLabel->setMinimumWidth(60);
    typeLabel->setMinimumWidth(120);
}

void SensorListItemWidget::setIcon(const QString& iconPath)
{
    iconLabel->setPixmap(QPixmap(iconPath).scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void SensorListItemWidget::visit(const HeartRateSensor*)
{
    setIcon(":/icons/heart_rate_icon.png");
    typeLabel->setText("Heart Rate Sensor");
}

void SensorListItemWidget::visit(const BloodOxygenSensor*)
{
    setIcon(":/icons/blood_oxygen_icon.png");
    typeLabel->setText("Blood Oxygen Sensor");
}

void SensorListItemWidget::visit(const BloodPressureSensor*)
{
    setIcon(":/icons/blood_pressure_icon.png");
    typeLabel->setText("Blood Pressure Sensor");
}

const Sensor* SensorListItemWidget:: getSensor() const { return sensor; }

void SensorListItemWidget::updateSensorName(const QString& newName)
{
    nameLabel->setText(newName);
}

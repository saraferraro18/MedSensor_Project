#ifndef CREATEUSERDIALOG_H
#define CREATEUSERDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QListWidget>
#include <QSet>
#include "model/AppDataManager.h"

class CreateUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CreateUserDialog(AppDataManager* dataManager, QWidget *parent = nullptr);

private slots:
    void onAddSensor();
    void onConfirm();
    void onCancel();
    void onAddSensorsToggled(bool checked);
    void onSensorTypeChanged(int index);

private:
    AppDataManager* appDataManager;
    QLineEdit* nameEdit;
    QSpinBox* ageSpinBox;
    QCheckBox* addSensorsCheckBox;
    QComboBox* sensorTypeCombo;
    QLineEdit* sensorNameEdit;
    QPushButton* addButton;
    QListWidget* sensorsList;
    QPushButton* confirmButton;
    QPushButton* cancelButton;

    QSet<std::string> availableSensorTypes;

    void setupUI();
    void updateSensorTypeCombo();

signals:
    void userCreated(User* newUser);
    void sensorAdded(const Sensor* newSensor);
};

#endif // CREATEUSERDIALOG_H

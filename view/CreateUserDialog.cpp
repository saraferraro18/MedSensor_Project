#include "CreateUserDialog.h"
#include "model/User.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>


CreateUserDialog::CreateUserDialog(AppDataManager* dataManager, QWidget *parent)
    : QDialog(parent), appDataManager(dataManager)
{
    setupUI();
    setWindowTitle("Create User");
}

void CreateUserDialog::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Name
    QHBoxLayout* nameLayout = new QHBoxLayout();
    nameLayout->addWidget(new QLabel("Name:"));
    nameEdit = new QLineEdit();
    nameLayout->addWidget(nameEdit);
    mainLayout->addLayout(nameLayout);

    // Age
    QHBoxLayout* ageLayout = new QHBoxLayout();
    ageLayout->addWidget(new QLabel("Age:"));
    ageSpinBox = new QSpinBox();
    ageSpinBox->setRange(0, 120);
    ageLayout->addWidget(ageSpinBox);
    mainLayout->addLayout(ageLayout);

    // Add Sensors checkbox
    addSensorsCheckBox = new QCheckBox("Add Sensors");
    mainLayout->addWidget(addSensorsCheckBox);

    // Sensor Type
    QHBoxLayout* sensorTypeLayout = new QHBoxLayout();
    sensorTypeLayout->addWidget(new QLabel("Type:"));
    sensorTypeCombo = new QComboBox();
    sensorTypeLayout->addWidget(sensorTypeCombo);
    mainLayout->addLayout(sensorTypeLayout);

    // Sensor Name
    QHBoxLayout* sensorNameLayout = new QHBoxLayout();
    sensorNameLayout->addWidget(new QLabel("Name:"));
    sensorNameEdit = new QLineEdit();
    sensorNameLayout->addWidget(sensorNameEdit);
    mainLayout->addLayout(sensorNameLayout);

    // Add button
    addButton = new QPushButton("ADD");
    mainLayout->addWidget(addButton);

    // Sensors list
    sensorsList = new QListWidget();
    mainLayout->addWidget(sensorsList);

    // Confirm and Cancel buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    confirmButton = new QPushButton("CONFIRM");
    cancelButton = new QPushButton("CANCEL");
    buttonLayout->addWidget(confirmButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);

    // Initialize available sensor types
    availableSensorTypes = {"HeartRateSensor", "BloodPressureSensor", "BloodOxygenSensor"};

    // Populate the ComboBox with available sensor types
    updateSensorTypeCombo();

    // Connect signals and slots
    connect(addSensorsCheckBox, &QCheckBox::toggled, this, &CreateUserDialog::onAddSensorsToggled);
    connect(addButton, &QPushButton::clicked, this, &CreateUserDialog::onAddSensor);
    connect(confirmButton, &QPushButton::clicked, this, &CreateUserDialog::onConfirm);
    connect(cancelButton, &QPushButton::clicked, this, &CreateUserDialog::onCancel);
    connect(sensorTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CreateUserDialog::onSensorTypeChanged);

    // Initially disable sensor-related widgets
    onAddSensorsToggled(false);
}

void CreateUserDialog::updateSensorTypeCombo()
{
    sensorTypeCombo->clear();
    for (const auto &type : std::as_const(availableSensorTypes)) {
        sensorTypeCombo->addItem(QString::fromStdString(type));
    }
}
void CreateUserDialog::onAddSensorsToggled(bool checked)
{
    sensorTypeCombo->setEnabled(checked);
    sensorNameEdit->setEnabled(checked);
    addButton->setEnabled(checked && !availableSensorTypes.empty());
    sensorsList->setEnabled(checked);
}

void CreateUserDialog::onAddSensor()
{
    QString sensorType = sensorTypeCombo->currentText();
    QString sensorName = sensorNameEdit->text();
    if (!sensorName.isEmpty() && !sensorType.isEmpty()) {
        sensorsList->addItem(sensorType + ": " + sensorName);
        sensorNameEdit->clear();

        // Remove the added sensor type from available options
        availableSensorTypes.remove(sensorType.toStdString());
        updateSensorTypeCombo();

        // Disable the Add button if no more sensor types are available
        addButton->setEnabled(!availableSensorTypes.empty());
    }
}

void CreateUserDialog::onSensorTypeChanged(int index)
{
    addButton->setEnabled(index != -1);
}

void CreateUserDialog::onConfirm()
{
    QString name = nameEdit->text();
    unsigned int age = ageSpinBox->value();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Invalid Input", "Please enter a name.");
        return;
    }
    if (age == 0) {
        QMessageBox::warning(this, "Invalid Input", "Age is required.");
        return;
    }

    User* newUser = appDataManager->createUser(name.toStdString(), age);
    if (addSensorsCheckBox->isChecked()) {
        for (int i = 0; i < sensorsList->count(); ++i) {
            QString item = sensorsList->item(i)->text();
            QStringList parts = item.split(": ");
            QString sensorType = parts[0];
            QString sensorName = parts[1];

            Sensor* newSensor = newUser->addSensor(sensorType.toStdString(), sensorName.toStdString());
            emit sensorAdded(newSensor);
        }
    }
    emit userCreated(newUser);
    accept();
}

void CreateUserDialog::onCancel()
{
    reject();
}



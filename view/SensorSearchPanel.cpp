#include "SensorSearchPanel.h"
#include "model/User.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

SensorSearchPanel::SensorSearchPanel(AppDataManager* dataManager, QWidget *parent)
    : QWidget(parent), appDataManager(dataManager)
{
    searchLineEdit = new QLineEdit(this);
    searchButton = new QPushButton("Search", this);
    filterButton = new QPushButton("Filter", this);
    sensorTypeComboBox = new QComboBox(this);
    showAllSensorsButton = new QPushButton("Show All Sensors", this);
    sensorListWidget = new QListWidget(this);

    sensorTypeComboBox->addItems({"BloodOxygen", "BloodPressure", "HeartRate"});

    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->addWidget(searchLineEdit);
    searchLayout->addWidget(searchButton);
    searchLayout->addWidget(filterButton);
    layout->addLayout(searchLayout);
    layout->addWidget(sensorTypeComboBox);
    layout->addWidget(showAllSensorsButton);
    layout->addWidget(sensorListWidget);

    connect(searchButton, &QPushButton::clicked, this, &SensorSearchPanel::onSearch);
    connect(filterButton, &QPushButton::clicked, this, &SensorSearchPanel::onFilter);
    connect(showAllSensorsButton, &QPushButton::clicked, this, &SensorSearchPanel::onShowAllSensors);
    connect(searchLineEdit, &QLineEdit::returnPressed, this, &SensorSearchPanel::onSearch);
}

void SensorSearchPanel::onSearch()
{
    performSearch(searchLineEdit->text());
}

void SensorSearchPanel::performSearch(const QString &searchTerm)
{
    sensorListWidget->clear();
    bool isNumber;
    unsigned int idSubset = searchTerm.toUInt(&isNumber);

    std::vector<const Sensor*> searchResults;
    if (isNumber) {
        searchResults = appDataManager->searchSensorByIdSubset(idSubset);
    } else {
        searchResults = appDataManager->searchSensors(searchTerm.toStdString());
    }

    for (const Sensor* sensor : searchResults) {
        addSensorWidget(sensor);
    }
}

void SensorSearchPanel::onFilter()
{
    performFilter(sensorTypeComboBox->currentText());
}

void SensorSearchPanel::performFilter(const QString &sensorType)
{
    sensorListWidget->clear();
    std::vector<const Sensor*> filteredSensors = appDataManager->filterSensorsByType(sensorType.toStdString());
    for (const Sensor* sensor : filteredSensors) {
        addSensorWidget(sensor);
    }
}

void SensorSearchPanel::onShowAllSensors()
{
    sensorListWidget->clear();
    for (const Sensor* sensor : appDataManager->getAllSensors()) {
        addSensorWidget(sensor);
    }
}

void SensorSearchPanel::addSensorWidget(const Sensor* sensor)
{
    QListWidgetItem* item = new QListWidgetItem(sensorListWidget);
    SensorListItemWidget* sensorWidget = new SensorListItemWidget(sensor);
    item->setSizeHint(sensorWidget->sizeHint());
    sensorListWidget->addItem(item);
    sensorListWidget->setItemWidget(item, sensorWidget);
}



void SensorSearchPanel::removeUserSensors(unsigned int userId) {
    for (int i = sensorListWidget->count() - 1; i >= 0; --i) {
        QListWidgetItem* item = sensorListWidget->item(i);
        SensorListItemWidget* widget = qobject_cast<SensorListItemWidget*>(sensorListWidget->itemWidget(item));
        if (widget) {
            const Sensor* sensor = widget->getSensor();
            const User* user = appDataManager->getUserById(userId);
            if (user) {
                const auto& userSensors = user->getSensors();
                if (std::find(userSensors.begin(), userSensors.end(), sensor) != userSensors.end()) {
                    delete sensorListWidget->takeItem(i);
                }
            }
        }
    }
}
void SensorSearchPanel::addSensorToList(const Sensor* sensor)
{
    addSensorWidget(sensor);
}

void SensorSearchPanel::updateSensorName(unsigned int sensorId, const QString& newName)
{
    QListWidgetItem* item = findSensorItem(sensorId);
    if (item) {
        SensorListItemWidget* widget = qobject_cast<SensorListItemWidget*>(sensorListWidget->itemWidget(item));
        if (widget) {
            widget->updateSensorName(newName);
        }
    }
}

void SensorSearchPanel::removeSensor(unsigned int sensorId)
{
    QListWidgetItem* item = findSensorItem(sensorId);
    if (item) {
        delete sensorListWidget->takeItem(sensorListWidget->row(item));
    }
}

QListWidgetItem* SensorSearchPanel::findSensorItem(unsigned int sensorId)
{
    for (int i = 0; i < sensorListWidget->count(); ++i) {
        QListWidgetItem* item = sensorListWidget->item(i);
        SensorListItemWidget* widget = qobject_cast<SensorListItemWidget*>(sensorListWidget->itemWidget(item));
        if (widget && widget->getSensor()->getId() == sensorId) {
            return item;
        }
    }
    return nullptr;
}

void SensorSearchPanel::clearSensorList()
{
    sensorListWidget->clear();
}

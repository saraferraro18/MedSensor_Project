QT       += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    model/AppDataManager.cpp \
    model/BloodOxygenDataPoint.cpp \
    model/BloodOxygenSensor.cpp \
    model/BloodPressureDataPoint.cpp \
    model/BloodPressureSensor.cpp \
    model/DataPoint.cpp \
    model/DemoSimulation.cpp \
    model/HeartRateDataPoint.cpp \
    model/HeartRateSensor.cpp \
    model/Sensor.cpp \
    model/SensorFactory.cpp \
    model/User.cpp \
    view/CreateUserDialog.cpp \
    view/EditUserDialog.cpp \
    view/GraphGeneratorVisitor.cpp \
    view/GraphPanel.cpp \
    view/SensorListItemWidget.cpp \
    view/SensorSearchPanel.cpp \
    view/UserListItemWidget.cpp \
    view/UserSearchPanel.cpp \
    view/mainwindow.cpp

HEADERS += \
    model/AppDataManager.h \
    model/BloodOxygenDataPoint.h \
    model/BloodOxygenSensor.h \
    model/BloodPressureDataPoint.h \
    model/BloodPressureSensor.h \
    model/DataPoint.h \
    model/DemoSimulation.h \
    model/HeartRateDataPoint.h \
    model/HeartRateSensor.h \
    model/PersistenceManager.h \
    model/Sensor.h \
    model/SensorConstVisitor.h \
    model/SensorFactory.h \
    model/SensorVisitor.h \
    model/User.h \
    view/CreateUserDialog.h \
    view/EditUserDialog.h \
    view/GraphGeneratorVisitor.h \
    view/GraphPanel.h \
    view/SensorListItemWidget.h \
    view/SensorSearchPanel.h \
    view/UserListItemWidget.h \
    view/UserSearchPanel.h \
    view/mainwindow.h

FORMS +=

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

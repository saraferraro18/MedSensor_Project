#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include "model/AppDataManager.h"
#include "view/UserSearchPanel.h"
#include "view/SensorSearchPanel.h"
#include "view/GraphPanel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void setupUI();
    void createMenuAndToolbar();
    void createCentralWidget();
    void setupConnections();
    bool maybeSave();
    bool hasUnsavedChanges() const;
    bool saveFile(const QString &fileName);
    void loadFile(const QString &fileName);

    AppDataManager* appDataManager;
    UserSearchPanel* userSearchPanel;
    SensorSearchPanel* sensorSearchPanel;
    GraphPanel* graphPanel;
    QSplitter* mainSplitter;

    QMenu* fileMenu;
    QMenu* userMenu;
    QMenu* aboutMenu;
    QToolBar* toolBar;

    QString currentFile;
    bool isModified;
    void updateUserList();
    void updateSensorList();

private slots:
    void onCreateUser();
    bool onSaveFile();
    bool onSaveAsFile();
    void onOpenFile();
    void onExit();
    void onAboutThisProgram();
    //void onUserUpdated();
    void onShowCharts(User* user);
    void onSensorNameChanged(unsigned int sensorId, const QString& newName);
    void onSensorDeleted(unsigned int sensorId);
    void onSensorAdded(Sensor* newSensor);
    void onUserUpdated(unsigned int userId, const std::string& newName, unsigned int newAge);
    void onUserDeleted(unsigned int userId);
};

#endif // MAINWINDOW_H


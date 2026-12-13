#include "mainWindow.h"
#include "view/CreateUserDialog.h"
#include <QMenuBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QAction>
#include <QCloseEvent>
#include <QStatusBar>

// MainWindow::MainWindow(QWidget *parent)
//     : QMainWindow(parent), appDataManager(new AppDataManager()), isModified(false)
// {
//     setupUI();
//     statusBar()->showMessage(tr("Ready"));
// }

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), appDataManager(new AppDataManager()), isModified(false)
{
    try {
        setupUI();
        statusBar()->showMessage(tr("Ready"));
    } catch (const std::exception& e) {
        qCritical() << "Exception in MainWindow constructor:" << e.what();
        QMessageBox::critical(this, "Error", QString("An error occurred: %1").arg(e.what()));
    } catch (...) {
        qCritical() << "Unknown exception in MainWindow constructor";
        QMessageBox::critical(this, "Error", "An unknown error occurred");
    }
}



void MainWindow::createCentralWidget()
{
    mainSplitter = new QSplitter(Qt::Horizontal);

    // Left panel
    QWidget* leftPanel = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);

    userSearchPanel = new UserSearchPanel(appDataManager);
    sensorSearchPanel = new SensorSearchPanel(appDataManager);

    leftLayout->addWidget(userSearchPanel);
    leftLayout->addWidget(sensorSearchPanel);

    // Right panel
    graphPanel = new GraphPanel(appDataManager);

    mainSplitter->addWidget(leftPanel);
    mainSplitter->addWidget(graphPanel);
    mainSplitter->setSizes({400, 800});

    setCentralWidget(mainSplitter);
}

void MainWindow::setupConnections()
{
    connect(userSearchPanel, &UserSearchPanel::userDeleted,
            sensorSearchPanel, &SensorSearchPanel::removeUserSensors);
    connect(userSearchPanel, &UserSearchPanel::userUpdated, this, &MainWindow::onUserUpdated);

    connect(userSearchPanel, &UserSearchPanel::showCharts, this, &MainWindow::onShowCharts);

    connect(graphPanel, &GraphPanel::sensorNameChanged, this, &MainWindow::onSensorNameChanged);
    connect(graphPanel, &GraphPanel::sensorDeleted, this, &MainWindow::onSensorDeleted);
    connect(graphPanel, &GraphPanel::sensorAdded, this, &MainWindow::onSensorAdded);

    connect(userSearchPanel, &UserSearchPanel::userDeleted, this, &MainWindow::onUserDeleted);
}
void MainWindow::onShowCharts(User* user)
{
    qDebug() << "onShowCharts called with user:" << (user ? user->getName().c_str() : "nullptr");

    if (!graphPanel) {
        qDebug() << "Error: graphPanel is null";
        QMessageBox::warning(this, "Error", "Graph panel is not initialized");
        return;
    }

    try {
        if (user) {
            qDebug() << "Setting user in graphPanel";
            graphPanel->setUser(user);
            qDebug() << "User set in graphPanel";
        } else {
            qDebug() << "User is nullptr, not setting in graphPanel";
            graphPanel->setUser(nullptr);
        }
    } catch (const std::exception& e) {
        qDebug() << "Exception caught while setting user in graphPanel:" << e.what();
        QMessageBox::warning(this, "Error", QString("An error occurred while showing charts: %1").arg(e.what()));
    } catch (...) {
        qDebug() << "Unknown exception caught while setting user in graphPanel";
        QMessageBox::warning(this, "Error", "An unknown error occurred while showing charts");
    }

    qDebug() << "onShowCharts completed";
}

void MainWindow::onSensorNameChanged(unsigned int sensorId, const QString& newName)
{
    sensorSearchPanel->updateSensorName(sensorId, newName);
    isModified = true;
    statusBar()->showMessage(tr("Sensor name updated"), 2000);
}

void MainWindow::onSensorDeleted(unsigned int sensorId)
{
    sensorSearchPanel->removeSensor(sensorId);
    isModified = true;
    statusBar()->showMessage(tr("Sensor deleted"), 2000);
}

void MainWindow::onSensorAdded(Sensor* newSensor)
{
    sensorSearchPanel->addSensorToList(newSensor);
    isModified = true;
    statusBar()->showMessage(tr("New sensor added"), 2000);
}

MainWindow::~MainWindow()
{
    delete appDataManager;
}

void MainWindow::setupUI()
{
    setWindowTitle("Health Monitoring System");
    setGeometry(100, 100, 1200, 800);

    createMenuAndToolbar();
    createCentralWidget();
    setupConnections();
}



void MainWindow::createMenuAndToolbar()
{
    // File Menu
    fileMenu = menuBar()->addMenu("File");

    QAction* openAction = new QAction(QIcon(":/icons/open.png"), "Open", this);
    openAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_O));
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpenFile);
    fileMenu->addAction(openAction);

    QAction* saveAction = new QAction(QIcon(":/icons/save.png"), "Save", this);
    saveAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_S));
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveFile);
    fileMenu->addAction(saveAction);

    QAction* saveAsAction = new QAction("Save As", this);
    saveAsAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_S));
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::onSaveAsFile);
    fileMenu->addAction(saveAsAction);

    fileMenu->addSeparator();

    QAction* exitAction = new QAction("Exit", this);
    exitAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_E));
    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);
    fileMenu->addAction(exitAction);

    // User Menu
    userMenu = menuBar()->addMenu("User");

    QAction* createUserAction = new QAction(QIcon(":/icons/create_user.png"), "Create User", this);
    createUserAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_C));
    connect(createUserAction, &QAction::triggered, this, &MainWindow::onCreateUser);
    userMenu->addAction(createUserAction);

    // Help Menu
    aboutMenu = menuBar()->addMenu("Help");

    QAction* aboutAction = new QAction("About This Program", this);
    aboutAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_A));
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAboutThisProgram);
    aboutMenu->addAction(aboutAction);

    // Toolbar
    toolBar = addToolBar("Main Toolbar");
    toolBar->addAction(openAction);
    toolBar->addAction(saveAction);
    toolBar->addSeparator();
    toolBar->addAction(createUserAction);
}

// void MainWindow::setupConnections()
// {
//     connect(userSearchPanel, &UserSearchPanel::userDeleted,
//             sensorSearchPanel, &SensorSearchPanel::removeUserSensors);
//     connect(userSearchPanel, &UserSearchPanel::userUpdated, this, &MainWindow::onUserUpdated);
//     // In MainWindow.cpp, nel metodo setupConnections()
//     connect(userSearchPanel, &UserSearchPanel::showCharts, this, &MainWindow::onShowCharts);
// }

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

bool MainWindow::maybeSave()
{
    if (!isModified)
        return true;

    const QMessageBox::StandardButton ret
        = QMessageBox::warning(this, tr("Application"),
                               tr("The document has been modified.\n"
                                  "Do you want to save your changes?"),
                               QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    switch (ret) {
    case QMessageBox::Save:
        return onSaveFile();
    case QMessageBox::Cancel:
        return false;
    default:
        break;
    }
    return true;
}

bool MainWindow::hasUnsavedChanges() const
{
    return isModified;
}

void MainWindow::onCreateUser()
{
    CreateUserDialog dialog(appDataManager, this);
    connect(&dialog, &CreateUserDialog::userCreated, userSearchPanel, &UserSearchPanel::addUserToList);
    connect(&dialog, &CreateUserDialog::sensorAdded, sensorSearchPanel, &SensorSearchPanel::addSensorToList);
    if (dialog.exec() == QDialog::Accepted) {
        isModified = true;
        statusBar()->showMessage(tr("New user created"), 2000);
    }
}

bool MainWindow::onSaveFile()
{
    if (currentFile.isEmpty()) {
        return onSaveAsFile();
    } else {
        return saveFile(currentFile);
    }
}

bool MainWindow::onSaveAsFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save File As"), "", tr("JSON Files (*.json);;All Files (*)"));
    if (fileName.isEmpty())
        return false;

    return saveFile(fileName);
}

bool MainWindow::saveFile(const QString &fileName)
{
    try {
        appDataManager->exportAllUsersToJson(fileName.toStdString());
        currentFile = fileName;
        isModified = false;
        statusBar()->showMessage(tr("File saved"), 2000);
        return true;
    } catch (const std::runtime_error& e) {
        QMessageBox::warning(this, tr("Application"),
                             tr("Cannot write file %1:\n%2.")
                                 .arg(fileName, QString::fromStdString(e.what())));
        return false;
    }
}

// void MainWindow::loadFile(const QString &fileName)
// {
//     try {
//         appDataManager->importUsersFromJson(fileName.toStdString());
//         currentFile = fileName;
//         isModified = false;
//         statusBar()->showMessage(tr("File loaded"), 2000);

//         // TODO: Update UI to reflect loaded data
//         // For example:
//         // updateUserList();
//         // updateSensorList();
//     } catch (const std::runtime_error& e) {
//         QMessageBox::warning(this, tr("Application"),
//                              tr("Cannot read file %1:\n%2.")
//                                  .arg(fileName, QString::fromStdString(e.what())));
//     }
// }

void MainWindow::loadFile(const QString &fileName)
{
    try {
        appDataManager->importUsersFromJson(fileName.toStdString());
        currentFile = fileName;
        isModified = false;
        statusBar()->showMessage(tr("File loaded"), 2000);

        updateUserList();
        updateSensorList();

        // Aggiorna il GraphPanel se presente
        if (graphPanel) {
            if (!appDataManager->getAllUsers().empty()) {
                graphPanel->setUser(appDataManager->getAllUsers().front());
            } else {
                graphPanel->setUser(nullptr);
            }
        }
    } catch (const std::runtime_error& e) {
        QMessageBox::warning(this, tr("Application"),
                             tr("Cannot read file %1:\n%2.")
                                 .arg(fileName, QString::fromStdString(e.what())));
    }
}

void MainWindow::onOpenFile()
{
    if (maybeSave()) {
        QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "", tr("JSON Files (*.json);;All Files (*)"));
        if (!fileName.isEmpty()) {
            loadFile(fileName);
        }
    }
}

void MainWindow::onExit()
{
    close();  // This will trigger closeEvent
}

void MainWindow::onAboutThisProgram()
{
    QMessageBox::about(this, "About Health Monitoring System",
                       "Health Monitoring System\n\n"
                       "Version 1.0\n"
                       "Copyright © 2024");
}

// void MainWindow::onUserUpdated()
// {

//     isModified = true;
//     statusBar()->showMessage(tr("User updated"), 2000);
// }


void MainWindow::updateUserList()
{
    userSearchPanel->clearUserList();
    for (User* user : appDataManager->getAllUsers()) {
        userSearchPanel->addUserToList(user);
    }
}

void MainWindow::updateSensorList()
{
    sensorSearchPanel->clearSensorList();
    for (User* user : appDataManager->getAllUsers()) {
        for (Sensor* sensor : user->getSensors()) {
            sensorSearchPanel->addSensorToList(sensor);
        }
    }
}

void MainWindow::onUserUpdated(unsigned int userId, const std::string& newName, unsigned int newAge)
{
    // Aggiorna l'AppDataManager
    appDataManager->updateUser(userId, newName, newAge);

    // Aggiorna il GraphPanel se l'utente corrente è quello modificato
    if (graphPanel) {
        User* currentUser = graphPanel->getCurrentUser();
        if (currentUser && currentUser->getUserId() == userId) {
            graphPanel->updateUserInfo(userId, QString::fromStdString(newName), newAge);
        }
    }

    isModified = true;
    statusBar()->showMessage(tr("User updated"), 2000);
}

void MainWindow::onUserDeleted(unsigned int userId)
{
    // Rimuovi l'utente dall'AppDataManager
    appDataManager->deleteUser(userId);

    // Aggiorna il GraphPanel se l'utente corrente è quello eliminato
    if (graphPanel) {
        User* currentUser = graphPanel->getCurrentUser();
        if (currentUser && currentUser->getUserId() == userId) {
            graphPanel->clearCurrentUser();
        }
    }

    isModified = true;
    statusBar()->showMessage(tr("User deleted"), 2000);
}



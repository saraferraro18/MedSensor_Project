#ifndef USERSEARCHPANEL_H
#define USERSEARCHPANEL_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QListWidget>
#include "model/AppDataManager.h"
#include "UserListItemWidget.h"

class UserSearchPanel : public QWidget
{
    Q_OBJECT
public:
    explicit UserSearchPanel(AppDataManager* dataManager, QWidget *parent = nullptr);
    void clearUserList();

public slots:
    void addUserToList(User* user);

signals:
    void userDeleted(unsigned int userId);
    void userUpdated(unsigned int userId, const std::string& newName, unsigned int newAge);
    void showCharts(User* user);

private slots:
    void onSearch();
    void onShowAllUsers();
    void onDeleteUser(unsigned int userId);
    void onEditUser(User* user);
private:
    void performSearch(const QString &searchTerm);
    void setupConnections();

    QLineEdit *searchLineEdit;
    QPushButton *searchButton;
    QPushButton *showAllUsersButton;
    QListWidget *userListWidget;
    AppDataManager *appDataManager;
};

#endif // USERSEARCHPANEL_H

#include "UserSearchPanel.h"
#include "model/User.h"
#include "view/EditUserDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

UserSearchPanel::UserSearchPanel(AppDataManager* dataManager, QWidget *parent)
    : QWidget(parent), appDataManager(dataManager)
{
    searchLineEdit = new QLineEdit(this);
    searchButton = new QPushButton("Search", this);
    showAllUsersButton = new QPushButton("Show All Users", this);
    userListWidget = new QListWidget(this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->addWidget(searchLineEdit);
    searchLayout->addWidget(searchButton);
    layout->addLayout(searchLayout);
    layout->addWidget(showAllUsersButton);
    layout->addWidget(userListWidget);

    setupConnections();
}

void UserSearchPanel::setupConnections()
{
    connect(searchButton, &QPushButton::clicked, this, &UserSearchPanel::onSearch);
    connect(showAllUsersButton, &QPushButton::clicked, this, &UserSearchPanel::onShowAllUsers);
    connect(searchLineEdit, &QLineEdit::returnPressed, this, &UserSearchPanel::onSearch);
}

void UserSearchPanel::onSearch()
{
    performSearch(searchLineEdit->text());
}

void UserSearchPanel::performSearch(const QString &searchTerm)
{
    userListWidget->clear();
    bool isNumber;
    unsigned int idSubset = searchTerm.toUInt(&isNumber);

    std::vector<User*> searchResults;
    if (isNumber) {
        searchResults = appDataManager->searchUsersByIdSubset(idSubset);
    } else {
        searchResults = appDataManager->searchUsers(searchTerm.toStdString());
    }

    for (User* user : searchResults) {
        addUserToList(user);
    }
}

void UserSearchPanel::onShowAllUsers()
{
    userListWidget->clear();
    for (const User* user : appDataManager->getAllUsers()) {
        addUserToList(const_cast<User*>(user));
    }
}

void UserSearchPanel::addUserToList(User* user)
{
    QListWidgetItem* item = new QListWidgetItem(userListWidget);
    UserListItemWidget* userWidget = new UserListItemWidget(user);
    item->setSizeHint(userWidget->sizeHint());
    userListWidget->addItem(item);
    userListWidget->setItemWidget(item, userWidget);

    // Connetti il segnale deleteUser del widget all'slot onDeleteUser del pannello
    connect(userWidget, &UserListItemWidget::deleteUser, this, &UserSearchPanel::onDeleteUser);
    connect(userWidget, &UserListItemWidget::editUser, this, &UserSearchPanel::onEditUser);
    connect(userWidget, &UserListItemWidget::showCharts, this, &UserSearchPanel::showCharts); // Aggiungi questa linea

}

// void UserSearchPanel::onDeleteUser(unsigned int userId)
// {
//     QMessageBox::StandardButton reply;
//     reply = QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to delete this user?",
//                                   QMessageBox::Yes|QMessageBox::No);
//     if (reply == QMessageBox::Yes) {


//         // Rimuovi l'elemento dalla lista
//         for (int i = 0; i < userListWidget->count(); ++i) {
//             QListWidgetItem* item = userListWidget->item(i);
//             UserListItemWidget* widget = qobject_cast<UserListItemWidget*>(userListWidget->itemWidget(item));
//             if (widget) {
//                 User* user = appDataManager->getUserById(userId);
//                 if (user && user->getUserId() == userId) {
//                     delete userListWidget->takeItem(i);
//                     break;
//                 }
//             }
//         }
//         emit userDeleted(userId);
//         appDataManager->deleteUser(userId);

//     }
// }
void UserSearchPanel::onDeleteUser(unsigned int userId)
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to delete this user?",
                                  QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // Rimuovi l'elemento dalla lista
        for (int i = 0; i < userListWidget->count(); ++i) {
            QListWidgetItem* item = userListWidget->item(i);
            UserListItemWidget* widget = qobject_cast<UserListItemWidget*>(userListWidget->itemWidget(item));
            if (widget && widget->getUser()->getUserId() == userId) {
                delete userListWidget->takeItem(i);
                break;
            }
        }

        emit userDeleted(userId);
    }
}
// In UserSearchPanel.cpp
void UserSearchPanel::onEditUser(User* user)
{
    EditUserDialog dialog(user, this);
    connect(&dialog, &EditUserDialog::userUpdated, this, &UserSearchPanel::userUpdated);
    connect(&dialog, &EditUserDialog::userUpdated, this, [this](unsigned int userId, const std::string& newName, unsigned int newAge) {
        appDataManager->updateUser(userId, newName, newAge);

        // Aggiorna la visualizzazione dell'utente nella lista
        for (int i = 0; i < userListWidget->count(); ++i) {
            QListWidgetItem* item = userListWidget->item(i);
            UserListItemWidget* widget = qobject_cast<UserListItemWidget*>(userListWidget->itemWidget(item));
            if (widget && widget->getUser()->getUserId() == userId) {
                // Ricreiamo il widget con le informazioni aggiornate
                User* updatedUser = widget->getUser();
                UserListItemWidget* newWidget = new UserListItemWidget(updatedUser);
                userListWidget->setItemWidget(item, newWidget);

                // Ricolleghiamo i segnali per il nuovo widget
                connect(newWidget, &UserListItemWidget::deleteUser, this, &UserSearchPanel::onDeleteUser);
                connect(newWidget, &UserListItemWidget::editUser, this, &UserSearchPanel::onEditUser);

                delete widget;  // Eliminiamo il vecchio widget
                break;
            }
        }
    });
    dialog.exec();
}

void UserSearchPanel::clearUserList()
{
    userListWidget->clear();
}

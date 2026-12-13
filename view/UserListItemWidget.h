#ifndef USERLISTITEMWIDGET_H
#define USERLISTITEMWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "model/User.h"

class UserListItemWidget : public QWidget
{
    Q_OBJECT

public:
    explicit UserListItemWidget(User* user, QWidget *parent = nullptr);
    User* getUser() const;

signals:
    void deleteUser(unsigned int userId);
    void editUser(User* user);
    void showCharts(User* user);

private:
    QLabel* iconLabel;
    QLabel* idLabel;
    QLabel* nameLabel;
    QLabel* ageLabel;
    QPushButton* editButton;
    QPushButton* deleteButton;
    QPushButton* showChartsButton;
    User* user;

    void setupUI();


};

#endif // USERLISTITEMWIDGET_H

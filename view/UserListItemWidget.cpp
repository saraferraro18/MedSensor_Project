#include "UserListItemWidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

UserListItemWidget::UserListItemWidget(User* user, QWidget *parent)
    : QWidget(parent), user(user)
{
    setupUI();
}

void UserListItemWidget::setupUI()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    // Icon
    iconLabel = new QLabel(this);
    iconLabel->setPixmap(QPixmap(":/icons/user_icon.png").scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    mainLayout->addWidget(iconLabel);

    // User info
    QVBoxLayout* infoLayout = new QVBoxLayout();
    idLabel = new QLabel(QString("ID: %1").arg(user->getUserId()), this);
    nameLabel = new QLabel(QString("Name: %1").arg(QString::fromStdString(user->getName())), this);
    ageLabel = new QLabel(QString("Age: %1").arg(user->getAge()), this);
    infoLayout->addWidget(idLabel);
    infoLayout->addWidget(nameLabel);
    infoLayout->addWidget(ageLabel);
    mainLayout->addLayout(infoLayout);

    // Buttons
    QVBoxLayout* buttonLayout = new QVBoxLayout();
    editButton = new QPushButton("Edit", this);
    deleteButton = new QPushButton("Delete", this);
    showChartsButton = new QPushButton("Show Charts", this);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(showChartsButton);
    mainLayout->addLayout(buttonLayout);

    // Connect signals
    connect(editButton, &QPushButton::clicked, this, [this]() { emit editUser(user); });
    connect(deleteButton, &QPushButton::clicked, this, [this]() { emit deleteUser(user->getUserId()); });
    connect(showChartsButton, &QPushButton::clicked, this, [this]() { emit showCharts(user); });
}

User* UserListItemWidget::getUser() const { return user; }

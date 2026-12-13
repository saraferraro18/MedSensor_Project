#include "EditUserDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

EditUserDialog::EditUserDialog(User* user, QWidget* parent)
    : QDialog(parent), user(user)
{
    setWindowTitle("Edit User");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    nameEdit = new QLineEdit(QString::fromStdString(user->getName()), this);
    ageSpinBox = new QSpinBox(this);
    ageSpinBox->setRange(0, 150);
    ageSpinBox->setValue(user->getAge());

    mainLayout->addWidget(new QLabel("Name:"));
    mainLayout->addWidget(nameEdit);
    mainLayout->addWidget(new QLabel("Age:"));
    mainLayout->addWidget(ageSpinBox);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    okButton = new QPushButton("OK", this);
    cancelButton = new QPushButton("Cancel", this);

    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);

    mainLayout->addLayout(buttonLayout);

    connect(okButton, &QPushButton::clicked, this, &EditUserDialog::onAccept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void EditUserDialog::onAccept()
{
    std::string newName = nameEdit->text().toStdString();
    unsigned int newAge = ageSpinBox->value();
    emit userUpdated(user->getUserId(), newName, newAge);
    accept();
}

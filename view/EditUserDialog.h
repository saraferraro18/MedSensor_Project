#ifndef EDITUSERDIALOG_H
#define EDITUSERDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include "model/User.h"

class EditUserDialog : public QDialog
{
    Q_OBJECT

public:
    EditUserDialog(User* user, QWidget* parent = nullptr);

signals:
    void userUpdated(unsigned int userId, const std::string& newName, unsigned int newAge);

private slots:
    void onAccept();

private:
    User* user;
    QLineEdit* nameEdit;
    QSpinBox* ageSpinBox;
    QPushButton* okButton;
    QPushButton* cancelButton;
};
#endif

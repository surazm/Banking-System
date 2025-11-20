#ifndef CREATEACCOUNTDIALOG_H
#define CREATEACCOUNTDIALOG_H

#include <QDialog>
#include <QString>
#include "db.hpp"

namespace Ui {
class CreateAccountDialog;
}

class CreateAccountDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CreateAccountDialog(QWidget *parent = nullptr);
    ~CreateAccountDialog();

    // Did we successfully create an account?
    bool accountCreated() const { return m_created; }

    // After successful creation:
    QString createdUsername() const { return m_createdUsername; }
    QString createdAccountNumber() const { return m_createdAccountNumber; }

private slots:
    void tryCreateAccount(); // runs when OK is clicked

private:
    Ui::CreateAccountDialog *ui;

    bool m_created = false;
    QString m_createdUsername;
    QString m_createdAccountNumber;
};

#endif

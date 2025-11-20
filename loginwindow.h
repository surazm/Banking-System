#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QString>
#include "db.hpp"
#include "createaccountdialog.h"


namespace Ui {
class LoginWindow;
}

class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    // We'll expose which account successfully logged in
    bool loginSucceeded() const { return m_loggedIn; }
    DbAccount currentAccount() const { return m_account; }

private slots:
    void on_loginButton_clicked();
    void on_createButton_clicked();

private:
    Ui::LoginWindow *ui;
    bool m_loggedIn = false;
    DbAccount m_account;
};

#endif

/********************************************************************************
** Form generated from reading UI file 'loginwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWINDOW_H
#define UI_LOGINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_LoginWindow
{
public:
    QLabel *username;
    QLabel *pin;
    QPushButton *loginButton;
    QPushButton *createButton;
    QLabel *statusLabel;
    QLineEdit *usernameEdit;
    QLineEdit *pinEdit;
    QFrame *line;

    void setupUi(QDialog *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName("LoginWindow");
        LoginWindow->resize(400, 300);
        username = new QLabel(LoginWindow);
        username->setObjectName("username");
        username->setGeometry(QRect(11, 11, 381, 20));
        pin = new QLabel(LoginWindow);
        pin->setObjectName("pin");
        pin->setGeometry(QRect(10, 110, 381, 20));
        loginButton = new QPushButton(LoginWindow);
        loginButton->setObjectName("loginButton");
        loginButton->setGeometry(QRect(10, 194, 381, 29));
        createButton = new QPushButton(LoginWindow);
        createButton->setObjectName("createButton");
        createButton->setGeometry(QRect(10, 230, 381, 29));
        statusLabel = new QLabel(LoginWindow);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setGeometry(QRect(10, 270, 381, 20));
        usernameEdit = new QLineEdit(LoginWindow);
        usernameEdit->setObjectName("usernameEdit");
        usernameEdit->setGeometry(QRect(10, 40, 381, 31));
        pinEdit = new QLineEdit(LoginWindow);
        pinEdit->setObjectName("pinEdit");
        pinEdit->setGeometry(QRect(9, 136, 381, 31));
        pinEdit->setEchoMode(QLineEdit::EchoMode::Password);
        line = new QFrame(LoginWindow);
        line->setObjectName("line");
        line->setGeometry(QRect(10, 80, 381, 21));
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        retranslateUi(LoginWindow);

        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QDialog *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "Banking System", nullptr));
        username->setText(QCoreApplication::translate("LoginWindow", "Username:", nullptr));
        pin->setText(QCoreApplication::translate("LoginWindow", "Password:", nullptr));
        loginButton->setText(QCoreApplication::translate("LoginWindow", "Login", nullptr));
        createButton->setText(QCoreApplication::translate("LoginWindow", "Create Account", nullptr));
        statusLabel->setText(QString());
        usernameEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "Enter your username", nullptr));
        pinEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "Enter your pin", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWINDOW_H

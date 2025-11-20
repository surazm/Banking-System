/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLabel *accountNumberLabel;
    QLabel *cardFrame;
    QLabel *welcomeLabel;
    QLabel *titleLabel;
    QGridLayout *buttonPanel;
    QPushButton *moveButton;
    QPushButton *withdrawButton;
    QPushButton *updateInfoButton;
    QPushButton *depositButton;
    QPushButton *transferButton;
    QPushButton *historyButton;
    QPushButton *statementButton;
    QPushButton *closeAccountButton;
    QPushButton *logoutButton;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        accountNumberLabel = new QLabel(centralwidget);
        accountNumberLabel->setObjectName("accountNumberLabel");

        gridLayout->addWidget(accountNumberLabel, 2, 0, 1, 1);

        cardFrame = new QLabel(centralwidget);
        cardFrame->setObjectName("cardFrame");

        gridLayout->addWidget(cardFrame, 3, 0, 1, 1);

        welcomeLabel = new QLabel(centralwidget);
        welcomeLabel->setObjectName("welcomeLabel");

        gridLayout->addWidget(welcomeLabel, 1, 0, 1, 1);

        titleLabel = new QLabel(centralwidget);
        titleLabel->setObjectName("titleLabel");

        gridLayout->addWidget(titleLabel, 0, 0, 1, 1);

        buttonPanel = new QGridLayout();
        buttonPanel->setSpacing(12);
        buttonPanel->setObjectName("buttonPanel");
        buttonPanel->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        moveButton = new QPushButton(centralwidget);
        moveButton->setObjectName("moveButton");
        moveButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(moveButton, 4, 0, 1, 1);

        withdrawButton = new QPushButton(centralwidget);
        withdrawButton->setObjectName("withdrawButton");
        withdrawButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(withdrawButton, 1, 1, 1, 1);

        updateInfoButton = new QPushButton(centralwidget);
        updateInfoButton->setObjectName("updateInfoButton");
        updateInfoButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(updateInfoButton, 7, 0, 1, 1);

        depositButton = new QPushButton(centralwidget);
        depositButton->setObjectName("depositButton");
        depositButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(depositButton, 1, 0, 1, 1);

        transferButton = new QPushButton(centralwidget);
        transferButton->setObjectName("transferButton");
        transferButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(transferButton, 1, 2, 1, 1);

        historyButton = new QPushButton(centralwidget);
        historyButton->setObjectName("historyButton");
        historyButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(historyButton, 4, 1, 1, 1);

        statementButton = new QPushButton(centralwidget);
        statementButton->setObjectName("statementButton");
        statementButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(statementButton, 4, 2, 1, 1);

        closeAccountButton = new QPushButton(centralwidget);
        closeAccountButton->setObjectName("closeAccountButton");
        closeAccountButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(closeAccountButton, 7, 1, 1, 1);

        logoutButton = new QPushButton(centralwidget);
        logoutButton->setObjectName("logoutButton");
        logoutButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        buttonPanel->addWidget(logoutButton, 7, 2, 1, 1);


        gridLayout->addLayout(buttonPanel, 4, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        accountNumberLabel->setText(QCoreApplication::translate("MainWindow", "Account #: <acct>", nullptr));
        cardFrame->setText(QCoreApplication::translate("MainWindow", "Balance: $0.00", nullptr));
        welcomeLabel->setText(QCoreApplication::translate("MainWindow", "Welcome, <name>", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "Bank Dashboard", nullptr));
        moveButton->setText(QCoreApplication::translate("MainWindow", "Move Funds", nullptr));
        moveButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        withdrawButton->setText(QCoreApplication::translate("MainWindow", "Withdraw", nullptr));
        withdrawButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        updateInfoButton->setText(QCoreApplication::translate("MainWindow", "Update Info", nullptr));
        updateInfoButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        depositButton->setText(QCoreApplication::translate("MainWindow", "Deposit", nullptr));
        depositButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        transferButton->setText(QCoreApplication::translate("MainWindow", "Transfer", nullptr));
        transferButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        historyButton->setText(QCoreApplication::translate("MainWindow", "Transaction", nullptr));
        historyButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        statementButton->setText(QCoreApplication::translate("MainWindow", "Statement", nullptr));
        statementButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        closeAccountButton->setText(QCoreApplication::translate("MainWindow", "Close Account", nullptr));
        closeAccountButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "primary", nullptr)));
        logoutButton->setText(QCoreApplication::translate("MainWindow", "Logout", nullptr));
        logoutButton->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "logout", nullptr)));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

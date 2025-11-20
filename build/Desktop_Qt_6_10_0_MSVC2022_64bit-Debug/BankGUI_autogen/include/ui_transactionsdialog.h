/********************************************************************************
** Form generated from reading UI file 'transactionsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRANSACTIONSDIALOG_H
#define UI_TRANSACTIONSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_TransactionsDialog
{
public:
    QDialogButtonBox *buttonBox;
    QTableWidget *tableWidget;
    QPushButton *saveCsvButton;

    void setupUi(QDialog *TransactionsDialog)
    {
        if (TransactionsDialog->objectName().isEmpty())
            TransactionsDialog->setObjectName("TransactionsDialog");
        TransactionsDialog->resize(521, 300);
        buttonBox = new QDialogButtonBox(TransactionsDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(40, 240, 341, 32));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        tableWidget = new QTableWidget(TransactionsDialog);
        if (tableWidget->columnCount() < 4)
            tableWidget->setColumnCount(4);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setGeometry(QRect(10, 10, 501, 192));
        tableWidget->setShowGrid(true);
        tableWidget->setColumnCount(4);
        tableWidget->horizontalHeader()->setDefaultSectionSize(125);
        saveCsvButton = new QPushButton(TransactionsDialog);
        saveCsvButton->setObjectName("saveCsvButton");
        saveCsvButton->setGeometry(QRect(120, 240, 90, 29));

        retranslateUi(TransactionsDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, TransactionsDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, TransactionsDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(TransactionsDialog);
    } // setupUi

    void retranslateUi(QDialog *TransactionsDialog)
    {
        TransactionsDialog->setWindowTitle(QCoreApplication::translate("TransactionsDialog", "Dialog", nullptr));
        saveCsvButton->setText(QCoreApplication::translate("TransactionsDialog", "Download", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TransactionsDialog: public Ui_TransactionsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRANSACTIONSDIALOG_H

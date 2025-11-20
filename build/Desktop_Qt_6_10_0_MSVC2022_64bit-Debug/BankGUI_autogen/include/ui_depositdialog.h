/********************************************************************************
** Form generated from reading UI file 'depositdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEPOSITDIALOG_H
#define UI_DEPOSITDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>

QT_BEGIN_NAMESPACE

class Ui_DepositDialog
{
public:
    QDialogButtonBox *buttonBox;
    QLabel *label;
    QLineEdit *amountEdit;
    QComboBox *bucketCombo;

    void setupUi(QDialog *DepositDialog)
    {
        if (DepositDialog->objectName().isEmpty())
            DepositDialog->setObjectName("DepositDialog");
        DepositDialog->resize(400, 300);
        buttonBox = new QDialogButtonBox(DepositDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(10, 250, 281, 41));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        label = new QLabel(DepositDialog);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 70, 381, 31));
        amountEdit = new QLineEdit(DepositDialog);
        amountEdit->setObjectName("amountEdit");
        amountEdit->setGeometry(QRect(10, 110, 381, 31));
        bucketCombo = new QComboBox(DepositDialog);
        bucketCombo->addItem(QString());
        bucketCombo->addItem(QString());
        bucketCombo->setObjectName("bucketCombo");
        bucketCombo->setGeometry(QRect(10, 150, 151, 28));

        retranslateUi(DepositDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, DepositDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, DepositDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(DepositDialog);
    } // setupUi

    void retranslateUi(QDialog *DepositDialog)
    {
        DepositDialog->setWindowTitle(QCoreApplication::translate("DepositDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("DepositDialog", "Amount to Deposit ($): ", nullptr));
        amountEdit->setPlaceholderText(QCoreApplication::translate("DepositDialog", "e.g. 50.75", nullptr));
        bucketCombo->setItemText(0, QCoreApplication::translate("DepositDialog", "Chequing", nullptr));
        bucketCombo->setItemText(1, QCoreApplication::translate("DepositDialog", "Savings", nullptr));

    } // retranslateUi

};

namespace Ui {
    class DepositDialog: public Ui_DepositDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEPOSITDIALOG_H

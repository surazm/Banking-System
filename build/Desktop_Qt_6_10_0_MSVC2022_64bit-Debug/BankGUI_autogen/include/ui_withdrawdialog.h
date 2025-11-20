/********************************************************************************
** Form generated from reading UI file 'withdrawdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WITHDRAWDIALOG_H
#define UI_WITHDRAWDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>

QT_BEGIN_NAMESPACE

class Ui_WithdrawDialog
{
public:
    QDialogButtonBox *buttonBox;
    QLineEdit *amountEdit;
    QLabel *label;
    QComboBox *bucketCombo;

    void setupUi(QDialog *WithdrawDialog)
    {
        if (WithdrawDialog->objectName().isEmpty())
            WithdrawDialog->setObjectName("WithdrawDialog");
        WithdrawDialog->resize(400, 300);
        buttonBox = new QDialogButtonBox(WithdrawDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(120, 260, 167, 29));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        amountEdit = new QLineEdit(WithdrawDialog);
        amountEdit->setObjectName("amountEdit");
        amountEdit->setGeometry(QRect(10, 100, 381, 31));
        label = new QLabel(WithdrawDialog);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 60, 381, 31));
        bucketCombo = new QComboBox(WithdrawDialog);
        bucketCombo->addItem(QString());
        bucketCombo->addItem(QString());
        bucketCombo->setObjectName("bucketCombo");
        bucketCombo->setGeometry(QRect(10, 150, 121, 28));

        retranslateUi(WithdrawDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, WithdrawDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, WithdrawDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(WithdrawDialog);
    } // setupUi

    void retranslateUi(QDialog *WithdrawDialog)
    {
        WithdrawDialog->setWindowTitle(QCoreApplication::translate("WithdrawDialog", "Dialog", nullptr));
        amountEdit->setText(QString());
        amountEdit->setPlaceholderText(QCoreApplication::translate("WithdrawDialog", "e.g. 50.75", nullptr));
        label->setText(QCoreApplication::translate("WithdrawDialog", "Amount to Withdraw ($): ", nullptr));
        bucketCombo->setItemText(0, QCoreApplication::translate("WithdrawDialog", "Chequing", nullptr));
        bucketCombo->setItemText(1, QCoreApplication::translate("WithdrawDialog", "Savings", nullptr));

    } // retranslateUi

};

namespace Ui {
    class WithdrawDialog: public Ui_WithdrawDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WITHDRAWDIALOG_H

/********************************************************************************
** Form generated from reading UI file 'transferdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRANSFERDIALOG_H
#define UI_TRANSFERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_TransferDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLineEdit *destAccountEdit;
    QComboBox *fromBucketCombo;
    QFrame *line;
    QLabel *label_2;
    QLineEdit *amountEdit;
    QComboBox *toBucketCombo;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *TransferDialog)
    {
        if (TransferDialog->objectName().isEmpty())
            TransferDialog->setObjectName("TransferDialog");
        TransferDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(TransferDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(TransferDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        destAccountEdit = new QLineEdit(TransferDialog);
        destAccountEdit->setObjectName("destAccountEdit");

        verticalLayout->addWidget(destAccountEdit);

        fromBucketCombo = new QComboBox(TransferDialog);
        fromBucketCombo->addItem(QString());
        fromBucketCombo->addItem(QString());
        fromBucketCombo->setObjectName("fromBucketCombo");

        verticalLayout->addWidget(fromBucketCombo);

        line = new QFrame(TransferDialog);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout->addWidget(line);

        label_2 = new QLabel(TransferDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        amountEdit = new QLineEdit(TransferDialog);
        amountEdit->setObjectName("amountEdit");

        verticalLayout->addWidget(amountEdit);

        toBucketCombo = new QComboBox(TransferDialog);
        toBucketCombo->addItem(QString());
        toBucketCombo->addItem(QString());
        toBucketCombo->setObjectName("toBucketCombo");

        verticalLayout->addWidget(toBucketCombo);

        buttonBox = new QDialogButtonBox(TransferDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(TransferDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, TransferDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, TransferDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(TransferDialog);
    } // setupUi

    void retranslateUi(QDialog *TransferDialog)
    {
        TransferDialog->setWindowTitle(QCoreApplication::translate("TransferDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("TransferDialog", "Account to transfer to:", nullptr));
        destAccountEdit->setPlaceholderText(QCoreApplication::translate("TransferDialog", "e.g. 1xxxxxxx", nullptr));
        fromBucketCombo->setItemText(0, QCoreApplication::translate("TransferDialog", "Chequing", nullptr));
        fromBucketCombo->setItemText(1, QCoreApplication::translate("TransferDialog", "Savings", nullptr));

        label_2->setText(QCoreApplication::translate("TransferDialog", "Amount to transfer:", nullptr));
        amountEdit->setPlaceholderText(QCoreApplication::translate("TransferDialog", "e.g. 50.75", nullptr));
        toBucketCombo->setItemText(0, QCoreApplication::translate("TransferDialog", "Chequing", nullptr));
        toBucketCombo->setItemText(1, QCoreApplication::translate("TransferDialog", "Savings", nullptr));

    } // retranslateUi

};

namespace Ui {
    class TransferDialog: public Ui_TransferDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRANSFERDIALOG_H

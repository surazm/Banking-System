/********************************************************************************
** Form generated from reading UI file 'movefundsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MOVEFUNDSDIALOG_H
#define UI_MOVEFUNDSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_MoveFundsDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QComboBox *fromBucketCombo;
    QLabel *label_2;
    QComboBox *toBucketCombo;
    QLabel *label_3;
    QLineEdit *amountEdit;
    QLabel *statusLabel;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *MoveFundsDialog)
    {
        if (MoveFundsDialog->objectName().isEmpty())
            MoveFundsDialog->setObjectName("MoveFundsDialog");
        MoveFundsDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(MoveFundsDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(MoveFundsDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        fromBucketCombo = new QComboBox(MoveFundsDialog);
        fromBucketCombo->setObjectName("fromBucketCombo");

        verticalLayout->addWidget(fromBucketCombo);

        label_2 = new QLabel(MoveFundsDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        toBucketCombo = new QComboBox(MoveFundsDialog);
        toBucketCombo->setObjectName("toBucketCombo");

        verticalLayout->addWidget(toBucketCombo);

        label_3 = new QLabel(MoveFundsDialog);
        label_3->setObjectName("label_3");

        verticalLayout->addWidget(label_3);

        amountEdit = new QLineEdit(MoveFundsDialog);
        amountEdit->setObjectName("amountEdit");

        verticalLayout->addWidget(amountEdit);

        statusLabel = new QLabel(MoveFundsDialog);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setWordWrap(true);

        verticalLayout->addWidget(statusLabel);

        buttonBox = new QDialogButtonBox(MoveFundsDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(MoveFundsDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, MoveFundsDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, MoveFundsDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(MoveFundsDialog);
    } // setupUi

    void retranslateUi(QDialog *MoveFundsDialog)
    {
        MoveFundsDialog->setWindowTitle(QCoreApplication::translate("MoveFundsDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("MoveFundsDialog", "From:", nullptr));
        label_2->setText(QCoreApplication::translate("MoveFundsDialog", "To:", nullptr));
        label_3->setText(QCoreApplication::translate("MoveFundsDialog", "Amount:", nullptr));
        amountEdit->setPlaceholderText(QCoreApplication::translate("MoveFundsDialog", "e.g. 50.75", nullptr));
        statusLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MoveFundsDialog: public Ui_MoveFundsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MOVEFUNDSDIALOG_H

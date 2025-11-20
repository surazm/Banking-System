/********************************************************************************
** Form generated from reading UI file 'updateinfodialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_UPDATEINFODIALOG_H
#define UI_UPDATEINFODIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_UpdateInfoDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLineEdit *nameEdit;
    QFrame *line;
    QLabel *label_2;
    QLineEdit *pinEdit;
    QFrame *line_2;
    QPushButton *disable2faButton;
    QPushButton *enable2faButton;
    QPushButton *showQrButton;
    QLabel *twofaStatusLabel;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *UpdateInfoDialog)
    {
        if (UpdateInfoDialog->objectName().isEmpty())
            UpdateInfoDialog->setObjectName("UpdateInfoDialog");
        UpdateInfoDialog->resize(400, 330);
        verticalLayout = new QVBoxLayout(UpdateInfoDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(UpdateInfoDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        nameEdit = new QLineEdit(UpdateInfoDialog);
        nameEdit->setObjectName("nameEdit");

        verticalLayout->addWidget(nameEdit);

        line = new QFrame(UpdateInfoDialog);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout->addWidget(line);

        label_2 = new QLabel(UpdateInfoDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        pinEdit = new QLineEdit(UpdateInfoDialog);
        pinEdit->setObjectName("pinEdit");
        pinEdit->setEchoMode(QLineEdit::EchoMode::Password);

        verticalLayout->addWidget(pinEdit);

        line_2 = new QFrame(UpdateInfoDialog);
        line_2->setObjectName("line_2");
        line_2->setFrameShape(QFrame::Shape::HLine);
        line_2->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout->addWidget(line_2);

        disable2faButton = new QPushButton(UpdateInfoDialog);
        disable2faButton->setObjectName("disable2faButton");

        verticalLayout->addWidget(disable2faButton);

        enable2faButton = new QPushButton(UpdateInfoDialog);
        enable2faButton->setObjectName("enable2faButton");

        verticalLayout->addWidget(enable2faButton);

        showQrButton = new QPushButton(UpdateInfoDialog);
        showQrButton->setObjectName("showQrButton");

        verticalLayout->addWidget(showQrButton);

        twofaStatusLabel = new QLabel(UpdateInfoDialog);
        twofaStatusLabel->setObjectName("twofaStatusLabel");

        verticalLayout->addWidget(twofaStatusLabel);

        buttonBox = new QDialogButtonBox(UpdateInfoDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(UpdateInfoDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, UpdateInfoDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, UpdateInfoDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(UpdateInfoDialog);
    } // setupUi

    void retranslateUi(QDialog *UpdateInfoDialog)
    {
        UpdateInfoDialog->setWindowTitle(QCoreApplication::translate("UpdateInfoDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("UpdateInfoDialog", "New Display Name:", nullptr));
        nameEdit->setPlaceholderText(QCoreApplication::translate("UpdateInfoDialog", "Leave blank to keep current", nullptr));
        label_2->setText(QCoreApplication::translate("UpdateInfoDialog", "New Password:", nullptr));
        pinEdit->setPlaceholderText(QCoreApplication::translate("UpdateInfoDialog", "Leave blank to keep current", nullptr));
        disable2faButton->setText(QCoreApplication::translate("UpdateInfoDialog", "Disable 2FA", nullptr));
        enable2faButton->setText(QCoreApplication::translate("UpdateInfoDialog", "Enable 2FA", nullptr));
        showQrButton->setText(QCoreApplication::translate("UpdateInfoDialog", "Show QR For 2FA", nullptr));
        twofaStatusLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class UpdateInfoDialog: public Ui_UpdateInfoDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_UPDATEINFODIALOG_H

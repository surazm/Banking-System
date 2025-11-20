/********************************************************************************
** Form generated from reading UI file 'createaccountdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CREATEACCOUNTDIALOG_H
#define UI_CREATEACCOUNTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_CreateAccountDialog
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *card;
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QLabel *label;
    QLineEdit *usernameEdit;
    QFrame *line;
    QLabel *label_2;
    QLineEdit *nameEdit;
    QFrame *line_2;
    QLabel *label_3;
    QLineEdit *pinEdit;
    QLabel *statusLabel;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *CreateAccountDialog)
    {
        if (CreateAccountDialog->objectName().isEmpty())
            CreateAccountDialog->setObjectName("CreateAccountDialog");
        CreateAccountDialog->resize(400, 324);
        verticalLayout = new QVBoxLayout(CreateAccountDialog);
        verticalLayout->setObjectName("verticalLayout");
        card = new QFrame(CreateAccountDialog);
        card->setObjectName("card");
        card->setFrameShape(QFrame::Shape::NoFrame);
        card->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_2 = new QVBoxLayout(card);
        verticalLayout_2->setObjectName("verticalLayout_2");
        titleLabel = new QLabel(card);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setProperty("h1", QVariant(true));

        verticalLayout_2->addWidget(titleLabel);

        label = new QLabel(card);
        label->setObjectName("label");

        verticalLayout_2->addWidget(label);

        usernameEdit = new QLineEdit(card);
        usernameEdit->setObjectName("usernameEdit");

        verticalLayout_2->addWidget(usernameEdit);

        line = new QFrame(card);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout_2->addWidget(line);

        label_2 = new QLabel(card);
        label_2->setObjectName("label_2");

        verticalLayout_2->addWidget(label_2);

        nameEdit = new QLineEdit(card);
        nameEdit->setObjectName("nameEdit");

        verticalLayout_2->addWidget(nameEdit);

        line_2 = new QFrame(card);
        line_2->setObjectName("line_2");
        line_2->setFrameShape(QFrame::Shape::HLine);
        line_2->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout_2->addWidget(line_2);

        label_3 = new QLabel(card);
        label_3->setObjectName("label_3");

        verticalLayout_2->addWidget(label_3);

        pinEdit = new QLineEdit(card);
        pinEdit->setObjectName("pinEdit");
        pinEdit->setEchoMode(QLineEdit::EchoMode::Password);

        verticalLayout_2->addWidget(pinEdit);

        statusLabel = new QLabel(card);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setWordWrap(true);

        verticalLayout_2->addWidget(statusLabel);

        buttonBox = new QDialogButtonBox(card);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);

        verticalLayout_2->addWidget(buttonBox);


        verticalLayout->addWidget(card);


        retranslateUi(CreateAccountDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, CreateAccountDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(CreateAccountDialog);
    } // setupUi

    void retranslateUi(QDialog *CreateAccountDialog)
    {
        CreateAccountDialog->setWindowTitle(QCoreApplication::translate("CreateAccountDialog", "Dialog", nullptr));
        titleLabel->setText(QCoreApplication::translate("CreateAccountDialog", "Create Account", nullptr));
        label->setText(QCoreApplication::translate("CreateAccountDialog", "Username:", nullptr));
        usernameEdit->setPlaceholderText(QCoreApplication::translate("CreateAccountDialog", "Enter a username", nullptr));
        label_2->setText(QCoreApplication::translate("CreateAccountDialog", "Full Name:", nullptr));
        nameEdit->setPlaceholderText(QCoreApplication::translate("CreateAccountDialog", "You display name", nullptr));
        label_3->setText(QCoreApplication::translate("CreateAccountDialog", "Password:", nullptr));
        pinEdit->setPlaceholderText(QCoreApplication::translate("CreateAccountDialog", "Password(inlude num, uppercase, lowercase alph)", nullptr));
        statusLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CreateAccountDialog: public Ui_CreateAccountDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CREATEACCOUNTDIALOG_H

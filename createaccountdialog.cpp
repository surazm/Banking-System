#include "createaccountdialog.h"
#include "ui_createaccountdialog.h"
#include "validators.hpp"

#include <QDialogButtonBox>

CreateAccountDialog::CreateAccountDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CreateAccountDialog)
{
    ui->setupUi(this);
    setWindowTitle("Create New Account");

    // Clear fields and status
    ui->usernameEdit->setText("");
    ui->nameEdit->setText("");
    ui->pinEdit->setText("");
    ui->statusLabel->setText("");
    ui->usernameEdit->setFocus();

    // Connect the dialog buttons:
    // buttonBox->accepted means OK
    // buttonBox->rejected means Cancel
    connect(ui->buttonBox, &QDialogButtonBox::accepted,
            this, &CreateAccountDialog::tryCreateAccount);
    connect(ui->buttonBox, &QDialogButtonBox::rejected,
            this, &CreateAccountDialog::reject);
}

CreateAccountDialog::~CreateAccountDialog()
{
    delete ui;
}

void CreateAccountDialog::tryCreateAccount()
{
    QString uname = ui->usernameEdit->text().trimmed();
    QString fname = ui->nameEdit->text().trimmed();
    QString pin   = ui->pinEdit->text().trimmed();

    if (uname.isEmpty() || fname.isEmpty() || pin.isEmpty()) {
        ui->statusLabel->setText("All fields are required.");
        return; // keep dialog open
    }

    if (db_usernameExists(uname.toStdString())) {
        ui->statusLabel->setText("Username already exists. Please choose another.");
        return;
    }

    const std::string pass = ui->pinEdit->text().trimmed().toStdString();
    if (!isStrongPassword(pass)) {
        ui->statusLabel->setText("Password must be ≥ 5 chars and include uppercase, lowercase, and a digit.");
        return;
    }

    // Call DB helper
    std::string newAcctNum;
    bool ok = db_createAccount(
        uname.toStdString(),
        fname.toStdString(),
        pin.toStdString(),
        newAcctNum
        );

    if (!ok) {
        // Could be duplicate username or INSERT failure
        ui->statusLabel->setText("Unable to create account. Try a different username.");
        return;
    }

    // Success
    m_created = true;
    m_createdUsername = uname;
    m_createdAccountNumber = QString::fromStdString(newAcctNum);


    accept();
}

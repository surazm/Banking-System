#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "totp.hpp"        // for totp_verify_now
#include <QInputDialog>    // for one-line code prompt
#include <QLineEdit>       // for password echo mode


#include <QMessageBox>

// If not already included elsewhere:
#include "db.hpp"
#include "createaccountdialog.h"

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    // Optional: make sure the password field is masked
    // (Works even if the objectName is still pinEdit)
    ui->pinEdit->setEchoMode(QLineEdit::Password);

    // Optional: nicer UX
    ui->usernameEdit->setPlaceholderText("Username");
    ui->pinEdit->setPlaceholderText("Password");

    // clear status label
    ui->statusLabel->setText("");
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_loginButton_clicked()
{
    // Grab username/password from the fields
    const QString username = ui->usernameEdit->text().trimmed();
    const QString password = ui->pinEdit->text().trimmed();  // now truly password

    if (username.isEmpty() || password.isEmpty()) {
        ui->statusLabel->setText("Please enter username and password.");
        return;
    }

    // Fetch account by username
    DbAccount acct;
    const bool found = db_getAccountByUsername(username.toStdString(), acct);
    if (!found) {
        ui->statusLabel->setText("Invalid username or password.");
        return;
    }

    // Compare against the password column (not PIN)
    if (password.toStdString() != acct.password) {
        ui->statusLabel->setText("Invalid username or password.");
        return;
    }

    // Success!
    m_loggedIn = true;
    m_account  = acct;

    // check for closed account
    if (acct.is_closed) {
        ui->statusLabel->setText("This account is closed.");
        return;
    }


    // If 2FA is enabled, ask for the 6-digit TOTP code
    if (acct.totp_enabled) {
        bool ok = false;
        QString code = QInputDialog::getText(
            this,
            "Two-Step Verification",
            "Enter 6-digit code:",
            QLineEdit::Password,      // mask input
            "",                        // default
            &ok
            );
        if (!ok) {
            // user cancelled the dialog
            return;
        }

        const QString trimmed = code.trimmed();
        if (trimmed.size() != 6 || !std::all_of(trimmed.begin(), trimmed.end(),
                                                [](QChar ch){ return ch.isDigit(); })) {
            ui->statusLabel->setText("Invalid 2FA code. Must be 6 digits.");
            return;
        }

        if (!totp_verify_now(acct.totp_secret, trimmed.toStdString())) {
            ui->statusLabel->setText("Incorrect 2FA code.");
            return;
        }
    }


    accept(); // close the login dialog with success
}

void LoginWindow::on_createButton_clicked()
{
    // Open the create-account dialog
    CreateAccountDialog dlg(this);
    const int result = dlg.exec();

    if (result != QDialog::Accepted || !dlg.accountCreated()) {
        // User canceled, or creation failed and they closed the dialog anyway.
        return;
    }

    // Success
    const QString newUser    = dlg.createdUsername();
    const QString newAcctNum = dlg.createdAccountNumber();

    // Tell the user their new account number (optional but helpful)
    QMessageBox::information(
        this,
        "Account Created",
        QString(
            "Your account has been created.\n"
            "Account #: %1\n"
            "You can now log in using your username and password."
            ).arg(newAcctNum)
        );

    // Pre-fill the username field in the login screen so they don't
    // have to type it again.
    ui->usernameEdit->setText(newUser);

    // Do NOT autofill the password for security.
    ui->pinEdit->setText("");

    // Clear any old status message
    ui->statusLabel->setText("");
}

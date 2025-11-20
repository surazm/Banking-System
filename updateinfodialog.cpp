#include "updateinfodialog.h"
#include "ui_updateinfodialog.h"
#include "totp.hpp"
#include "db.hpp"
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>


UpdateInfoDialog::UpdateInfoDialog(const DbAccount& acct, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UpdateInfoDialog)
    , m_account(acct)
{
    ui->setupUi(this);
    // 2FA buttons
    connect(ui->enable2faButton,  &QPushButton::clicked, this, &UpdateInfoDialog::onEnable2fa);
    connect(ui->disable2faButton, &QPushButton::clicked, this, &UpdateInfoDialog::onDisable2fa);
    if (ui->twofaStatusLabel) {
        ui->twofaStatusLabel->setText(m_account.totp_enabled ? "2FA is currently ENABLED"
                                                             : "2FA is currently DISABLED");
    }

    setWindowTitle("Update Account Info");

    ui->nameEdit->setText("");
    ui->pinEdit->setText("");

    ui->nameEdit->setFocus();
}

UpdateInfoDialog::~UpdateInfoDialog()
{
    delete ui;
}

QString UpdateInfoDialog::newNameText() const
{
    return ui->nameEdit->text().trimmed();
}

QString UpdateInfoDialog::newPinText() const
{
    return ui->pinEdit->text().trimmed();
}

void UpdateInfoDialog::onEnable2fa()
{
    // Generate a new Base32 secret
    const std::string secret = totp_generate_base32_secret(20);

    // Persist to DB
    if (!db_setTotp(m_account.account_number, secret, /*enabled*/true)) {
        if (ui->twofaStatusLabel) ui->twofaStatusLabel->setText("Failed to enable 2FA.");
        QMessageBox::warning(this, "2FA", "Failed to enable 2FA.");
        return;
    }

    // Update our cached struct so UI reflects current state
    m_account.totp_enabled = 1;
    m_account.totp_secret  = secret;

    // Show secret + otpauth URI for manual app entry
    const QString qSecret  = QString::fromStdString(secret);
    const QString issuer   = "BankGUI";
    const QString username = QString::fromStdString(m_account.username);
    const QString otpauth  =
        QString("otpauth://totp/%1:%2?secret=%3&issuer=%1&digits=6&period=30")
            .arg(issuer, username, qSecret);

    if (ui->twofaStatusLabel) ui->twofaStatusLabel->setText("2FA enabled.");
    QMessageBox::information(
        this, "2FA Enabled",
        "Two-step verification is now ON.\n\n"
        "Secret (Base32): " + qSecret + "\n\n"
                        "Add this secret to your Authenticator app (manual entry).\n"
                        "Advanced users (URI):\n" + otpauth
        );
}

void UpdateInfoDialog::onDisable2fa()
{
    if (!db_setTotp(m_account.account_number, /*secret*/"", /*enabled*/false)) {
        if (ui->twofaStatusLabel) ui->twofaStatusLabel->setText("Failed to disable 2FA.");
        QMessageBox::warning(this, "2FA", "Failed to disable 2FA.");
        return;
    }

    m_account.totp_enabled = 0;
    m_account.totp_secret.clear();

    if (ui->twofaStatusLabel) ui->twofaStatusLabel->setText("2FA disabled.");
    QMessageBox::information(this, "2FA Disabled", "Two-step verification is now OFF.");
}


// tiny URL-encode
static std::string urlEncode(const std::string& s) {
    static const char* hex = "0123456789ABCDEF";
    std::string out; out.reserve(s.size() * 3);
    for (unsigned char c : s) {
        if ((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||
            c=='-'||c=='_'||c=='.'||c=='~') {
            out.push_back(char(c));
        } else {
            out.push_back('%');
            out.push_back(hex[(c>>4)&0xF]);
            out.push_back(hex[c&0xF]);
        }
    }
    return out;
}

void UpdateInfoDialog::on_showQrButton_clicked()
{
    // must already be enabled and have a secret
    if (!m_account.totp_enabled || m_account.totp_secret.empty()) {
        QMessageBox::information(this, "2FA not enabled",
                                 "Enable 2FA first to generate a key for google auth.");
        return;
    }

    const std::string issuer   = "BankGUI";
    const std::string account  = m_account.username;   // or email/display name
    const std::string label    = issuer + ":" + account;

    // Build otpauth URL (Google Authenticator standard)
    const std::string otpauth =
        "otpauth://totp/" + urlEncode(label) +
        "?secret=" + m_account.totp_secret +
        "&issuer=" + urlEncode(issuer) +
        "&algorithm=SHA1&digits=6&period=30";

    // Easiest QR: open in browser (requires internet)
    const std::string qrUrl =
        "https://api.qrserver.com/v1/create-qr-code/?size=280x280&data=" + urlEncode(otpauth);

    QDesktopServices::openUrl(QUrl(QString::fromStdString(qrUrl)));
}

#ifndef UPDATEINFODIALOG_H
#define UPDATEINFODIALOG_H

#include <QDialog>
#include <QString>
#include "db.hpp"
#include "validators.hpp"
#include "ui_updateinfodialog.h"


namespace Ui {
class UpdateInfoDialog;
}

class UpdateInfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UpdateInfoDialog(const DbAccount& acct, QWidget *parent = nullptr);
    ~UpdateInfoDialog();

    QString newNameText() const;
    QString newPinText() const;

private slots:
    void onEnable2fa();
    void onDisable2fa();
    void on_showQrButton_clicked();


private:
    Ui::UpdateInfoDialog *ui;
    DbAccount m_account;
};

#endif

#pragma once
#include <QDialog>
#include "db.hpp"  // for DbAccount or just to use db_moveBetweenBuckets

namespace Ui { class MoveFundsDialog; }

class MoveFundsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit MoveFundsDialog(const DbAccount& acct, QWidget *parent = nullptr);
    ~MoveFundsDialog();

private slots:
    void onAccepted();   // handle OK
    void onRejected();   // handle Cancel

private:
    bool parseAmountToCents(const QString& text, long long& outCents) const;

private:
    Ui::MoveFundsDialog *ui;
    DbAccount m_account;   // current user’s account
};

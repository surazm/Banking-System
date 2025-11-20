#include <QApplication>
#include <QMessageBox>
#include <QFont>
#include <QFile>

#include "db.hpp"
#include "loginwindow.h"
#include "mainwindow.h"

static void applyGlobalStyle()
{
    // Base font
    QFont f("Segoe UI", 10);         // or "Inter", "SF Pro", etc. if you have it
    QApplication::setFont(f);

    // App-wide stylesheet (QSS)
    qApp->setStyleSheet(R"qss(
        QWidget {
            color: #E6ECF1;
            font-family: "Segoe UI";
        }

        /* Background gradient for the central area */
        #centralwidget {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0  #0c1420,
                stop:0.6 #111b2a,
                stop:1  #0e1623
            );
        }

        /* Make group/frames card-like later */
        QFrame#cardFrame {
            background: #142233;
            border-radius: 16px;
            border: 1px solid rgba(255,255,255,0.06);
        }

        /* Big page title */
        QLabel#titleLabel {
            color: #cfe1ff;
            font-size: 32px;
            font-weight: 700;
            letter-spacing: 0.5px;
        }

        /* Subtitle (welcome text) */
        QLabel#welcomeLabel {
            font-size: 20px;
            color: #d7e3f7;
        }

        /* --- Buttons --- */
        QPushButton[role="primary"] {
            background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                                        stop:0  #2b62d6,
                                        stop:1  #1f4fb9);
            border: none;
            border-radius: 12px;
            padding: 12px 18px;
            font-size: 16px;
            font-weight: 600;
            color: #eaf2ff;
        }
        QPushButton[role="primary"]:hover  { filter: brightness(1.06); }
        QPushButton[role="primary"]:pressed{ background: #1b44a3; }

        /* Logout variant (optional) */
        QPushButton[role="logout"] {
            background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                                        stop:0  #284a8e,
                                        stop:1  #1e3873);
            border: none;
            border-radius: 12px;
            padding: 12px 18px;
            font-size: 16px;
            font-weight: 700;
            color: #eaf2ff;
        }
        QPushButton[role="logout"]:hover  { filter: brightness(1.06); }
        QPushButton[role="logout"]:pressed{ background:#1a2f62; }


        /* balance “card” padding/typography */
        QFrame#cardFrame {
            background: #0f2238;
            border-radius: 18px;
            border: 1px solid rgba(255,255,255,0.06);
        }
        QLabel#accountNumberLabel { color:#9fb7d9; font-weight:600; }
        QLabel#sectionLabel { color:#cfe1ff; font-size:18px; font-weight:700; }
        QLabel#bigMoney {
            font-size: 36px;
            font-weight: 800;
            letter-spacing: 0.3px;
        }

    )qss");
}


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    applyGlobalStyle();
    QFile f(":/style/app.qss");
    if (f.open(QFile::ReadOnly|QFile::Text)) {
        app.setStyleSheet(QString::fromUtf8(f.readAll()));
    }

    // connect to DB at startup
    bool ok = db_init(
        "127.0.0.1",
        "bankapp",
        "1574munna",
        "bankdb",
        3306
        );

    if (!ok) {
        QMessageBox::critical(
            nullptr,
            "Database Error",
            "Could not connect to database.\nThe app will close."
            );
        return 1;
    }

    while (true) {
        // Show login dialog
        LoginWindow loginDlg;
        int loginResult = loginDlg.exec();

        if (loginResult != QDialog::Accepted || !loginDlg.loginSucceeded()) {
            // user canceled or login failed → end the program
            break;
        }

        // we got a logged-in account
        DbAccount acct = loginDlg.currentAccount();

        // Show dashboard window
        MainWindow w(acct);


        bool userLoggedOut = false;

        QObject::connect(&w, &MainWindow::logoutRequested, [&]() {
            // this runs when Logout is clicked
            userLoggedOut = true;
        });

        // show the dashboard
        w.show();

        // run the UI while dashboard is open
        app.exec();

        if (!userLoggedOut) {
            break;
        }
    }
    // shutdown
    db_close();
    return 0;
}

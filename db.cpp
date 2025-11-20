#include "db.hpp"
#include <mysql.h>
#include <iostream>
#include <sstream>
#include <cinttypes> // for printing 64-bit

using namespace std;

static MYSQL* g_conn = nullptr;

// Generates the next account number as a string automatically
// Strategy: find MAX(account_number)+1. If no accounts yet, start e.g. "10000001".
static bool generate_new_account_number(std::string& outAccNum) {
    if (!g_conn) return false;

    const char* sql = "SELECT account_number FROM accounts ORDER BY account_number DESC LIMIT 1";

    if (mysql_query(g_conn, sql) != 0) {
        cerr << "[DB] generate_new_account_number query error: "
            << mysql_error(g_conn) << "\n";
        return false;
    }

    MYSQL_RES* res = mysql_store_result(g_conn);
    if (!res) {
        cerr << "[DB] generate_new_account_number store_result error: "
            << mysql_error(g_conn) << "\n";
        return false;
    }

    MYSQL_ROW row = mysql_fetch_row(res);

    if (!row) {
        // no accounts in table yet -> start with first number
        outAccNum = "10000001";
        mysql_free_result(res);
        return true;
    }

    // We assume account_number is numeric-ish as string.
    std::string last = row[0] ? row[0] : "10000000";
    mysql_free_result(res);

    long long lastNum = 0;
    try {
        lastNum = stoll(last);
    }
    catch (...) {
        lastNum = 10000000;
    }

    long long nextNum = lastNum + 1;
    outAccNum = to_string(nextNum);
    return true;
}

// Helper: run a query that doesn't return rows (INSERT, UPDATE, etc.)
// returns true on success
static bool exec_noresult(const string& sql) {
    if (!g_conn) return false;
    if (mysql_query(g_conn, sql.c_str()) != 0) {
        cerr << "[DB] exec_noresult error: " << mysql_error(g_conn) << "\n";
        return false;
    }
    return true;
}

// Helper: escape a string for safety in SQL
// We'll use mysql_real_escape_string to avoid breaking queries with quotes.
static string escape_sql(const string& in) {
    if (!g_conn) return "";
    string out;
    out.resize(in.size() * 2 + 1);
    unsigned long len = mysql_real_escape_string(
        g_conn,
        &out[0],
        in.c_str(),
        (unsigned long)in.size()
    );
    out.resize(len);
    return out;
}

// Helper: check for closed accounts
static bool is_account_closed(const std::string& acc) {
    DbAccount a;
    if (!db_getAccount(acc, a)) return true;   // if we can’t load it, treat as closed
    return a.is_closed != 0;
}

// db_init / db_close
bool db_init(const string& host,
    const string& user,
    const string& pass,
    const string& dbname,
    unsigned int port)
{
    if (g_conn) {
        return true;
    }

    g_conn = mysql_init(nullptr);
    if (!g_conn) {
        cerr << "[DB] mysql_init failed\n";
        return false;
    }


    if (!mysql_real_connect(
        g_conn,
        host.c_str(),
        user.c_str(),
        pass.c_str(),
        dbname.c_str(),
        port,
        nullptr,
        0
    ))
    {
        cerr << "[DB] connect error: " << mysql_error(g_conn) << "\n";
        mysql_close(g_conn);
        g_conn = nullptr;
        return false;
    }

    return true;
}

void db_close() {
    if (g_conn) {
        mysql_close(g_conn);
        g_conn = nullptr;
    }
}

// db_createAccount
bool db_createAccount(const std::string& username,
                      const std::string& holderName,
                      const std::string& pin,              // treat as password input
                      std::string& newAccountNumber)
{
    if (!g_conn) return false;

    // 1) Generate new unique account number
    if (!generate_new_account_number(newAccountNumber)) {
        std::cerr << "[DB] could not generate new account number.\n";
        return false;
    }

    // 2) Escape inputs
    std::string accEsc  = escape_sql(newAccountNumber);
    std::string userEsc = escape_sql(username);
    std::string nameEsc = escape_sql(holderName);
    std::string passEsc = escape_sql(pin);

    // 3) INSERT row — columns and values count MUST match 1:1.
    //    Here we keep legacy `pin` and also set the new `password` column.
    std::ostringstream sql;
    sql << "INSERT INTO `accounts` "
           "(`account_number`,`username`,`holder_name`,`pin`,`balance_cents`,`created_at`,`password`) "
           "VALUES ('" << accEsc  << "',"
        << "'" << userEsc << "',"
        << "'" << nameEsc << "',"
        << "'" << passEsc << "',"
        <<        0       << ","
        << "NOW(),"
        << "'" << passEsc << "')";

    if (!exec_noresult(sql.str())) {
        std::cerr << "[DB] exec_noresult error on INSERT.\nSQL: " << sql.str() << "\n";
        return false;
    }
    return true;
}


// db_getAccount
bool db_getAccount(const std::string& accountNumber, DbAccount& out) {
    if (!g_conn) return false;
    std::string accEsc = escape_sql(accountNumber);

    std::ostringstream q;
    q << "SELECT account_number, username, holder_name, password, "
         "checking_balance_cents, savings_balance_cents, "
         "DATE_FORMAT(created_at,'%Y-%m-%d %H:%i:%s') AS created_fmt, "
         "totp_enabled, totp_secret, is_closed, "
         "DATE_FORMAT(closed_at,'%Y-%m-%d %H:%i:%s') AS closed_fmt "
         "FROM accounts WHERE account_number='" << accEsc << "' LIMIT 1";

    if (mysql_query(g_conn, q.str().c_str()) != 0) return false;
    MYSQL_RES* res = mysql_store_result(g_conn);
    if (!res) return false;

    MYSQL_ROW r = mysql_fetch_row(res);
    if (!r) { mysql_free_result(res); return false; }

    out.account_number          = r[0] ? r[0] : "";
    out.username                = r[1] ? r[1] : "";
    out.holder_name             = r[2] ? r[2] : "";
    out.password                = r[3] ? r[3] : "";
    out.checking_balance_cents  = r[4] ? std::strtoll(r[4], nullptr, 10) : 0;
    out.savings_balance_cents   = r[5] ? std::strtoll(r[5], nullptr, 10) : 0;
    out.created_at              = r[6] ? r[6] : "";                 // created_fmt
    out.totp_enabled            = r[7] ? std::atoi(r[7]) : 0;       // 0/1
    out.totp_secret             = r[8] ? r[8] : "";                 // base32
    out.is_closed               = r[9] ? std::atoi(r[9]) : 0;
    out.closed_at               = r[10] ? r[10] : "";
    mysql_free_result(res);
    return true;
}



// db_getAccountByUsername
bool db_getAccountByUsername(const std::string& username, DbAccount& out) {
    if (!g_conn) return false;
    std::string userEsc = escape_sql(username);

    std::ostringstream q;
    q << "SELECT account_number, username, holder_name, password, "
         "checking_balance_cents, savings_balance_cents, "
         "DATE_FORMAT(created_at,'%Y-%m-%d %H:%i:%s') AS created_fmt, "
         "totp_enabled, totp_secret, is_closed, "
         "DATE_FORMAT(closed_at,'%Y-%m-%d %H:%i:%s') AS closed_fmt "
         "FROM accounts WHERE username='" << userEsc << "' LIMIT 1";

    if (mysql_query(g_conn, q.str().c_str()) != 0) return false;
    MYSQL_RES* res = mysql_store_result(g_conn);
    if (!res) return false;

    MYSQL_ROW r = mysql_fetch_row(res);
    if (!r) { mysql_free_result(res); return false; }

    out.account_number          = r[0] ? r[0] : "";
    out.username                = r[1] ? r[1] : "";
    out.holder_name             = r[2] ? r[2] : "";
    out.password                = r[3] ? r[3] : "";
    out.checking_balance_cents  = r[4] ? std::strtoll(r[4], nullptr, 10) : 0;
    out.savings_balance_cents   = r[5] ? std::strtoll(r[5], nullptr, 10) : 0;
    out.created_at              = r[6] ? r[6] : "";
    out.totp_enabled            = r[7] ? std::atoi(r[7]) : 0;
    out.totp_secret             = r[8] ? r[8] : "";
    out.is_closed               = r[9] ? std::atoi(r[9]) : 0;
    out.closed_at               = r[10] ? r[10] : "";
    mysql_free_result(res);
    return true;
}



// db_updateAccount
bool db_updateAccount(const string& accountNumber,
    const string& newName,
    const string& newPasswordIfNotEmpty)
{
    if (!g_conn) return false;

    bool changeName = !newName.empty();
    bool changePin = !newPasswordIfNotEmpty.empty();
    if (!changeName && !changePin) {
        return true; // nothing to change
    }

    string accEsc = escape_sql(accountNumber);
    ostringstream sql;
    sql << "UPDATE accounts SET ";

    bool firstField = true;
    if (changeName) {
        string nmEsc = escape_sql(newName);
        sql << "holder_name='" << nmEsc << "'";
        firstField = false;
    }
    if (changePin) {
        string pinEsc = escape_sql(newPasswordIfNotEmpty);
        if (!firstField) sql << ", ";
        sql << "password='" << pinEsc << "'";
    }

    sql << " WHERE account_number='" << accEsc << "'";

    if (!exec_noresult(sql.str())) {
        return false;
    }
    return (mysql_affected_rows(g_conn) > 0);
}

// Helper to insert into transactions table
static bool log_transaction(const string& accountNumber,
    const string& type,
    int64_t amountCents,
    const string& note)
{
    if (!g_conn) return false;

    string accEsc = escape_sql(accountNumber);
    string typeEsc = escape_sql(type);
    string noteEsc = escape_sql(note);

    ostringstream sql;
    sql << "INSERT INTO transactions "
        << "(txn_id, account_number, type, amount_cents, ts, note) "
        << "VALUES (UUID(), '"
        << accEsc << "', '"
        << typeEsc << "', "
        << amountCents << ", NOW(), '"
        << noteEsc << "')";

    return exec_noresult(sql.str());
}

static inline std::string colFor(const std::string& sub) {
    return (sub == "savings") ? "savings_balance_cents" : "checking_balance_cents";
}
// db_deposit
bool db_deposit(const std::string& accountNumber,
                int64_t amountCents,
                const std::string& sub)
{
    if (!g_conn || amountCents <= 0) return false;
    if (is_account_closed(accountNumber)) return false;

    const std::string accEsc  = escape_sql(accountNumber);
    const std::string col     = colFor(sub);                           // "checking_balance_cents" or "savings_balance_cents"
    const std::string subNorm = (sub == "savings") ? "savings" : "checking";

    // 1) Update balance
    std::ostringstream up;
    up << "UPDATE accounts SET " << col << " = " << col << " + " << amountCents
       << " WHERE account_number='" << accEsc << "' AND is_closed=0";
    if (!exec_noresult(up.str())) return false;

    // 2) Insert transaction row (explicit txn_id + ts)
    const std::string noteEsc = escape_sql(std::string());             // empty note
    std::ostringstream ins;
    ins << "INSERT INTO transactions "
           "(txn_id, account_number, type, amount_cents, ts, note, sub_account) "
           "VALUES (UUID(), '"
        << accEsc << "', 'DEPOSIT', "
        << amountCents << ", NOW(), '"
        << noteEsc << "', '"
        << subNorm << "')";
    return exec_noresult(ins.str());
}



// db_withdraw
bool db_withdraw(const std::string& accountNumber,
                 int64_t amountCents,
                 const std::string& sub)
{
    if (!g_conn || amountCents <= 0) return false;
    if (is_account_closed(accountNumber)) return false;

    const std::string accEsc  = escape_sql(accountNumber);
    const std::string col     = colFor(sub);
    const std::string subNorm = (sub == "savings") ? "savings" : "checking";

    // 1) Decrement if sufficient
    std::ostringstream up;
    up << "UPDATE accounts SET " << col << " = " << col << " - " << amountCents
       << " WHERE account_number='" << accEsc << "' AND " << col << " >= " << amountCents
       << " AND is_closed=0";
    if (!exec_noresult(up.str())) return false;
    if (mysql_affected_rows(g_conn) == 0) return false; // insufficient funds

    // 2) Insert transaction row (explicit txn_id + ts)
    const std::string noteEsc = escape_sql(std::string());
    std::ostringstream ins;
    ins << "INSERT INTO transactions "
           "(txn_id, account_number, type, amount_cents, ts, note, sub_account) "
           "VALUES (UUID(), '"
        << accEsc << "', 'WITHDRAW', "
        << amountCents << ", NOW(), '"
        << noteEsc << "', '"
        << subNorm << "')";
    return exec_noresult(ins.str());
}


bool db_moveBetweenBuckets(const std::string& accountNumber,
                           const std::string& fromSub,
                           const std::string& toSub,
                           int64_t amountCents)
{
    if (!g_conn || amountCents <= 0 || fromSub == toSub) return false;
    if (is_account_closed(accountNumber)) return false;

    const std::string accEsc   = escape_sql(accountNumber);
    const std::string fromCol  = colFor(fromSub);
    const std::string toCol    = colFor(toSub);
    const std::string fromSubN = (fromSub == "savings") ? "savings" : "checking";
    const std::string toSubN   = (toSub   == "savings") ? "savings"  : "checking";

    exec_noresult("START TRANSACTION");

    // 1) Decrement from bucket (sufficient funds)
    {
        std::ostringstream dec;
        dec << "UPDATE accounts SET " << fromCol << " = " << fromCol << " - " << amountCents
            << " WHERE account_number='" << accEsc << "' AND " << fromCol << " >= " << amountCents;
        if (!exec_noresult(dec.str()) || mysql_affected_rows(g_conn) == 0) {
            exec_noresult("ROLLBACK"); return false;
        }
    }

    // 2) Increment to bucket
    {
        std::ostringstream inc;
        inc << "UPDATE accounts SET " << toCol << " = " << toCol << " + " << amountCents
            << " WHERE account_number='" << accEsc << "'";
        if (!exec_noresult(inc.str())) { exec_noresult("ROLLBACK"); return false; }
    }

    // 3) Log both sides (use distinct types if you prefer)
    {
        const std::string note1Esc = escape_sql(std::string("to ")   + toSubN);
        const std::string note2Esc = escape_sql(std::string("from ") + fromSubN);

        std::ostringstream ins1, ins2;
        ins1 << "INSERT INTO transactions "
                "(txn_id, account_number, type, amount_cents, ts, note, sub_account) "
                "VALUES (UUID(), '"
             << accEsc << "', 'INTERNAL_MOVE', "
             << amountCents << ", NOW(), '"
             << note1Esc << "', '"
             << fromSubN << "')";

        ins2 << "INSERT INTO transactions "
                "(txn_id, account_number, type, amount_cents, ts, note, sub_account) "
                "VALUES (UUID(), '"
             << accEsc << "', 'INTERNAL_MOVE', "
             << amountCents << ", NOW(), '"
             << note2Esc << "', '"
             << toSubN << "')";

        if (!exec_noresult(ins1.str()) || !exec_noresult(ins2.str())) {
            exec_noresult("ROLLBACK"); return false;
        }
    }

    exec_noresult("COMMIT");
    return true;
}



bool db_transfer(const std::string& fromAcc,
                 const std::string& fromSub,
                 const std::string& toAcc,
                 const std::string& toSub,
                 int64_t amountCents)
{
    if (!g_conn || amountCents <= 0) return false;
    if (fromAcc == toAcc && fromSub == toSub) return false;

    if (is_account_closed(fromAcc) || is_account_closed(toAcc)) return false;

    const std::string fromEsc  = escape_sql(fromAcc);
    const std::string toEsc    = escape_sql(toAcc);
    const std::string fromCol  = colFor(fromSub);
    const std::string toCol    = colFor(toSub);
    const std::string fromSubN = (fromSub == "savings") ? "savings" : "checking";
    const std::string toSubN   = (toSub   == "savings") ? "savings"  : "checking";

    exec_noresult("START TRANSACTION");

    // 1) Decrement source if sufficient
    {
        std::ostringstream dec;
        dec << "UPDATE accounts SET " << fromCol << " = " << fromCol << " - " << amountCents
            << " WHERE account_number='" << fromEsc << "' AND " << fromCol << " >= " << amountCents
            << " AND is_closed=0";
        if (!exec_noresult(dec.str()) || mysql_affected_rows(g_conn) == 0) {
            exec_noresult("ROLLBACK"); return false;
        }
    }

    // 2) Increment destination
    {
        std::ostringstream inc;
        inc << "UPDATE accounts SET " << toCol << " = " << toCol << " + " << amountCents
            << " WHERE account_number='" << toEsc << "' AND is_closed=0";
        if (!exec_noresult(inc.str())) { exec_noresult("ROLLBACK"); return false; }
    }

    // 3) Insert both transaction rows with UUID() + NOW()
    {
        const std::string noteOutEsc = escape_sql(std::string("to ")   + toAcc);
        const std::string noteInEsc  = escape_sql(std::string("from ") + fromAcc);

        std::ostringstream insOut, insIn;
        insOut << "INSERT INTO transactions "
                  "(txn_id, account_number, type, amount_cents, ts, note, sub_account) "
                  "VALUES (UUID(), '"
               << fromEsc << "', 'TRANSFER_OUT', "
               << amountCents << ", NOW(), '"
               << noteOutEsc << "', '"
               << fromSubN << "')";

        insIn  << "INSERT INTO transactions "
                 "(txn_id, account_number, type, amount_cents, ts, note, sub_account) "
                 "VALUES (UUID(), '"
              << toEsc << "', 'TRANSFER_IN', "
              << amountCents << ", NOW(), '"
              << noteInEsc << "', '"
              << toSubN << "')";

        if (!exec_noresult(insOut.str()) || !exec_noresult(insIn.str())) {
            exec_noresult("ROLLBACK"); return false;
        }
    }

    exec_noresult("COMMIT");
    return true;
}



bool db_getRecentTransactions(const std::string& accountNumber, int limit,
                              std::vector<DbTxn>& out)
{
    out.clear();
    if (!g_conn) return false;

    std::string accEsc = escape_sql(accountNumber);

    std::ostringstream q;
    q << "SELECT txn_id, account_number, type, amount_cents, note, "
         "DATE_FORMAT(ts,'%Y-%m-%d %H:%i:%s') AS ts_fmt, sub_account "
         "FROM transactions "
         "WHERE account_number='" << accEsc << "' "
                   "ORDER BY ts DESC";
    if (limit > 0) q << " LIMIT " << limit;

    if (mysql_query(g_conn, q.str().c_str()) != 0) {
        std::cerr << "[DB] getRecentTransactions query error: "
                  << mysql_error(g_conn) << "\n";
        return false;
    }

    MYSQL_RES* res = mysql_store_result(g_conn);
    if (!res) {
        std::cerr << "[DB] getRecentTransactions store_result error: "
                  << mysql_error(g_conn) << "\n";
        return false;
    }

    MYSQL_ROW r;
    while ((r = mysql_fetch_row(res)) != nullptr) {
        DbTxn t;
        // txn_id can be BIGINT or UUID text. If it's text, keep it textual in DbTxn.idStr instead.
        // For now, try numeric, fallback to 0 if not numeric.
        t.id             = r[0] ? std::strtoll(r[0], nullptr, 10) : 0;
        t.account_number = r[1] ? r[1] : "";
        t.type           = r[2] ? r[2] : "";
        t.amount_cents   = r[3] ? std::strtoll(r[3], nullptr, 10) : 0;
        t.note           = r[4] ? r[4] : "";
        t.created_at     = r[5] ? r[5] : "";           // ts formatted
        t.sub_account    = r[6] ? r[6] : "checking";   // safety default
        out.push_back(std::move(t));
    }
    mysql_free_result(res);
    return true;
}



bool db_usernameExists(const std::string& username)
{
    if (!g_conn) return false;

    std::string userEsc = escape_sql(username);
    std::ostringstream sql;
    sql << "SELECT 1 FROM accounts WHERE username='" << userEsc << "' LIMIT 1";

    if (mysql_query(g_conn, sql.str().c_str()) != 0) {
        return false; // on error, act like it doesn't exist (we’ll catch on insert anyway)
    }
    MYSQL_RES* res = mysql_store_result(g_conn);
    if (!res) return false;

    MYSQL_ROW row = mysql_fetch_row(res);
    bool exists = (row != nullptr);
    mysql_free_result(res);
    return exists;
}


bool db_setTotp(const std::string& accountNumber,
                const std::string& base32Secret,
                bool enabled)
{
    if (!g_conn) return false;

    std::string accEsc = escape_sql(accountNumber);
    std::ostringstream q;
    if (enabled) {
        std::string secEsc = escape_sql(base32Secret);
        q << "UPDATE accounts SET "
             "totp_enabled=1, "
             "totp_secret='" << secEsc << "' "
                       "WHERE account_number='" << accEsc << "'";
    } else {
        q << "UPDATE accounts SET "
             "totp_enabled=0, "
             "totp_secret=NULL "
             "WHERE account_number='" << accEsc << "'";
    }
    return exec_noresult(q.str());
}


static std::string ymd_hms(int y, int m, int d, int H=0, int M=0, int S=0) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d", y, m, d, H, M, S);
    return std::string(buf);
}

static void month_range(int year, int month, std::string& start_out, std::string& end_out) {
    // start = YYYY-MM-01 00:00:00
    start_out = ymd_hms(year, month, 1, 0,0,0);
    // compute end = first day of next month 00:00:00
    int y = year, m = month + 1;
    if (m == 13) { m = 1; y++; }
    end_out = ymd_hms(y, m, 1, 0,0,0);
}

bool db_getMonthlyStatement(const std::string& accountNumber,
                            int year, int month,
                            DbMonthlyStatement& out)
{
    if (!g_conn) return false;

    std::string accEsc = escape_sql(accountNumber);

    std::string startTs, endTs;
    month_range(year, month, startTs, endTs);
    std::string startEsc = escape_sql(startTs);
    std::string endEsc   = escape_sql(endTs);

    // --- Opening balances (CHECKING) up to @start ---
    {
        std::ostringstream q;
        q <<
            "SELECT COALESCE(SUM("
            "  CASE"
            "    WHEN type IN ('DEPOSIT','TRANSFER_IN')   AND sub_account='checking' THEN  amount_cents "
            "    WHEN type IN ('WITHDRAW','TRANSFER_OUT') AND sub_account='checking' THEN -amount_cents "
            "    WHEN type='INTERNAL_MOVE' AND note LIKE 'to savings'   AND sub_account='checking' THEN -amount_cents "
            "    WHEN type='INTERNAL_MOVE' AND note LIKE 'from savings' AND sub_account='checking' THEN  amount_cents "
            "    ELSE 0"
            "  END"
            "),0)"
            " FROM transactions"
            " WHERE account_number='" << accEsc << "'"
                       "   AND ts < '" << startEsc << "'";

        if (mysql_query(g_conn, q.str().c_str()) != 0) return false;
        MYSQL_RES* res = mysql_store_result(g_conn);
        if (!res) return false;
        MYSQL_ROW r = mysql_fetch_row(res);
        out.opening_checking_cents = r && r[0] ? std::strtoll(r[0], nullptr, 10) : 0;
        mysql_free_result(res);
    }

    // --- Opening balances (SAVINGS) up to @start ---
    {
        std::ostringstream q;
        q <<
            "SELECT COALESCE(SUM("
            "  CASE"
            "    WHEN type IN ('DEPOSIT','TRANSFER_IN')   AND sub_account='savings' THEN  amount_cents "
            "    WHEN type IN ('WITHDRAW','TRANSFER_OUT') AND sub_account='savings' THEN -amount_cents "
            "    WHEN type='INTERNAL_MOVE' AND note LIKE 'to checking'   AND sub_account='savings' THEN -amount_cents "
            "    WHEN type='INTERNAL_MOVE' AND note LIKE 'from checking' AND sub_account='savings' THEN  amount_cents "
            "    ELSE 0"
            "  END"
            "),0)"
            " FROM transactions"
            " WHERE account_number='" << accEsc << "'"
                       "   AND ts < '" << startEsc << "'";

        if (mysql_query(g_conn, q.str().c_str()) != 0) return false;
        MYSQL_RES* res = mysql_store_result(g_conn);
        if (!res) return false;
        MYSQL_ROW r = mysql_fetch_row(res);
        out.opening_savings_cents = r && r[0] ? std::strtoll(r[0], nullptr, 10) : 0;
        mysql_free_result(res);
    }

    // --- Rows within [start, end) ordered ASC ---
    {
        std::ostringstream q;
        q <<
            "SELECT DATE_FORMAT(ts,'%Y-%m-%d %H:%i:%s'), type, sub_account, amount_cents, note "
            "FROM transactions "
            "WHERE account_number='" << accEsc << "' "
                       "  AND ts >= '" << startEsc << "' AND ts < '" << endEsc << "' "
                                                     "ORDER BY ts ASC";

        if (mysql_query(g_conn, q.str().c_str()) != 0) return false;
        MYSQL_RES* res = mysql_store_result(g_conn);
        if (!res) return false;

        out.rows.clear();
        MYSQL_ROW r;
        while ((r = mysql_fetch_row(res)) != nullptr) {
            DbStmtTxn row;
            row.ts          = r[0] ? r[0] : "";
            row.type        = r[1] ? r[1] : "";
            row.sub_account = r[2] ? r[2] : "";
            row.amount_cents= r[3] ? std::strtoll(r[3], nullptr, 10) : 0;
            row.note        = r[4] ? r[4] : "";
            out.rows.push_back(std::move(row));
        }
        mysql_free_result(res);
    }

    return true;
}

bool db_closeAccount(const std::string& accountNumber) {
    if (!g_conn) return false;
    std::string accEsc = escape_sql(accountNumber);

    // Optional guard: only allow if both balances are zero
    // (comment this block out if you don’t want the guard)
    {
        DbAccount a;
        if (!db_getAccount(accountNumber, a)) return false;
        if (a.checking_balance_cents != 0 || a.savings_balance_cents != 0) {
            std::cerr << "[DB] closeAccount blocked: non-zero balance\n";
            return false;
        }
    }

    std::ostringstream q;
    q << "UPDATE accounts SET is_closed=1, closed_at=NOW() "
         "WHERE account_number='" << accEsc << "' AND is_closed=0";
    return exec_noresult(q.str());
}

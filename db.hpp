#pragma once
#include <string>
#include <cstdint>
#include <vector>

// --------- constants for sub-accounts ----------
inline constexpr const char* SUB_CHECKING = "checking";
inline constexpr const char* SUB_SAVINGS  = "savings";

// ============ MODELS ============

// Represents one row from the accounts table
struct DbAccount {
    std::string account_number;
    std::string username;
    std::string holder_name;
    std::string password;
    int64_t     checking_balance_cents = 0;
    int64_t     savings_balance_cents  = 0;
    std::string created_at;
    int         totp_enabled = 0;   // 0 or 1
    std::string totp_secret;        // Base32 secret when enabled
    int         is_closed = 0;
    std::string closed_at;
};

// One transaction row (recommended API)
struct DbTxn {
    long long   id = 0;                   // transactions.id
    std::string account_number;           // FK -> accounts.account_number
    std::string type;                     // "DEPOSIT","WITHDRAW","TRANSFER_OUT","TRANSFER_IN","INTERNAL_MOVE"
    long long   amount_cents = 0;         // positive cents
    std::string note;                     // optional details
    std::string created_at;               // timestamp string
    std::string sub_account;              // "checking" or "savings"
};

// ============ LIFECYCLE ============

// Initialize DB connection (call once at startup). Return true on success.
bool db_init(
    const std::string& host,
    const std::string& user,
    const std::string& pass,
    const std::string& dbname,
    unsigned int port
    );

// Close DB connection (call on shutdown).
void db_close();

// ============ ACCOUNTS ============

// Create a new account for a username (initial balances = 0).
// Returns true on success; fills newAccountNumber.
bool db_createAccount(const std::string& username,
                      const std::string& holderName,
                      const std::string& password,
                      std::string& newAccountNumber);

// Fetch account by ACCOUNT NUMBER.
bool db_getAccount(const std::string& accountNumber, DbAccount& out);

// Fetch account by USERNAME.
bool db_getAccountByUsername(const std::string& username, DbAccount& out);

// Update holder name and/or password.
// Pass "" for a field you do not want to change. Returns true on success.
bool db_updateAccount(const std::string& accountNumber,
                      const std::string& newName,
                      const std::string& newPasswordIfNotEmpty);

// Check if a username already exists (for create-account UX).
bool db_usernameExists(const std::string& username);

// ============ MONEY OPERATIONS (bucket-aware) ============
//
// All money functions now operate on a specific sub-account bucket:
// subAccount must be "checking" or "savings" (use SUB_CHECKING / SUB_SAVINGS).

// Deposit into a bucket.
bool db_deposit(const std::string& accountNumber,
                int64_t amountCents,
                const std::string& subAccount);

// Withdraw from a bucket (fails if insufficient funds).
bool db_withdraw(const std::string& accountNumber,
                 int64_t amountCents,
                 const std::string& subAccount);

// Transfer between two different accounts (can target either bucket on each side).
bool db_transfer(const std::string& fromAcct,
                 const std::string& fromSubAccount,
                 const std::string& toAcct,
                 const std::string& toSubAccount,
                 int64_t amountCents);

// Move funds internally between this user's own buckets (checking <-> savings).
bool db_moveBetweenBuckets(const std::string& accountNumber,
                           const std::string& fromSubAccount,
                           const std::string& toSubAccount,
                           int64_t amountCents);

// ============ TRANSACTIONS ============

// Recommended: fetch recent transactions as model rows (includes sub_account).
bool db_getRecentTransactions(const std::string& accountNumber,
                              int limit,
                              std::vector<DbTxn>& out);

// Legacy compatibility (parallel arrays). Kept so your current UI compiles.
// Consider migrating to the DbTxn-based API above.
bool db_getRecentTransactions(const std::string& accountNumber,
                              int limit,
                              std::vector<std::string>& types,
                              std::vector<int64_t>& amounts,
                              std::vector<std::string>& notes,
                              std::vector<std::string>& timestamps);

// 2FA
bool db_setTotp(const std::string& accountNumber,
                const std::string& base32Secret,
                bool enabled);


// ============ Monthly Statements ==========
// One transaction row for monthly statements
struct DbStmtTxn {
    std::string ts;           // "YYYY-MM-DD HH:MM:SS"
    std::string type;         // DEPOSIT / WITHDRAW / TRANSFER_IN / TRANSFER_OUT / INTERNAL_MOVE
    std::string sub_account;  // "checking" or "savings"
    int64_t     amount_cents = 0;
    std::string note;         // "to 1000..." / "from ..." / etc.
};

// Whole-month bundle
struct DbMonthlyStatement {
    int64_t opening_checking_cents = 0;
    int64_t opening_savings_cents  = 0;
    std::vector<DbStmtTxn> rows;   // transactions in the month (ascending by time)
};

// Get opening balances at 00:00 on the 1st, and all rows in [start,end)
// year: four digits (e.g. 2025), month: 1..12
bool db_getMonthlyStatement(const std::string& accountNumber,
                            int year, int month,
                            DbMonthlyStatement& out);

// Close account with previous data stored
bool db_closeAccount(const std::string& accountNumber);

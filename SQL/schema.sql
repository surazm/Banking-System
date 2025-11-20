-- Create database (each teammate can pick their own DB name if they want)
CREATE DATABASE IF NOT EXISTS bankdb CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci;
USE bankdb;

-- Accounts table
CREATE TABLE IF NOT EXISTS accounts (
  account_number VARCHAR(20) PRIMARY KEY,
  username       VARCHAR(64) NOT NULL UNIQUE,
  holder_name    VARCHAR(128) NOT NULL,
  pin            VARCHAR(32)  NOT NULL,
  balance_cents  BIGINT       NOT NULL DEFAULT 0,
  created_at     TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP
);

-- Transactions table
CREATE TABLE IF NOT EXISTS transactions (
  id             BIGINT AUTO_INCREMENT PRIMARY KEY,
  account_number VARCHAR(20) NOT NULL,
  type           VARCHAR(32) NOT NULL,  -- DEPOSIT / WITHDRAW / TRANSFER_OUT / TRANSFER_IN
  amount_cents   BIGINT      NOT NULL,  -- positive value
  note           VARCHAR(255)     NULL, -- e.g. "to 10000012" / "from 10000005"
  created_at     TIMESTAMP   NOT NULL DEFAULT CURRENT_TIMESTAMP,
  INDEX idx_acct_time (account_number, created_at),
  CONSTRAINT fk_txn_acct FOREIGN KEY (account_number) REFERENCES accounts(account_number)
);

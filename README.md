# C++ Bank Management Application

A console-based banking system built with object-oriented C++ and file
handling. It supports account creation, deposits, withdrawals, balance
inquiries, PIN changes, and account closure, with all data persisted
to disk between runs.

## Features

- **Create Account** — savings or current, with an initial deposit and a PIN.
- **Deposit** — add funds to any existing account.
- **Withdraw** — PIN-protected, blocks overdrafts.
- **Balance Inquiry** — PIN-protected, full account summary.
- **Change PIN** — requires the current PIN.
- **Display All Accounts** — lists every account on file.
- **Close Account** — PIN-protected deletion.
- PINs are **never stored in plain text** — only a hash is written to disk,
  and PIN entry at the terminal is hidden (masked/no-echo).
- All data survives restarts via `bank_data.txt` (created automatically).

## Design (OOP)

- **`BankAccount`** — encapsulates a single account's data (account number,
  holder name, type, balance, hashed PIN) and its own behavior (`deposit`,
  `withdraw`, `verifyPin`), plus serialization to/from a file line.
- **`Bank`** — manages the collection of accounts (acts as the "database"),
  owns all file I/O, and enforces business rules (e.g., no double account
  numbers, PIN verification before sensitive operations).
- **`main.cpp`** — presentation layer: a menu-driven console UI that calls
  into `Bank`, with input validation helpers for numbers and hidden PIN entry.

## Build & Run

Requires a C++17 compiler (g++, clang++, MSVC).

```bash
make            # builds ./bank_app
make run        # builds and runs
make clean      # removes the built binary
```

Or compile manually:

```bash
g++ -std=c++17 -Wall -Wextra -o bank_app src/main.cpp src/Bank.cpp src/BankAccount.cpp
./bank_app
```

## Data File

Account records are stored in `bank_data.txt` (created next to the
executable on first run), one account per line, pipe-delimited:

```
accountNumber|holderName|accountType|balance|pinHash
```

The PIN is hashed with a lightweight FNV-style hash before being written,
so the raw PIN never touches the disk.

## Notes / Possible Extensions

- Swap the flat-file store for SQLite for larger datasets.
- Replace the FNV-style PIN hash with a salted cryptographic hash
  (e.g., bcrypt/Argon2) for production use.
- Add transaction history/logging per account.

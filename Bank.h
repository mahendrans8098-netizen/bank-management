#ifndef BANK_H
#define BANK_H

#include <vector>
#include <string>
#include "BankAccount.h"

// Manages the collection of BankAccount objects and handles all
// persistence to/from disk. This is the "database layer" of the app.
class Bank {
private:
    std::vector<BankAccount> accounts;
    std::string dataFile;
    long nextAccountNumber;

    void loadFromFile();
    int findIndexByAccountNumber(long accNo) const;

public:
    explicit Bank(const std::string& filename = "bank_data.txt");

    // Persist current in-memory state to disk. Called after every
    // mutating operation so data is never lost between runs.
    void saveToFile() const;

    // Returns pointer to newly created account's number, or -1 on failure.
    long createAccount(const std::string& name, const std::string& type,
                       double initialDeposit, const std::string& pin);

    bool deleteAccount(long accNo, const std::string& pin);

    // Returns true and fills outBalance if login succeeds.
    bool authenticate(long accNo, const std::string& pin) const;

    bool deposit(long accNo, double amount);
    bool withdraw(long accNo, double amount, const std::string& pin);
    bool getBalance(long accNo, double& outBalance) const;
    bool changePin(long accNo, const std::string& oldPin, const std::string& newPin);

    BankAccount* getAccount(long accNo);
    void displayAllAccounts() const;
    bool accountExists(long accNo) const;
};

#endif // BANK_H

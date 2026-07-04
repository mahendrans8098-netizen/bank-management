#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <string>
#include <iostream>

// Represents a single bank account and encapsulates all data + behavior
// related to it (encapsulation is enforced via private members and
// public getter/mutator methods that validate input).
class BankAccount {
private:
    long accountNumber;
    std::string holderName;
    std::string accountType;   // "Savings" or "Current"
    double balance;
    std::string pinHash;       // stored as a hash, never in plain text

    static std::string hashPin(const std::string& rawPin);

public:
    BankAccount();
    BankAccount(long accNo, const std::string& name, const std::string& type,
                double initialBalance, const std::string& rawPin);

    // --- Core banking operations ---
    bool deposit(double amount);
    bool withdraw(double amount);
    bool verifyPin(const std::string& rawPin) const;
    void changePin(const std::string& newRawPin);

    // --- Accessors ---
    long getAccountNumber() const;
    std::string getHolderName() const;
    std::string getAccountType() const;
    double getBalance() const;
    std::string getPinHash() const;

    // --- Display ---
    void display() const;

    // --- File persistence helpers ---
    // Serializes the account into one '|' delimited line for storage.
    std::string toFileLine() const;
    // Reconstructs a BankAccount from a stored '|' delimited line.
    static BankAccount fromFileLine(const std::string& line);
};

#endif // BANK_ACCOUNT_H

#include "BankAccount.h"
#include <sstream>
#include <vector>
#include <iomanip>

// Simple, dependency-free hashing scheme so raw PINs are never written to
// disk in plain text. Not cryptographically strong, but keeps the on-disk
// file from exposing PINs directly, which is the goal for this project.
std::string BankAccount::hashPin(const std::string& rawPin) {
    unsigned long h = 14695981039346656037ULL; // FNV offset basis (truncated use)
    for (char c : rawPin) {
        h ^= static_cast<unsigned char>(c);
        h *= 1099511628211ULL; // FNV prime
    }
    std::ostringstream oss;
    oss << std::hex << h;
    return oss.str();
}

BankAccount::BankAccount()
    : accountNumber(0), holderName(""), accountType("Savings"),
      balance(0.0), pinHash("") {}

BankAccount::BankAccount(long accNo, const std::string& name, const std::string& type,
                         double initialBalance, const std::string& rawPin)
    : accountNumber(accNo), holderName(name), accountType(type),
      balance(initialBalance), pinHash(hashPin(rawPin)) {}

bool BankAccount::deposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

bool BankAccount::withdraw(double amount) {
    if (amount <= 0 || amount > balance) return false;
    balance -= amount;
    return true;
}

bool BankAccount::verifyPin(const std::string& rawPin) const {
    return pinHash == hashPin(rawPin);
}

void BankAccount::changePin(const std::string& newRawPin) {
    pinHash = hashPin(newRawPin);
}

long BankAccount::getAccountNumber() const { return accountNumber; }
std::string BankAccount::getHolderName() const { return holderName; }
std::string BankAccount::getAccountType() const { return accountType; }
double BankAccount::getBalance() const { return balance; }
std::string BankAccount::getPinHash() const { return pinHash; }

void BankAccount::display() const {
    std::cout << "----------------------------------------\n";
    std::cout << "Account Number : " << accountNumber << "\n";
    std::cout << "Holder Name    : " << holderName << "\n";
    std::cout << "Account Type   : " << accountType << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Balance        : Rs. " << balance << "\n";
    std::cout << "----------------------------------------\n";
}

std::string BankAccount::toFileLine() const {
    std::ostringstream oss;
    oss << accountNumber << "|" << holderName << "|" << accountType << "|"
        << std::fixed << std::setprecision(2) << balance << "|" << pinHash;
    return oss.str();
}

BankAccount BankAccount::fromFileLine(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, '|')) {
        parts.push_back(token);
    }
    BankAccount acc;
    if (parts.size() == 5) {
        acc.accountNumber = std::stol(parts[0]);
        acc.holderName = parts[1];
        acc.accountType = parts[2];
        acc.balance = std::stod(parts[3]);
        acc.pinHash = parts[4];
    }
    return acc;
}

#include "Bank.h"
#include <fstream>
#include <iostream>
#include <algorithm>

Bank::Bank(const std::string& filename) : dataFile(filename), nextAccountNumber(1001) {
    loadFromFile();
    // Ensure new account numbers never collide with existing ones.
    for (const auto& acc : accounts) {
        if (acc.getAccountNumber() >= nextAccountNumber) {
            nextAccountNumber = acc.getAccountNumber() + 1;
        }
    }
}

void Bank::loadFromFile() {
    std::ifstream file(dataFile);
    if (!file.is_open()) return; // No file yet -- first run.

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        accounts.push_back(BankAccount::fromFileLine(line));
    }
    file.close();
}

void Bank::saveToFile() const {
    std::ofstream file(dataFile, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: could not open data file for writing.\n";
        return;
    }
    for (const auto& acc : accounts) {
        file << acc.toFileLine() << "\n";
    }
    file.close();
}

int Bank::findIndexByAccountNumber(long accNo) const {
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].getAccountNumber() == accNo) return static_cast<int>(i);
    }
    return -1;
}

bool Bank::accountExists(long accNo) const {
    return findIndexByAccountNumber(accNo) != -1;
}

long Bank::createAccount(const std::string& name, const std::string& type,
                          double initialDeposit, const std::string& pin) {
    if (initialDeposit < 0 || name.empty() || pin.empty()) return -1;

    long accNo = nextAccountNumber++;
    accounts.emplace_back(accNo, name, type, initialDeposit, pin);
    saveToFile();
    return accNo;
}

bool Bank::deleteAccount(long accNo, const std::string& pin) {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return false;
    if (!accounts[idx].verifyPin(pin)) return false;

    accounts.erase(accounts.begin() + idx);
    saveToFile();
    return true;
}

bool Bank::authenticate(long accNo, const std::string& pin) const {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return false;
    return accounts[idx].verifyPin(pin);
}

bool Bank::deposit(long accNo, double amount) {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return false;
    bool ok = accounts[idx].deposit(amount);
    if (ok) saveToFile();
    return ok;
}

bool Bank::withdraw(long accNo, double amount, const std::string& pin) {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return false;
    if (!accounts[idx].verifyPin(pin)) return false;
    bool ok = accounts[idx].withdraw(amount);
    if (ok) saveToFile();
    return ok;
}

bool Bank::getBalance(long accNo, double& outBalance) const {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return false;
    outBalance = accounts[idx].getBalance();
    return true;
}

bool Bank::changePin(long accNo, const std::string& oldPin, const std::string& newPin) {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return false;
    if (!accounts[idx].verifyPin(oldPin)) return false;
    accounts[idx].changePin(newPin);
    saveToFile();
    return true;
}

BankAccount* Bank::getAccount(long accNo) {
    int idx = findIndexByAccountNumber(accNo);
    if (idx == -1) return nullptr;
    return &accounts[idx];
}

void Bank::displayAllAccounts() const {
    if (accounts.empty()) {
        std::cout << "No accounts found.\n";
        return;
    }
    for (const auto& acc : accounts) {
        acc.display();
    }
}

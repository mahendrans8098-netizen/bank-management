#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "Bank.h"

#if defined(_WIN32)
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

// Reads a PIN from the console without echoing it to the screen,
// so it doesn't appear in plain text on the terminal.
static std::string readHiddenInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;

#if defined(_WIN32)
    char ch;
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') { // backspace
            if (!input.empty()) {
                input.pop_back();
                std::cout << "\b \b";
            }
        } else {
            input.push_back(ch);
            std::cout << '*';
        }
    }
    std::cout << "\n";
#else
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO); // disable echo, keep line buffering
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    std::getline(std::cin, input);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // restore
    std::cout << "\n";
#endif
    return input;
}

static void clearInputError() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static long readLong(const std::string& prompt) {
    long value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "Invalid input. Please enter a valid number: ";
        clearInputError();
    }
    clearInputError();
    return value;
}

static double readDouble(const std::string& prompt) {
    double value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "Invalid input. Please enter a valid amount: ";
        clearInputError();
    }
    clearInputError();
    return value;
}

static void createAccountFlow(Bank& bank) {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "\n--- Create New Account ---\n";
    std::string name, type, pin, pinConfirm;

    std::cout << "Enter full name: ";
    std::getline(std::cin, name);

    std::cout << "Account type (1 = Savings, 2 = Current): ";
    int choice;
    std::cin >> choice;
    clearInputError();
    type = (choice == 2) ? "Current" : "Savings";

    double initialDeposit = readDouble("Initial deposit amount: Rs. ");

    pin = readHiddenInput("Set a 4-6 digit PIN: ");
    pinConfirm = readHiddenInput("Confirm PIN: ");

    if (pin != pinConfirm) {
        std::cout << "PINs do not match. Account creation cancelled.\n";
        return;
    }
    if (pin.empty()) {
        std::cout << "PIN cannot be empty. Account creation cancelled.\n";
        return;
    }

    long accNo = bank.createAccount(name, type, initialDeposit, pin);
    if (accNo == -1) {
        std::cout << "Account creation failed. Please check your inputs.\n";
    } else {
        std::cout << "\nAccount created successfully!\n";
        std::cout << "Your account number is: " << accNo << "\n";
        std::cout << "Please keep your account number and PIN safe.\n";
    }
}

static void depositFlow(Bank& bank) {
    std::cout << "\n--- Deposit ---\n";
    long accNo = readLong("Enter account number: ");
    if (!bank.accountExists(accNo)) {
        std::cout << "Account not found.\n";
        return;
    }
    double amount = readDouble("Enter amount to deposit: Rs. ");
    if (bank.deposit(accNo, amount)) {
        std::cout << "Deposit successful.\n";
        double bal;
        bank.getBalance(accNo, bal);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "New balance: Rs. " << bal << "\n";
    } else {
        std::cout << "Deposit failed. Amount must be positive.\n";
    }
}

static void withdrawFlow(Bank& bank) {
    std::cout << "\n--- Withdraw ---\n";
    long accNo = readLong("Enter account number: ");
    if (!bank.accountExists(accNo)) {
        std::cout << "Account not found.\n";
        return;
    }
    std::string pin = readHiddenInput("Enter PIN: ");
    double amount = readDouble("Enter amount to withdraw: Rs. ");

    if (!bank.authenticate(accNo, pin)) {
        std::cout << "Incorrect PIN. Withdrawal denied.\n";
        return;
    }
    if (bank.withdraw(accNo, amount, pin)) {
        std::cout << "Withdrawal successful.\n";
        double bal;
        bank.getBalance(accNo, bal);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "New balance: Rs. " << bal << "\n";
    } else {
        std::cout << "Withdrawal failed. Check amount and available balance.\n";
    }
}

static void balanceFlow(Bank& bank) {
    std::cout << "\n--- Balance Inquiry ---\n";
    long accNo = readLong("Enter account number: ");
    if (!bank.accountExists(accNo)) {
        std::cout << "Account not found.\n";
        return;
    }
    std::string pin = readHiddenInput("Enter PIN: ");
    if (!bank.authenticate(accNo, pin)) {
        std::cout << "Incorrect PIN.\n";
        return;
    }
    BankAccount* acc = bank.getAccount(accNo);
    if (acc) acc->display();
}

static void changePinFlow(Bank& bank) {
    std::cout << "\n--- Change PIN ---\n";
    long accNo = readLong("Enter account number: ");
    if (!bank.accountExists(accNo)) {
        std::cout << "Account not found.\n";
        return;
    }
    std::string oldPin = readHiddenInput("Enter current PIN: ");
    std::string newPin = readHiddenInput("Enter new PIN: ");
    std::string confirmPin = readHiddenInput("Confirm new PIN: ");

    if (newPin != confirmPin) {
        std::cout << "New PINs do not match.\n";
        return;
    }
    if (bank.changePin(accNo, oldPin, newPin)) {
        std::cout << "PIN changed successfully.\n";
    } else {
        std::cout << "Failed to change PIN. Current PIN may be incorrect.\n";
    }
}

static void deleteAccountFlow(Bank& bank) {
    std::cout << "\n--- Close Account ---\n";
    long accNo = readLong("Enter account number: ");
    if (!bank.accountExists(accNo)) {
        std::cout << "Account not found.\n";
        return;
    }
    std::string pin = readHiddenInput("Enter PIN to confirm closure: ");
    if (bank.deleteAccount(accNo, pin)) {
        std::cout << "Account closed successfully.\n";
    } else {
        std::cout << "Failed to close account. Incorrect PIN.\n";
    }
}

static void printMenu() {
    std::cout << "\n============ Bank Management System ============\n";
    std::cout << "1. Create New Account\n";
    std::cout << "2. Deposit\n";
    std::cout << "3. Withdraw\n";
    std::cout << "4. Check Balance\n";
    std::cout << "5. Change PIN\n";
    std::cout << "6. Display All Accounts\n";
    std::cout << "7. Close Account\n";
    std::cout << "8. Exit\n";
    std::cout << "==================================================\n";
    std::cout << "Enter your choice: ";
}

int main() {
    Bank bank("bank_data.txt");
    bool running = true;

    std::cout << "Welcome to the C++ Bank Management Application\n";

    while (running) {
        printMenu();
        int choice;
        if (!(std::cin >> choice)) {
            clearInputError();
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        switch (choice) {
            case 1: createAccountFlow(bank); break;
            case 2: depositFlow(bank); break;
            case 3: withdrawFlow(bank); break;
            case 4: balanceFlow(bank); break;
            case 5: changePinFlow(bank); break;
            case 6:
                std::cout << "\n--- All Accounts ---\n";
                bank.displayAllAccounts();
                break;
            case 7: deleteAccountFlow(bank); break;
            case 8:
                std::cout << "Thank you for using the Bank Management System. Goodbye!\n";
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please select 1-8.\n";
        }
    }

    return 0;
}

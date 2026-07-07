#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;

class Account {
private:
    int accountNumber;
    string customerName;
    double balance;
    vector<string> transactionHistory;

public:
    Account() : accountNumber(0), customerName(""), balance(0.0) {}

    Account(int accNo, string name, double bal) {
        accountNumber = accNo;
        customerName = name;
        balance = bal;
        transactionHistory.push_back("Account opened with balance: " + to_string(bal));
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            transactionHistory.push_back("Deposited: " + to_string(amount) + " | New balance: " + to_string(balance));
            cout << "Deposit successful!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            transactionHistory.push_back("Withdrawn: " + to_string(amount) + " | New balance: " + to_string(balance));
            cout << "Withdrawal successful!\n";
            return true;
        } else {
            cout << "Insufficient balance or invalid amount!\n";
            return false;
        }
    }

    void transfer(Account &toAccount, double amount) {
        if (withdraw(amount)) {
            toAccount.deposit(amount);
            transactionHistory.push_back("Transferred: " + to_string(amount) + " to Account: " + to_string(toAccount.accountNumber));
            cout << "Transfer successful!\n";
        }
    }

    void displayAccount() {
        cout << "\n============================\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Customer Name: " << customerName << endl;
        cout << "Balance: " << fixed << setprecision(2) << balance << endl;
        cout << "============================\n";
    }

    void displayTransactionHistory() {
        cout << "\nTransaction History for Account " << accountNumber << ":\n";
        for (size_t i = 0; i < transactionHistory.size(); i++) {
            cout << i + 1 << ". " << transactionHistory[i] << endl;
        }
    }

    int getAccountNumber() { return accountNumber; }
    string getCustomerName() { return customerName; }
    double getBalance() { return balance; }
};

class Bank {
private:
    vector<Account> accounts;

public:
    void openAccount() {
        int accNo;
        string name;
        double initialBalance;

        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Customer Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> initialBalance;

        if (initialBalance < 0) {
            cout << "Initial balance cannot be negative!\n";
            return;
        }

        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNo) {
                cout << "Account number already exists!\n";
                return;
            }
        }

        Account newAccount(accNo, name, initialBalance);
        accounts.push_back(newAccount);
        cout << "Account opened successfully!\n";
    }

    Account* findAccount(int accNo) {
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNo) {
                return &accounts[i];
            }
        }
        return NULL;
    }

    void depositMoney() {
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Amount to Deposit: ";
        cin >> amount;

        Account* acc = findAccount(accNo);
        if (acc) {
            acc->deposit(amount);
        } else {
            cout << "Account not found!\n";
        }
    }

    void withdrawMoney() {
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Amount to Withdraw: ";
        cin >> amount;

        Account* acc = findAccount(accNo);
        if (acc) {
            acc->withdraw(amount);
        } else {
            cout << "Account not found!\n";
        }
    }

    void transferMoney() {
        int fromAcc, toAcc;
        double amount;
        cout << "Enter Source Account Number: ";
        cin >> fromAcc;
        cout << "Enter Destination Account Number: ";
        cin >> toAcc;
        cout << "Enter Amount to Transfer: ";
        cin >> amount;

        Account* from = findAccount(fromAcc);
        Account* to = findAccount(toAcc);

        if (from && to) {
            from->transfer(*to, amount);
        } else {
            cout << "One or both accounts not found!\n";
        }
    }

    void displayTransactionHistory() {
        int accNo;
        cout << "Enter Account Number: ";
        cin >> accNo;

        Account* acc = findAccount(accNo);
        if (acc) {
            acc->displayTransactionHistory();
        } else {
            cout << "Account not found!\n";
        }
    }

    void findRichestCustomer() {
        if (accounts.empty()) {
            cout << "No accounts in the bank!\n";
            return;
        }

        int richestIndex = 0;
        for (size_t i = 1; i < accounts.size(); i++) {
            if (accounts[i].getBalance() > accounts[richestIndex].getBalance()) {
                richestIndex = i;
            }
        }

        cout << "\n========= RICHEST CUSTOMER =========\n";
        accounts[richestIndex].displayAccount();
    }

    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "No accounts in the bank!\n";
            return;
        }

        cout << "\n========= ALL ACCOUNTS =========\n";
        for (size_t i = 0; i < accounts.size(); i++) {
            accounts[i].displayAccount();
        }
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n===== BANKING MANAGEMENT SYSTEM =====\n";
        cout << "1. Open Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Transfer Money\n";
        cout << "5. Display Transaction History\n";
        cout << "6. Find Richest Customer\n";
        cout << "7. Display All Accounts\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                bank.openAccount();
                break;
            case 2:
                bank.depositMoney();
                break;
            case 3:
                bank.withdrawMoney();
                break;
            case 4:
                bank.transferMoney();
                break;
            case 5:
                bank.displayTransactionHistory();
                break;
            case 6:
                bank.findRichestCustomer();
                break;
            case 7:
                bank.displayAllAccounts();
                break;
            case 8:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 8);

    return 0;
}
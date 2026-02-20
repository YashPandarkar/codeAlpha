#include <iostream>
#include <vector>
#include <string>
#include <ctime>

class Transaction {
public:
    std::string type;
    double amount;
    std::string date;

    Transaction(std::string t, double amt) {
        type = t;
        amount = amt;

        time_t now = time(0);
        date = ctime(&now);
        if (!date.empty() && date.back() == '\n')
            date.pop_back();
    }

    void display() {
        std::cout << type << " | Amount: " << amount 
                  << " | Date: " << date << std::endl;
    }
};

class Account {
private:
    int accountNumber;
    double balance;
    std::vector<Transaction> transactions;

public:
    Account(int accNo) {
        accountNumber = accNo;
        balance = 0;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));
        std::cout << "Amount Deposited Successfully.\n";
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            transactions.push_back(Transaction("Withdraw", amount));
            std::cout << "Amount Withdrawn Successfully.\n";
        } else {
            std::cout << "Insufficient Balance!\n";
        }
    }

    void transfer(Account &receiver, double amount) {
        if (amount <= balance) {
            balance -= amount;
            receiver.balance += amount;

            transactions.push_back(Transaction("Transfer Sent", amount));
            receiver.transactions.push_back(Transaction("Transfer Received", amount));

            std::cout << "Transfer Successful.\n";
        } else {
            std::cout << "Insufficient Balance!\n";
        }
    }

    void showTransactions() {
        std::cout << "\nTransaction History:\n";
        for (size_t i = 0; i < transactions.size(); i++) {
            transactions[i].display();
        }
    }

    void showAccountInfo() {
        std::cout << "\nAccount Number: " << accountNumber
                  << "\nCurrent Balance: " << balance << std::endl;
    }
};

class Customer {
private:
    std::string name;
    int customerId;

public:
    Account *account;

    Customer(std::string n, int id, int accNo) {
        name = n;
        customerId = id;
        account = new Account(accNo);
    }

    void displayCustomer() {
        std::cout << "\nCustomer Name: " << name
                  << "\nCustomer ID: " << customerId << std::endl;
    }
};

int main() {

    Customer c1("yash", 101, 5001);
    Customer c2("sanket", 102, 5002);

    c1.displayCustomer();
    c1.account->deposit(5000);
    c1.account->withdraw(1000);
    c1.account->transfer(*c2.account, 1500);

    c1.account->showAccountInfo();
    c1.account->showTransactions();

    c2.displayCustomer();
    c2.account->showAccountInfo();
    c2.account->showTransactions();

    return 0;
}
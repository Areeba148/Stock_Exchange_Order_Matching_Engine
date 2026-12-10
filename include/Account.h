// Account.h
#pragma once

class Account {
private:
    double balance;
public:
    Account(double initializationAmount = 0.0) : balance(initializationAmount) {}
    double getBal() const { return balance; }
    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }
    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }
};
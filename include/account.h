#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

class Account {
private:
    double balance;
public:
    Account(double initializationAmount = 0.0)
        : balance(initializationAmount) {}
    double getBal() {
        return balance;
    }
    void deposit(double amount) {
        if (amount <= 0) {
            throw runtime_error("Deposit Amount Must be Positive!");
        }
        balance += amount;
    }
    double withdraw(double withD) {
        if (withD <= 0) {
            throw runtime_error("Withdrawal Amount Must be Positive!");
        }
        if (withD > balance) {
            throw runtime_error("Insufficient Funds!");
        }
        balance -= withD;
        return balance;
    }
};
// User.h
#pragma once
#include <string>
#include "Account.h"
using namespace std;

class User {
private:
    string name;
    string pass;
    Account account;
public:
    User(string n = "Guest", string password = "123", double initialBalance = 0.0)
        : name(n), pass(password), account(initialBalance) {
    }
    string getName() const { return name; }
    string getPassword() const { return pass; }
    double getUserBal() const { return account.getBal(); }
    bool userDeposit(double amount) { return account.deposit(amount); }
    bool userWithdraw(double amount) { return account.withdraw(amount); }
};
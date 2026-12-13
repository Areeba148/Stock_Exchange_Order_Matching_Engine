#pragma once
#include <string>
#include <stdexcept>
#include "account.h"
#include "passwordHash.h"
using namespace std;

class User{
    private:
    int userID;
    string name;
    string pass;
    unsigned long long salt;
    Account account;
    static int userCounter;
    public:
    // Basic Constructor
    User(string n = "Guest", string password = "123", double initialBalance = 0.0)
        : userID(userCounter++), 
        name(n), pass(password), 
        salt(generateSalt()), 
        account(initialBalance) {
            pass = hashPassword(pass, salt);
    }
    // Restoring Constructor
    User(int id, string n, string password, unsigned long long savedSalt, double balance)
        : userID(id), 
        name(n), 
        pass(password), 
        salt(savedSalt), 
        account(balance) {
            if(userCounter <= id) { 
                userCounter = id + 1;
            }
    }
    int getUserID(){ return userID; }
    string getName(){ return name; }
    double getUserBal() { return account.getBal(); }
    void userDeposit(double amount){ account.deposit(amount); }
    double userWithdraw(double withD){ return account.withdraw(withD); }
    unsigned long long getSalt(){ 
        return salt;
    }
    bool checkPassword(const string &input){
        return hashPassword(input, salt) == pass;
    }
    string getPasswordHash() { 
        return pass;
    }
};
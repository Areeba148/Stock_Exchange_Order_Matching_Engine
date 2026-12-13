#pragma once
#include <iostream>
#include <string>
#include <cstdio>
#include "stockExchange.h"
#include "userLinkedList.h"
#include "user.h"
using namespace std;

// Register's a User
inline void createAccount(UserLinkedList &users){
    string n, p, cp;
    bool taken = false;
    // Username Input
    do{
    printf("Enter a Unique Username: ");
    getline(cin, n);
    taken = false;
    if(n.empty() || n.find('|') != string::npos){
        printf("Username Cant be Empty or Contain '|'.\n");
        taken = true;
    } else {
        users.forEach([&](User* u){
            if(toLower(u->getName()) == toLower(n)) {
                taken = true;
            }   
        });
        if (taken) { 
            printf("Username Already Taken!\n");
        }
    }
    }while(taken);
    // Password Input
    do{
        printf("Enter New Password: ");
        getline(cin, p);
        printf("Confirm Password: ");
        getline(cin, cp);
        if(cp != p){
            printf("Passwords Do Not Match!\n");
        } 
        else if(p.empty()){
            printf("Password Cannot Be Empty!\n");
            cp = p + "x"; // Force Looping
        } 
        else if(p.find('|') != string::npos){
            printf("Password Cannot Contain '|'\n");
            cp = p + "x"; // Force Looping
        }
    } while (cp != p);
    // Balance Input
    printf("Continue Without Balance to Initialize with 0.00\n");
    printf("Enter 0 to start with no balance.\n");
    double bal = roundTo4(readDouble("Enter Initial Balance: ", 0.0, 1000000000.0));
    User* newUser = new User(n, p, bal);
    users.push_back(newUser);
}

// Login a User
inline User* login(UserLinkedList &users){
    string n, p;
    int exitChoice;
    User* found = nullptr;
    do{
        printf("Enter Username: ");
        getline(cin, n);
        printf("Enter Password: ");
        getline(cin, p);
        users.forEach([&](User* u) {
            if(found == nullptr && toLower(u->getName()) == toLower(n) && u->checkPassword(p)){
                printf("Logged In!\n");
                found = u;
            }
        });
        if(found != nullptr){ 
            return found;
        }
        printf("Invalid Credentials\n");
        printf("1. Try Again\n");
        printf("2. Exit\n");
        exitChoice = readInt("Enter Choice: ", 1, 2);
        switch(exitChoice){
            case 1:
                break;
            case 2:
                return nullptr;
                break;
            default:
                break;
        }
    }while(true);
}

// Main Starting Menu
inline void mainMenu(StockExchange &exc, UserLinkedList &users){
    int ch;
    User* loggedInUser = nullptr;
    do{
        printf("===WELCOME TO STOCK EXCHANGE===\n");
        printf("1. Login\n");
        printf("2. Create Account\n");
        printf("3. Exit\n");
        ch = readInt("Enter Choice: ", 1, 3);
        switch(ch){
            case 1: {
                loggedInUser = login(users);
                if ( loggedInUser != nullptr ) {
                    exc.displayMenu(loggedInUser, users);
                }
                break;
            }
            case 2:
                createAccount(users);
                exc.saveData(users);
                break;
            case 3:
                printf("Exiting...\n");
                break;
        }
    }while(ch != 3 && loggedInUser == nullptr);
}

#ifndef USER_H
#define USER_H

#include <string>
#include <stdexcept>
using namespace std;

class Account {
private:
    double balance;
public:
    Account(double initializationAmount = 0.0) : balance(initializationAmount) {}
    double getBal() { return balance; }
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

class User {
private:
    int userID;
    string name;
    string pass;
    string pass;
    Account account;
    static int userCounter;
public:
    User(string n = "Guest", string password = "123", double initialBalance = 0.0)
        : userID(userCounter++), name(n), pass(password), account(initialBalance) {
    }
    User(int id, string n, string password, double balance)
        : userID(id), name(n), pass(password), account(balance) {
        if (userCounter <= id) userCounter = id + 1;
    }
    int getUserID() { return userID; }
    string getName() { return name; }
    string getPassword() { return pass; }
    double getUserBal() { return account.getBal(); }
    void userDeposit(double amount) { account.deposit(amount); }
    double userWithdraw(double withD) { return account.withdraw(withD); }
};

#endif
// User Linked List
class UserLinkedList {
private:
    class Node {
    public:
        User* user;
        Node* next;
        Node(User* u) : user(u), next(nullptr) {}
    };
    Node* head;
    Node* tail;
public:
    UserLinkedList() : head(nullptr), tail(nullptr) {}
    bool empty() const { return head == nullptr; }
    void push_back(User* user) {
        Node* newNode = new Node(user);
        if (empty()) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    template <typename Function>
    void forEach(Function action) {
        Node* current = head;
        while (current != nullptr) {
            action(current->user);
            current = current->next;
        }
    }
    void destruct() {
        while (!empty()) {
            Node* next = head->next;
            delete head->user;
            delete head;
            head = next;
        }
    }
    ~UserLinkedList() { destruct(); }
};

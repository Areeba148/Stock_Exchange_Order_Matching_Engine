#include <iostream>
#include <string>
#include "InputHelper.h"
#include "UserTable.h"
#include "StockExchange.h"
using namespace std;

const string USERS_FILE = "data/users.txt";

void mainMenu(StockExchange& exc, UserTable& users);
void createAccount(UserTable& users);
User* login(UserTable& users);

int main() {
    cout.setf(ios::fixed);
    cout.precision(2);

    UserTable users;
    StockExchange exchange;

    int n = users.loadUsers(USERS_FILE);
    cout << n << " users loaded.\n";
    // Areeba: call loadOrders() here.   Hassaan: call loadTrades() here.

    mainMenu(exchange, users);

    if (!users.saveUsers(USERS_FILE))
        cout << "Warning: could not save users (does the data/ folder exist?)\n";
    // Areeba: call saveOrders() here.   Hassaan: call saveTrades() here.
    return 0;
}

void mainMenu(StockExchange& exc, UserTable& users) {
    int ch;
    do {
        cout << "\n=== WELCOME TO STOCK EXCHANGE ===\n";
        cout << "1. Login\n2. Create Account\n3. Exit\n";
        ch = readInt("Enter Choice: ", 1, 3);
        if (ch == 1) {
            User* u = login(users);
            if (u != nullptr) exc.displayMenu(u);
        }
        else if (ch == 2) {
            createAccount(users);
        }
    } while (ch != 3);
    cout << "Exiting...\n";
}

void createAccount(UserTable& users) {
    string name, pass, confirm;
    while (true) {
        name = readLine("Enter New Username: ");
        if (name.empty()) { cout << "Username cannot be empty!\n"; continue; }
        if (users.search(name) != nullptr) { cout << "Username already taken!\n"; continue; }
        break;
    }
    while (true) {
        pass = readLine("Enter New Password: ");
        if (pass.empty()) { cout << "Password cannot be empty!\n"; continue; }
        confirm = readLine("Confirm Password: ");
        if (pass != confirm) { cout << "Passwords Do Not Match!\n"; continue; }
        break;
    }
    double bal = readBalance("Enter Starting Balance (press Enter for 0.00): ");
    users.insert(new User(name, pass, bal));
    cout << "Account created!\n";
}

User* login(UserTable& users) {
    while (true) {
        string n = readLine("Enter Username: ");
        string p = readLine("Enter Password: ");
        User* u = users.search(n);
        if (u != nullptr && u->getPassword() == p) {
            cout << "Logged In!\n";
            return u;
        }
        cout << "Invalid Credentials\n1. Try Again\n2. Back\n";
        if (readInt("Enter Choice: ", 1, 2) == 2) return nullptr;
    }
}
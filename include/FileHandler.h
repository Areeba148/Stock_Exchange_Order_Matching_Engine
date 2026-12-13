#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <iomanip>
#include <stdexcept>
#include "User1.h"          // the header that has User and UserLinkedList
#include "InputHelper.h"    // the header that has trimString()
using namespace std;

class FileHandler {
private:
    // Separator between data in files
    char separator = '|';
    // File path
    string userFilePath = "users.txt";

    // Helper: counts how many separators are in a line
    static int countSeparators(const string& line, char sep) {
        int n = 0;
        for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == sep) {
                n++;
            }
        }
        return n;
    }

public:
    // Save users to file
    void saveUsers(UserLinkedList& users) {
        ofstream file(userFilePath, ios::out | ios::trunc);
        if (!file.is_open()) {
            printf("Could Not Open File!\n");
            return;
        }
        users.forEach([&](User* user) {
            file << user->getUserID() << separator
                << user->getName() << separator
                << user->getPasswordHash() << separator
                << user->getSalt() << separator
                << fixed << setprecision(4)
                << user->getUserBal() << "\n";
            });
        file.close();
    }

    // Load users from file
    void loadUsers(UserLinkedList& users) {
        ifstream file(userFilePath);
        if (!file.is_open()) {
            return;
        }
        string line;
        while (getline(file, line)) {
            if (trimString(line).empty()) {
                continue;
            }
            if (countSeparators(line, separator) != 4) {
                printf("Skipping Invalid User Data Format: %s\n", line.c_str());
                continue;
            }
            stringstream ss(line);
            string id, name, password, saltStr, balance;
            getline(ss, id, separator);
            getline(ss, name, separator);
            getline(ss, password, separator);
            getline(ss, saltStr, separator);
            getline(ss, balance, separator);
            try {
                int uid = stoi(id);
                unsigned long long s = stoull(saltStr);
                double bal = stod(balance);
                users.push_back(new User(uid, name, password, s, bal));
            }
            catch (const exception&) {
                printf("Skipping Corrupt User Record: %s\n", line.c_str());
            }
        }
        file.close();
    }
};

#endif
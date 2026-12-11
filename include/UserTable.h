#pragma once
#include <string>
#include <fstream>
#include <cstdlib>
#include "User.h"
using namespace std;

inline string toLowerStr(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        if (r[i] >= 'A' && r[i] <= 'Z') r[i] = r[i] - 'A' + 'a';
    return r;
}

class UserTable {
private:
    struct Node {
        User* user;
        Node* next;
        Node(User* u) : user(u), next(nullptr) {}
    };
    static const int SIZE = 211;
    Node* table[SIZE];
    int count;

    int hashFunction(const string& key) const {
        unsigned long h = 5381;
        for (size_t i = 0; i < key.size(); i++)
            h = h * 33 + (unsigned char)key[i];
        return (int)(h % SIZE);
    }

public:
    UserTable() : count(0) {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }
    ~UserTable() {
        for (int i = 0; i < SIZE; i++) {
            Node* t = table[i];
            while (t != nullptr) {
                Node* next = t->next;
                delete t->user;     // the table owns the users
                delete t;
                t = next;
            }
        }
    }
    UserTable(const UserTable&) = delete;
    UserTable& operator=(const UserTable&) = delete;

    int getCount() const { return count; }

    // Returns false if the username already exists (not case sensitive)
    bool insert(User* user) {
        string key = toLowerStr(user->getName());
        if (search(key) != nullptr) return false;
        int index = hashFunction(key);
        Node* n = new Node(user);
        n->next = table[index];
        table[index] = n;
        count++;
        return true;
    }

    User* search(const string& name) const {
        string key = toLowerStr(name);
        Node* t = table[hashFunction(key)];
        while (t != nullptr) {
            if (toLowerStr(t->user->getName()) == key) return t->user;
            t = t->next;
        }
        return nullptr;
    }

    // File format: first line = number of users, then 3 lines per user:
    // name, password, balance
    bool saveUsers(const string& filename) const {
        ofstream out(filename.c_str());
        if (!out) return false;
        out.setf(ios::fixed);
        out.precision(2);
        out << count << "\n";
        for (int i = 0; i < SIZE; i++) {
            Node* t = table[i];
            while (t != nullptr) {
                out << t->user->getName() << "\n"
                    << t->user->getPassword() << "\n"
                    << t->user->getUserBal() << "\n";
                t = t->next;
            }
        }
        return true;
    }

    // Returns how many users were loaded (0 if the file does not exist yet)
    int loadUsers(const string& filename) {
        ifstream in(filename.c_str());
        if (!in) return 0;
        string line;
        if (!getline(in, line)) return 0;
        int n = atoi(line.c_str());
        int loaded = 0;
        for (int i = 0; i < n; i++) {
            string name, pass, balStr;
            if (!getline(in, name) || !getline(in, pass) || !getline(in, balStr)) break;
            if (name.empty()) continue;
            double bal = atof(balStr.c_str());
            if (bal < 0) bal = 0;
            User* u = new User(name, pass, bal);
            if (insert(u)) loaded++;
            else delete u;          // duplicate in file, skip it
        }
        return loaded;
    }
};
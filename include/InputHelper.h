#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

inline string readLine(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {            // input closed (Ctrl+Z)
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return s;
}

// Converts text to a double. Returns false if it is not a valid number.
inline bool parseDouble(const string& s, double& value) {
    if (s.empty()) return false;
    char* end;
    value = strtod(s.c_str(), &end);
    if (*end != '\0') return false;            // letters or symbols found
    if (value != value || value > 1e12) return false;   // nan or too big
    return true;
}

inline int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) { cout << "Input cannot be empty!\n"; continue; }
        char* end;
        long v = strtol(s.c_str(), &end, 10);
        if (*end != '\0') { cout << "Please enter a whole number!\n"; continue; }
        if (v < minVal || v > maxVal) {
            cout << "Enter a number between " << minVal << " and " << maxVal << "!\n";
            continue;
        }
        return (int)v;
    }
}

// Amount must be greater than 0
inline double readAmount(const string& prompt) {
    double v;
    while (true) {
        if (parseDouble(readLine(prompt), v) && v > 0) return v;
        cout << "Enter a valid positive number!\n";
    }
}

// Balance can be 0 or more. Pressing Enter gives 0.
inline double readBalance(const string& prompt) {
    double v;
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) return 0.0;
        if (parseDouble(s, v) && v >= 0) return v;
        cout << "Enter a valid number (0 or more)!\n";
    }
}
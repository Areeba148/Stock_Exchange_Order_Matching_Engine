#pragma once
#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

// FNV-1a Style Password Hashing to 
// Store in Text Files, along with their Salt Numbers

// Generate Salt Function
inline unsigned long long generateSalt() {
    unsigned long long s = 0;
    for(int i = 0; i < 4; i++){
        s = (s << 16) | (rand() & 0xFFFF);
    }
    return s;
}
// Hash Function (FNV-1a Hash)
inline string hashPassword(const string &password, unsigned long long salt){
    string input = to_string(salt) + ":" + password;
    unsigned long long h = 14695981039346656037ULL; // FNV Offset Basis
    for(size_t i = 0; i < input.size(); i++){
        h ^= static_cast<unsigned char>(input[i]);
        h *= 1099511628211ULL; // FNV Prime
    }
    return to_string(h);
}
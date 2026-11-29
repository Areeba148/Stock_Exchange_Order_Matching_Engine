
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "Order.h"

class HashTable {
private:
    struct Node {
        Order* order;
        Node* next;

        Node(Order* o) : order(o), next(nullptr) {}
    };

    static const int SIZE = 100;
    Node* table[SIZE];

    int hashFunction(int orderID) const;

public:
    HashTable();
    ~HashTable();

    void insert(Order* order);
    Order* search(int orderID) const;
    bool remove(int orderID);
    void display() const;
};

#endif

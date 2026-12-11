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

    int hashFunction(int orderID) const {
        return orderID % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Node* temp = table[i];

            while (temp != nullptr) {
                Node* next = temp->next;
                delete temp;
                temp = next;
            }

            table[i] = nullptr;
        }
    }

    void insert(Order* order) {
        int index = hashFunction(order->getOrderID());

        Node* newNode = new Node(order);
        newNode->next = table[index];
        table[index] = newNode;
    }

    Order* search(int orderID) const {
        int index = hashFunction(orderID);

        Node* temp = table[index];

        while (temp != nullptr) {
            if (temp->order->getOrderID() == orderID) {
                return temp->order;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    bool remove(int orderID) {
        int index = hashFunction(orderID);

        Node* temp = table[index];
        Node* prev = nullptr;

        while (temp != nullptr) {
            if (temp->order->getOrderID() == orderID) {

                if (prev == nullptr) {
                    table[index] = temp->next;
                }
                else {
                    prev->next = temp->next;
                }

                delete temp;
                return true;
            }

            prev = temp;
            temp = temp->next;
        }

        return false;
    }

    void display() const {
        for (int i = 0; i < SIZE; i++) {
            Node* temp = table[i];

            while (temp != nullptr) {
                temp->order->displayOrder();
                temp = temp->next;
            }
        }
    }
};

#endif

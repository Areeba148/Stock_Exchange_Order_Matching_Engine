
#include "HashTable.h"

// Hash Function
int HashTable::hashFunction(int orderID) const {
    return orderID % SIZE;
}

// Constructor
HashTable::HashTable() {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

// Destructor
HashTable::~HashTable() {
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

// Hash Table Insertion
void HashTable::insert(Order* order) {
    int index = hashFunction(order->getOrderID());

    Node* newNode = new Node(order);
    newNode->next = table[index];
    table[index] = newNode;
}

// Hash Table Search
Order* HashTable::search(int orderID) const {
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

// Hash Table Remove
bool HashTable::remove(int orderID) {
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

// Hash Table Display
void HashTable::display() const {
    for (int i = 0; i < SIZE; i++) {
        Node* temp = table[i];

        while (temp != nullptr) {
            temp->order->displayOrder();
            temp = temp->next;
        }
    }
}

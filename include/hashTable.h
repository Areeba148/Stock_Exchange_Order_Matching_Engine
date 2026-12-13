#pragma once
#include "order.h"
using namespace std;

class HashTable {
private:
    // Private Node Structure (PNS)
    struct Node {
        Order* order;
        Node* next;
        Node(Order* o) {
            order = o;
            next = nullptr;
        }
    };
    static const int SIZE = 100;
    Node* table[SIZE];
    int hashFunction(int orderID) const {
        return orderID % SIZE;
    }
public:
    // Constructor
    HashTable(){
        for(int i = 0; i < SIZE; i++){ table[i] = nullptr; }
    }
    ~HashTable() {
        for(int i = 0; i < SIZE; i++) {
            Node* temp = table[i];
            while(temp != nullptr) {
                Node* next = temp->next;
                delete temp;
                temp = next;
            }
            table[i] = nullptr;
        }
    }
    // Hash Table Insertion
    void insert(Order* order){
        int index = hashFunction(order->getOrderID());
        Node* newNode = new Node(order);
        newNode->next = table[index];
        table[index] = newNode;
    }
    // Hash Table Search
    Order* search(int orderID) const {
        int index = hashFunction(orderID);
        Node* temp = table[index];
        while(temp != nullptr){
            if(temp->order->getOrderID() == orderID){
                return temp->order;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    // Display User's Orders
    void displayUserOrders(User* user) const {
        bool found = false;
        for(int i = 0; i < SIZE; i++){
            Node* temp = table[i];
            while(temp != nullptr){
                if(temp->order->getUser() == user){
                    temp->order->displayOrder();
                    cout<<"--------------------------\n";
                    found = true;
                }
                temp = temp->next;
            }
        }
        if(!found){
            cout<<"No Orders Found for the Specified User.\n";
        }
    }
    // Hash Table Remove
    // Removes the hashtable node only
    bool remove(int orderID){
        int index = hashFunction(orderID);
        Node* temp = table[index];
        Node* prev = nullptr;
        while (temp != nullptr) {
            if (temp->order->getOrderID() == orderID) {
                if (prev == nullptr) { table[index] = temp->next; }
                else { prev->next = temp->next; }
                delete temp;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }
    // Hash Table Display (In Bucket Order)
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
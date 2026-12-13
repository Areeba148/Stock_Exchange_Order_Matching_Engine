#pragma once
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include "trade.h"
using namespace std;

class TradeLog{
    private:
    // Private Node Structure
    struct Node {
        public:
        Trade* trade;
        Node* next;
        Node(Trade* trade) : trade(trade), next(nullptr) {}
    };
    public:
    Node* head;
    Node* tail;
    // Constructor
    TradeLog() : head(nullptr), tail(nullptr) {}
    // Destructor
    ~TradeLog() {
        Node* temp;
        while(head != nullptr){
            temp = head;
            head = head->next;
            delete temp->trade; // Deletes the Object as well
            delete temp;
        }
    }
    bool isEmpty(){
        return head == nullptr;
    }
    void push_back(Trade* trade){
        Node* newNode = new Node(trade);
        if(isEmpty()){
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    void display(){
        if(isEmpty()){
            printf("No Trades Available Yet!\n");
            return;
        }
        Node* temp = head;
        while(temp != nullptr){
            temp->trade->displayTrade();
            temp = temp->next;
        }
    }
    // ForEach Function to Iterate over trades while saving
    template <typename Function>
    void forEach(Function action) const {
        Node* current = head;
        while(current != nullptr){
            action(current->trade);
            current = current->next;
        }
    }
};
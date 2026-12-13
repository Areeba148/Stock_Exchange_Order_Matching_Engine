#pragma once
#include <iostream>
#include <stdexcept>
#include "order.h"
using namespace std;

class OrderQueue {
private:
    struct Node {
        Order* order;
        Node* next;
        Node(Order* order) : order(order), next(nullptr) {}
    };
    Node* front;
    Node* rear;
public:
    OrderQueue() {
        front = rear = nullptr;
    }
    ~OrderQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
    bool isEmpty() {
        return front == nullptr;
    }
    void enqueue(Order* order) {
        if (order == nullptr) {
            return;
        }
        Node* newNode = new Node(order);
        if (isEmpty()) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }
    Order* dequeue() {
        if (isEmpty()) {
            cout<<"Queue is Empty!\n";
            return nullptr;
        }
        Node* temp = front;
        Order* result = temp->order;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return result;
    }
};
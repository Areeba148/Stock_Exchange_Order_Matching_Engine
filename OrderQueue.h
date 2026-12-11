#ifndef ORDER_QUEUE_H
#define ORDER_QUEUE_H

#include "Order.h"
#include <iostream>
#include <stdexcept>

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
            try {
                dequeue();
            }
            catch (std::runtime_error& e) {
                std::cout << "Error Occured: "
                          << e.what() << std::endl;
            }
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
            throw std::runtime_error("OrderQueue is Empty!\n");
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

#endif

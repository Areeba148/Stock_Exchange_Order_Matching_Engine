
#include "OrderQueue.h"
#include <iostream>

// Constructor
OrderQueue::OrderQueue() {
    front = rear = nullptr;
}

// Destructor
OrderQueue::~OrderQueue() {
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

// Check whether queue is empty
bool OrderQueue::isEmpty() {
    return front == nullptr;
}

// Insert order at rear
void OrderQueue::enqueue(Order* order) {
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

// Remove order from front
Order* OrderQueue::dequeue() {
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

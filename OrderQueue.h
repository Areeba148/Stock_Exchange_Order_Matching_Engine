
#ifndef ORDER_QUEUE_H
#define ORDER_QUEUE_H

#include "Order.h"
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
    OrderQueue();
    ~OrderQueue();

    bool isEmpty();
    void enqueue(Order* order);
    Order* dequeue();
};

#endif

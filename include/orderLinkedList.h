#pragma once
#include <iostream>
#include "order.h"
using namespace std;

class OrderLinkedList{
    private:
    class Node{
    public:
        Order* order;
        Node* next;
        Node(Order* o) : order(o), next(nullptr) {}
    };
    Node* head;
    Node* tail;
public:
    OrderLinkedList() : head(nullptr), tail(nullptr) {}
    bool empty() const { return head == nullptr; }
    void push_back(Order* order){
        Node* newNode = new Node(order);
        if(empty()){
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
   }
    Order* search(int orderID){
        Node* current = head;
        while(current){
            if(current->order->getOrderID() == orderID){
                return current->order;
            }
            current = current->next;
        }
        return nullptr;
    }
    template <typename Function>
    void forEach(Function action) {
        Node* current = head;
        while(current != nullptr){
            action(current->order);
            current = current->next;
        }
    }
    void destruct(){
        while(!empty()){
            Node* next = head->next;
            delete head->order;
            delete head;
            head = next;
        }
        tail = nullptr;
    }
    ~OrderLinkedList() { destruct(); }
};
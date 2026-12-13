#pragma once
#include <iostream>
#include "user.h"
using namespace std;

class UserLinkedList{
    private: 
    class Node{
        public:
        User* user;
        Node* next;
        Node(User* u): user(u), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    public:
    UserLinkedList(): head(nullptr), tail(nullptr) {}
    bool empty() const { return head == nullptr; }
    void push_back(User* user){
        Node* newNode = new Node(user);
        if(empty()){
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    template <typename Function>
    void forEach(Function action) {
        Node* current = head;
        while(current != nullptr){
            action(current->user);
            current = current->next;
        }
    }
    void destruct(){
        while(!empty()){
            Node* next = head->next;
            delete head->user;
            delete head;
            head = next;
        }
    }
    ~UserLinkedList() { destruct(); }
};
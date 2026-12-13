#pragma once
#include <iostream>
#include "order.h"
#include "inputHelper.h"
using namespace std;

class OrderHeap {
    private:
    Order** heap;
    int capacity;
    int heapSize;
    OrderType type;
    // Check Higher Priority
    bool hasHigherPriority(Order* a, Order* b) const {
        if(a->getPrice() != b->getPrice()){
            if(type == OrderType::BUY){
                return a->getPrice() > b->getPrice();
            }
            return a->getPrice() < b->getPrice();    
        }
        return a->getSequenceNumber() < b->getSequenceNumber();
    }
    // Resize Heap (Doubles the Size)
    void resize() {
        capacity *= 2;
        Order** newHeap = new Order*[capacity];
        for(int i = 0; i < heapSize; i++){
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
    }
    public:
    // Constructor
    OrderHeap(
        OrderType heapType,
        int initialCapacity = 10
    ) : capacity(initialCapacity),
        heapSize(0),
        type(heapType) {
            heap = new Order*[capacity];
    }
    // Destructor
    ~OrderHeap(){ delete[] heap; }
    // Insert Inside Heap
    void insertOrder(Order* order){
        if(heapSize == capacity){
            resize();
        }
        heap[heapSize] = order;
        heapifyUp(heapSize);
        heapSize++;
    }
    // Pop the Top Value and Return
    Order* removeTop(){
        if(isEmpty()){
            cout<<"Heap is Empty!\n";
            return nullptr;
        }
        Order* removed = heap[0];
        heapSize--;
        if(heapSize > 0){
            heap[0] = heap[heapSize];
            heapifyDown(0);
        }
        return removed;
    }
    // Return the Top Value
    Order* getTop() const {
        if (isEmpty()){
            cout<<"Heap is Empty!\n";
            return nullptr;
        }
        return heap[0];
    }
    void heapifyUp(int index){
        while(index > 0){
            int parent = (index - 1) / 2;
            if(hasHigherPriority(heap[index], heap[parent])){
                swapItems(heap[index], heap[parent]);
                index = parent;
            } else { 
                break;
            }
        }
    }
    void heapifyDown(int index){
        while(true){
            int left = (2 * index) + 1;
            int right = (2 * index) + 2;
            int highest = index;
            if(left < heapSize && hasHigherPriority(heap[left], heap[highest]))
                highest = left;
            if(right < heapSize && hasHigherPriority(heap[right], heap[highest]))
                highest = right;
            if(highest != index){
                swapItems(heap[index], heap[highest]);
                index = highest;
            } else {
                break;
            }
        }
    }
    bool isEmpty() const { 
        return heapSize == 0;
    }
};
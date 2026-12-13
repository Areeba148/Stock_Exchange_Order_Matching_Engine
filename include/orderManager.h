#pragma once
#include <iostream>
#include "orderQueue.h"
#include "hashTable.h"
#include "matchingEngine.h"
#include "user.h"
#include "orderLinkedList.h"
using namespace std;

class OrderManager{
    private:
    public:
    OrderQueue* incomingOrders;
    HashTable* orderTable;
    MatchingEngine* engine;
    OrderLinkedList allOrders;
    OrderManager(){
        incomingOrders = new OrderQueue();
        orderTable = new HashTable();
        engine = new MatchingEngine();
    }
    ~OrderManager(){ 
        delete incomingOrders; 
        delete orderTable; 
        delete engine;
        allOrders.destruct();
    }
    void restoreOrder(Order* order){
        allOrders.push_back(order);
        if(order->isActive() && order->getRemainingShares() > 0){
            orderTable->insert(order);
        }
        engine->restoreOpenOrder(order);
    }
    void placeBuyOrder(User* user, double price, int shares){
        if(price <= 0 || shares <= 0){
            cout<<"Price and Shares must be Positive!\n";
            return;
        }
        Order* newOrder = new Order(user, OrderType::BUY, price, shares);
        allOrders.push_back(newOrder);
        incomingOrders->enqueue(newOrder);
        orderTable->insert(newOrder);
        processPendingOrders();
    }
    void placeSellOrder(User* user, double price, int shares){
        if(price <= 0 || shares <= 0){
            cout<<"Price and Shares must be Positive!\n";
            return;
        }
        Order* newOrder = new Order(user, OrderType::SELL, price, shares);
        allOrders.push_back(newOrder);
        incomingOrders->enqueue(newOrder);
        orderTable->insert(newOrder);
        processPendingOrders();
    }
    void processPendingOrders(){
        // Keep Dequeuing Orders until Empty
        while(!incomingOrders->isEmpty()){
            Order* order = incomingOrders->dequeue();
            // Process Each Order
            engine->processOrder(order, orderTable);
            if(order->getRemainingShares() == 0){
                orderTable->remove(order->getOrderID());
            }
        }
    }
    bool cancelOrder(Order* order){
        if(order == nullptr || !order->isActive() || order->getRemainingShares() <= 0) {
            cout<<"Invalid Order for Cancellation!\n";
            return false;
        }
        orderTable->remove(order->getOrderID());
        order->cancelOrder();
        return true;
    }
    Order* findOrder(int orderID){
        return orderTable->search(orderID);
    }
    Order* findOrderInAllOrders(int orderID){
        return allOrders.search(orderID);
    }
};
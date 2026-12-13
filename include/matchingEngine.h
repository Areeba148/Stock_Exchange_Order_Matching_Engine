#pragma once
#include <iostream>
#include "trade.h"
#include "tradeLog.h"
#include "orderHeap.h"
#include "orderQueue.h"
#include "hashTable.h"
#include "order.h"
#include "inputHelper.h"
using namespace std;

class MatchingEngine {
    private:
    OrderHeap* buyHeap;
    OrderHeap* sellHeap;
    public:
    TradeLog* tradelog;
    // Constructor
    MatchingEngine(){
        buyHeap = new OrderHeap(OrderType::BUY);
        sellHeap = new OrderHeap(OrderType::SELL);
        tradelog = new TradeLog();
    }
    // Destructor
    ~MatchingEngine(){
        delete buyHeap;
        delete sellHeap;
        delete tradelog;
    }
    // Used to Load Orders
    void restoreOpenOrder(Order* order){
        if(!order->isActive() || order->getRemainingShares() <= 0){
            return;
        }
        if(order->type == OrderType::BUY){
            buyHeap->insertOrder(order);
        } else {
            sellHeap->insertOrder(order);
        }
    }
    // Process Orders from Queue
    void processOrder(Order* order, HashTable* table){
        // Check if Active or if 0 Shares
        if(!(order->isActive()) || (order->getRemainingShares() <= 0)){
            return;
        }
        // Check if Order is Buy Order
        if(order->type == OrderType::BUY){
            OrderQueue skipped;
            while(order->getRemainingShares() > 0 && !sellHeap->isEmpty()){
                Order* topSell = sellHeap->getTop();
                // If top is inactive, remove it 
                if(!topSell->isActive()){
                    sellHeap->removeTop();
                    continue;
                }
                // If Price Doesn't Match, Skip the Current Iteration
                if(order->getPrice() < topSell->getPrice()){
                    break;
                }
                // Skip Self Trading
                if(order->getUser() == topSell->getUser()){
                    skipped.enqueue(sellHeap->removeTop());
                    continue;
                }
                // Remove Top & Match Orders
                sellHeap->removeTop();
                matchOrders(order, topSell, OrderType::BUY);
                // Reinsert SELL if shares remain
                if ((topSell->getRemainingShares() > 0) && (topSell->isActive())){
                    sellHeap->insertOrder(topSell);
                } else {
                    table->remove(topSell->getOrderID());
                }
            }
            // Reinsert Skipped Orders Back into Sell Heap
            while(!skipped.isEmpty()){
                sellHeap->insertOrder(skipped.dequeue());
            }
            // Keep remaining BUY Shares in Buy Heap
            if(order->getRemainingShares() > 0 && order->isActive()){
                buyHeap->insertOrder(order);
            }
        }
        // Check if Order is Sell Order
        else if(order->type == OrderType::SELL){
            OrderQueue skipped;
            while(order->getRemainingShares() > 0 && !(buyHeap->isEmpty())){
                Order* topBuy = buyHeap->getTop();
                // If top is inactive, remove it 
                if(!topBuy->isActive()){
                    buyHeap->removeTop();
                    continue;
                }
                // If Price Doesn't Match, Skip the Current Iteration
                if(order->getPrice() > topBuy->getPrice()){
                    break;
                }
                // Skip Self Trading
                if(order->getUser() == topBuy->getUser()){
                    skipped.enqueue(buyHeap->removeTop());
                    continue;
                }
                // Remove Top & Match Orders
                buyHeap->removeTop();
                matchOrders(topBuy, order, OrderType::SELL);
                // Reinsert SELL if shares remain
                if ((topBuy->getRemainingShares() > 0) && (topBuy->isActive())){
                    buyHeap->insertOrder(topBuy);
                } else {
                    table->remove(topBuy->getOrderID());
                }
            }
            // Reinsert Skipped Orders Back into Buy Heap
            while(!skipped.isEmpty()){
                buyHeap->insertOrder(skipped.dequeue());
            }
            // Keep Remaining SELL Shares in Sell Heap
            if((order->getRemainingShares() > 0) && (order->isActive())) {
                sellHeap->insertOrder(order);
            }
        }
    }
    // Make the Match between 2 Orders
    void matchOrders(Order* buy, Order* sell, OrderType type){
        int shareQuantity = minimum(buy->getRemainingShares(), sell->getRemainingShares());
        executeTrade(buy, sell, shareQuantity, type);
    }
    // Execute a Trade
    void executeTrade(Order* buy, Order* sell, int quantity, OrderType type){
        double price = (type == OrderType::BUY ? sell->getPrice() : buy->getPrice());
        buy->reduceShares(quantity);
        sell->reduceShares(quantity);
        addTrade(new Trade(buy, sell, price, quantity));
    }
    // Add Trade to TradeLog
    void addTrade(Trade* trade){
        tradelog->push_back(trade);
    }
};
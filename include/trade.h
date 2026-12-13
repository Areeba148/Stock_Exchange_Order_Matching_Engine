#pragma once
#include <iostream>
#include "order.h"
using namespace std;

class Trade{
    private:
    int tradeID;
    Order* buyOrderID;
    Order* sellOrderID;
    double executionPrice;
    int tradedShares;
    time_t executionTime;
    static int tradeCounter;
    
    public:
    Trade(
        Order* buy,
        Order* sell,
        double price,
        int quantity
    ):  buyOrderID(buy),
        sellOrderID(sell),
        tradedShares(quantity),
        executionPrice(price),
        executionTime(time(nullptr)),
        tradeID(tradeCounter++) {}
    Trade(Order* buy, 
        Order* sell, 
        double price,
        int quantity, 
        int id, 
        time_t timestamp
    ) : buyOrderID(buy),
        sellOrderID(sell),
        tradedShares(quantity),
        executionPrice(price),
        executionTime(timestamp),
        tradeID(id) {
        if(tradeCounter <= id)
            tradeCounter = id + 1;
    }
    int getTradeID() const { return tradeID; }
    Order* getBuyOrder() const {return buyOrderID; }
    Order* getSellOrder() const {return sellOrderID; }
    double getExecutionPrice() const { return executionPrice; }
    int getTradedShares() const { return tradedShares; }
    time_t getExecutionTime() const { return executionTime; }
    void displayTrade() const {
        cout<<"Trade ID: T"<<tradeID<<endl;
        cout<<"Buy Order: B"<<buyOrderID->getOrderID()<<endl;
        cout<<"Sell Order: S"<<sellOrderID->getOrderID()<<endl;
        cout<<"Execution Price: "<<executionPrice<<endl;
        cout<<"Traded Shares: "<<tradedShares<<endl;
    }
};
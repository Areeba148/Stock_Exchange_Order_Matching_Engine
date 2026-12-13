#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include "userLinkedList.h"
#include "inputHelper.h"
#include "orderManager.h"
using namespace std;

class FileHandler{
    private:
    // Separator Between Data in Files
    char separator = '|';
    // File Paths
    string userFilePath = "data/users.txt";
    string orderFilePath = "data/orders.txt";
    string tradeFilePath = "data/trades.txt";
    
    // Helper Functions
    static int countSeparators(const string &line, char sep){
        int n = 0;
        for(size_t i = 0; i < line.size(); i++) { 
            if(line[i] == sep) {
                n++;
            }
        }
        return n;
    }

    public:
    // Save Users
    void saveUsers(UserLinkedList &users){
        ofstream file(userFilePath, ios::out | ios::trunc);
        if(!file.is_open()){
            printf("Could Not Open File!\n");
            return;
        }
        users.forEach([&](User* user) {
            file<<user->getUserID()<<separator
                <<user->getName()<<separator
                <<user->getPasswordHash()<<separator
                <<user->getSalt()<<separator
                <<fixed<<setprecision(4) 
                <<user->getUserBal()<<"\n";
        });
        file.close();
    }
    // Save Orders
    void saveOrders(OrderManager* manager){
        ofstream file(orderFilePath, ios::out | ios::trunc);
        if(!file.is_open()){
            printf("Could Not Open Orders File!\n");
            return;
        }
        manager->allOrders.forEach([&](Order* order) {
            file <<order->getOrderID()<<separator
                 <<order->getUser()->getUserID()<<separator
                 <<(order->type == OrderType::BUY ? "BUY" : "SELL")<<separator
                 << fixed << setprecision(4) 
                 << order->getPrice() << separator
                 <<order->getShares()<<separator
                 <<order->getRemainingShares()<<separator
                 <<order->getSequenceNumber()<<separator
                 <<order->isActive()<<"\n";
        });
        file.close();
    }
    // Save Trades
    void saveTrades(OrderManager* manager){
        ofstream file(tradeFilePath, ios::out | ios::trunc);
        if(!file.is_open()){
            printf("Could Not Open Trades File!\n");
            return;
        }
        manager->engine->tradelog->forEach([&](Trade* trade) {
            file << trade->getTradeID() << separator
                 << trade->getBuyOrder()->getOrderID() << separator
                 << trade->getSellOrder()->getOrderID() << separator
                 << fixed << setprecision(4) 
                 << trade->getExecutionPrice() << separator
                 << trade->getTradedShares() << separator
                 << trade->getExecutionTime() << "\n";
        });
        file.close();
    }
    // Save All Data
    void saveData(UserLinkedList &users, OrderManager* manager) {
        saveUsers(users);
        saveOrders(manager);
        saveTrades(manager);
    }

    // Load Users
    void loadUsers(UserLinkedList &users){
        ifstream file(userFilePath);
        if(!file.is_open()){
            return;
        }
        string line;
        while(getline(file, line)){
            if(trimString(line).empty()) {
                continue;
            }
            if(countSeparators(line, separator) != 4){
                printf("Skipping Invalid User Data Format: %s\n", line.c_str());
                continue;
            }
            stringstream ss(line);
            string id, name, password, saltStr, balance;
            getline(ss, id, separator);
            getline(ss, name, separator);
            getline(ss, password, separator);
            getline(ss, saltStr, separator);
            getline(ss, balance, separator);
            try{
                int uid = stoi(id);
                unsigned long long s = stoull(saltStr);
                double bal = stod(balance);
                users.push_back(new User(uid, name, password, s, bal));
            } catch(const exception&){
                printf("Skipping Corrupt User Record: %s\n", line.c_str());
            }
        }
        file.close();
    }
    // Load Orders
    void loadOrders(OrderManager* manager, UserLinkedList &users){
        ifstream file(orderFilePath);
        if(!file.is_open()){
            return;
        }
        string line;
        while(getline(file, line)){
            if(trimString(line).empty()) {
                continue;
            }
            if(countSeparators(line, separator) != 7){
                printf("Skipping Invalid Order Data Format: %s\n", line.c_str());
                continue;
            }
            stringstream ss(line);
            string id, userID, type, price, shares, remaining, sequence, active;
            getline(ss, id, separator);
            getline(ss, userID, separator);
            getline(ss, type, separator);
            getline(ss, price, separator);
            getline(ss, shares, separator);
            getline(ss, remaining, separator);
            getline(ss, sequence, separator);
            getline(ss, active, separator);
            try{
                int oid = stoi(id), uid = stoi(userID);
                double p = stod(price);
                int sh = stoi(shares), rem = stoi(remaining), seq = stoi(sequence);
                bool act = stoi(active) != 0;
                if((type != "BUY" && type != "SELL") || p <= 0 || sh <= 0 || rem < 0 || rem > sh) {
                    throw runtime_error("Invalid Values");
                }
                User* owner = nullptr;
                users.forEach([&](User* u){
                    if(owner == nullptr && u->getUserID() == uid) {
                        owner = u;
                    }
                });
                if(owner == nullptr) {
                    throw runtime_error("unknown user");
                }
                OrderType t = (type == "BUY") ? OrderType::BUY : OrderType::SELL;
                manager->restoreOrder(new Order(owner, t, p, sh, oid, seq, rem, act));
            } catch(const exception&){
                printf("Skipping Corrupt Order Record: %s\n", line.c_str());
            }
        }
        file.close();
    }
    // Load Trades
    void loadTrades(OrderManager* manager){
        ifstream file(tradeFilePath);
        if(!file.is_open()) {
            return;
        }
        string line;
        while(getline(file, line)){
            if(trimString(line).empty()) {
                continue;
            }
            if(countSeparators(line, separator) != 5){
                printf("Skipping Invalid Trade Data Format: %s\n", line.c_str());
                continue;
            }
            stringstream ss(line);
            string id, buyID, sellID, price, quantity, timestamp;
            getline(ss, id, separator);
            getline(ss, buyID, separator);
            getline(ss, sellID, separator);
            getline(ss, price, separator);
            getline(ss, quantity, separator);
            getline(ss, timestamp, separator);
            try{
                int tid = stoi(id), qty = stoi(quantity);
                double p = stod(price);
                time_t ts = static_cast<time_t>(stoll(timestamp));
                Order* b = manager->findOrderInAllOrders(stoi(buyID));
                Order* s = manager->findOrderInAllOrders(stoi(sellID));
                if((b == nullptr) || (s == nullptr) || (qty <= 0)){
                    throw runtime_error("Invalid Trade Data");
                }
                manager->engine->tradelog->push_back(new Trade(b, s, p, qty, tid, ts));
            } catch(const exception&){
                printf("Skipping Corrupt Trade Record: %s\n", line.c_str());
            }
        }
        file.close();
    }
    // Load All Data
    void loadData(UserLinkedList &users, OrderManager* manager) {
        loadUsers(users);
        loadOrders(manager, users);
        loadTrades(manager);
    }
};
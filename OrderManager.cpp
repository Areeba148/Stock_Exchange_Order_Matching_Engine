
#include "OrderManager.h"
#include "OrderQueue.h"
#include "HashTable.h"
#include "MatchingEngine.h"

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include "User.h"

using namespace std;

// Constructor
OrderManager::OrderManager() {
    incomingOrders = new OrderQueue();
    orderTable = new HashTable();
    engine = new MatchingEngine();
}

// Destructor
OrderManager::~OrderManager() {
    delete incomingOrders;
    delete orderTable;
    delete engine;

    for (Order* order : allOrders) {
        delete order;
    }

    allOrders.clear();
}

// Restore previously saved order
void OrderManager::restoreOrder(Order* order) {
    if (order == nullptr) {
        return;
    }

    allOrders.push_back(order);

    if (order->isActive() && order->getRemainingShares() > 0) {
        orderTable->insert(order);
    }

    engine->restoreOpenOrder(order);
}

// Place Buy Order
void OrderManager::placeBuyOrder(
    User* user,
    double price,
    int shares
) {
    Order* newOrder =
        new Order(user, OrderType::BUY, price, shares);

    allOrders.push_back(newOrder);
    incomingOrders->enqueue(newOrder);
    orderTable->insert(newOrder);

    processPendingOrders();
}

// Place Sell Order
void OrderManager::placeSellOrder(
    User* user,
    double price,
    int shares
) {
    Order* newOrder =
        new Order(user, OrderType::SELL, price, shares);

    allOrders.push_back(newOrder);
    incomingOrders->enqueue(newOrder);
    orderTable->insert(newOrder);

    processPendingOrders();
}

// Process Pending Orders
void OrderManager::processPendingOrders() {

    while (!incomingOrders->isEmpty()) {

        Order* order = incomingOrders->dequeue();

        engine->processOrder(order);

        if (order->getRemainingShares() == 0) {
            orderTable->remove(order->getOrderID());
        }
    }
}

// Cancel Order
void OrderManager::cancelOrder(Order* order) {

    if (order == nullptr ||
        !order->isActive() ||
        order->getRemainingShares() <= 0) {
        return;
    }

    orderTable->remove(order->getOrderID());
    order->cancelOrder();
}

// Find Order
Order* OrderManager::findOrder(int orderID) {
    return orderTable->search(orderID);
}

// Find Order in All Orders
Order* OrderManager::findOrderInAllOrders(int orderID) {

    for (Order* order : allOrders) {

        if (order->getOrderID() == orderID) {
            return order;
        }
    }

    return nullptr;
}
// Save all orders to file
void OrderManager::saveOrders() {

    ofstream file("orders.txt", ios::out | ios::trunc);

    if (!file.is_open()) {
        cout << "Could Not Open Orders File!" << endl;
        return;
    }

    for (Order* order : allOrders) {

        if (order == nullptr || order->getUser() == nullptr) {
            continue;
        }

        file << order->getOrderID() << "|"
             << order->getUser()->getUserID() << "|"
             << (order->type == OrderType::BUY ? "BUY" : "SELL") << "|"
             << order->getPrice() << "|"
             << order->getShares() << "|"
             << order->getRemainingShares() << "|"
             << order->getSequenceNumber() << "|"
             << order->isActive() << "\n";
    }

    file.close();
}
// Load orders from file
void OrderManager::loadOrders(const vector<User*>& users) {

    ifstream file("orders.txt");

    if (!file.is_open()) {
        return;
    }

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        string id, userID, type, price;
        string shares, remaining, sequence, active;

        if (!getline(ss, id, '|') ||
            !getline(ss, userID, '|') ||
            !getline(ss, type, '|') ||
            !getline(ss, price, '|') ||
            !getline(ss, shares, '|') ||
            !getline(ss, remaining, '|') ||
            !getline(ss, sequence, '|') ||
            !getline(ss, active)) {
            continue;
        }

        try {

            User* owner = nullptr;
            int savedUserID = stoi(userID);

            for (User* user : users) {

                if (user != nullptr &&
                    user->getUserID() == savedUserID) {

                    owner = user;
                    break;
                }
            }

            if (owner == nullptr) {
                continue;
            }

            OrderType orderType =
                (type == "BUY") ? OrderType::BUY : OrderType::SELL;

            Order* order = new Order(
                owner,
                orderType,
                stod(price),
                stoi(shares),
                stoi(id),
                stoi(sequence),
                stoi(remaining),
                stoi(active) != 0
            );

            restoreOrder(order);
        }
        catch (const exception& e) {
            cout << "Invalid Order Record: " << e.what() << endl;
        }
    }

    file.close();
}

#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include "OrderQueue.h"
#include "HashTable.h"
#include "MatchingEngine.h"
#include "User.h"

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

class OrderManager {
private:

public:
    OrderQueue* incomingOrders;
    HashTable* orderTable;
    MatchingEngine* engine;

    std::vector<Order*> allOrders;

    OrderManager() {
        incomingOrders = new OrderQueue();
        orderTable = new HashTable();
        engine = new MatchingEngine();
    }

    ~OrderManager() {
        delete incomingOrders;
        delete orderTable;
        delete engine;

        for (Order* order : allOrders) {
            delete order;
        }

        allOrders.clear();
    }

    void restoreOrder(Order* order) {
        if (order == nullptr) {
            return;
        }

        allOrders.push_back(order);

        if (order->isActive() && order->getRemainingShares() > 0) {
            orderTable->insert(order);
        }

        engine->restoreOpenOrder(order);
    }

    void placeBuyOrder(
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

    void placeSellOrder(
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

    void processPendingOrders() {

        while (!incomingOrders->isEmpty()) {

            Order* order = incomingOrders->dequeue();

            engine->processOrder(order);

            if (order->getRemainingShares() == 0) {
                orderTable->remove(order->getOrderID());
            }
        }
    }

    void cancelOrder(Order* order) {

        if (order == nullptr ||
            !order->isActive() ||
            order->getRemainingShares() <= 0) {
            return;
        }

        orderTable->remove(order->getOrderID());
        order->cancelOrder();
    }

    Order* findOrder(int orderID) {
        return orderTable->search(orderID);
    }

    Order* findOrderInAllOrders(int orderID) {

        for (Order* order : allOrders) {

            if (order->getOrderID() == orderID) {
                return order;
            }
        }

        return nullptr;
    }

    void saveOrders() {

        std::ofstream file("orders.txt", std::ios::out | std::ios::trunc);

        if (!file.is_open()) {
            std::cout << "Could Not Open Orders File!" << std::endl;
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

    void loadOrders(const std::vector<User*>& users) {

        std::ifstream file("orders.txt");

        if (!file.is_open()) {
            return;
        }

        std::string line;

        while (std::getline(file, line)) {

            std::stringstream ss(line);

            std::string id, userID, type, price;
            std::string shares, remaining, sequence, active;

            if (!std::getline(ss, id, '|') ||
                !std::getline(ss, userID, '|') ||
                !std::getline(ss, type, '|') ||
                !std::getline(ss, price, '|') ||
                !std::getline(ss, shares, '|') ||
                !std::getline(ss, remaining, '|') ||
                !std::getline(ss, sequence, '|') ||
                !std::getline(ss, active)) {
                continue;
            }

            try {

                User* owner = nullptr;
                int savedUserID = std::stoi(userID);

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
                    std::stod(price),
                    std::stoi(shares),
                    std::stoi(id),
                    std::stoi(sequence),
                    std::stoi(remaining),
                    std::stoi(active) != 0
                );

                restoreOrder(order);
            }
            catch (const std::exception& e) {
                std::cout << "Invalid Order Record: " << e.what() << std::endl;
            }
        }

        file.close();
    }
};

#endif

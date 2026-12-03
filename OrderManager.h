
#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include <vector>

class User;
class Order;
class OrderQueue;
class HashTable;
class MatchingEngine;

class OrderManager {
private:

public:
    OrderQueue* incomingOrders;
    HashTable* orderTable;
    MatchingEngine* engine;

    std::vector<Order*> allOrders;

    OrderManager();
    ~OrderManager();

    void restoreOrder(Order* order);
void saveOrders();
void loadOrders(const std::vector<User*>& users);

    void placeBuyOrder(
        User* user,
        double price,
        int shares
    );

    void placeSellOrder(
        User* user,
        double price,
        int shares
    );

    void processPendingOrders();

    void cancelOrder(Order* order);

    Order* findOrder(int orderID);

    Order* findOrderInAllOrders(int orderID);
};

#endif

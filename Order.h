
#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <stdexcept>

class User;

enum class OrderType {
    BUY,
    SELL
};

class Order {
private:
    int orderID;
    User* user;

    double price;
    int shares;
    int remainingShares;

    int sequenceNumber;
    bool active;

    static int idCounter;
    static int sequenceCounter;

public:
    OrderType type;

    Order(User* user, OrderType type, double price, int shares)
        : user(user),
          type(type),
          price(price),
          shares(shares),
          sequenceNumber(sequenceCounter++),
          orderID(idCounter++),
          remainingShares(shares),
          active(true) {}

    Order(User* user, OrderType type, double price, int shares,
          int id, int sequence, int remaining, bool isActive)
        : user(user),
          type(type),
          price(price),
          shares(shares),
          sequenceNumber(sequence),
          orderID(id),
          remainingShares(remaining),
          active(isActive) {

        if (idCounter <= id)
            idCounter = id + 1;

        if (sequenceCounter <= sequence)
            sequenceCounter = sequence + 1;
    }

    bool isActive() const {
        return active == true;
    }

    void reduceShares(int decShares) {
        if (decShares > remainingShares || decShares <= 0) {
            throw std::runtime_error(
                "Reduced Share Amount must not be greater than Remaining Shares!"
            );
        }
        remainingShares -= decShares;
    }

    void cancelOrder() {
        active = false;
    }

    void displayOrder() const {
        std::cout << "Order ID: "
                  << (type == OrderType::BUY ? "B" : "S")
                  << orderID << std::endl;

        std::cout << "Type: "
                  << (type == OrderType::BUY ? "BUY" : "SELL")
                  << std::endl;

        std::cout << "Price: " << price << std::endl;
        std::cout << "Original Shares: " << shares << std::endl;
        std::cout << "Remaining Shares: " << remainingShares << std::endl;
    }

    int getOrderID() const { return orderID; }
    double getPrice() const { return price; }
    int getRemainingShares() const { return remainingShares; }
    int getSequenceNumber() const { return sequenceNumber; }
    int getShares() const { return shares; }
    User* getUser() const { return user; }
};

#endif

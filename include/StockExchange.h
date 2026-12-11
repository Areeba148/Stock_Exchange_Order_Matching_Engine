#pragma once
#include <iostream>
#include "User.h"
#include "InputHelper.h"
#include "OrderManager.h"
using namespace std;

class StockExchange {
private:
    OrderManager* manager;
public:
    StockExchange() { manager = new OrderManager(); }
    ~StockExchange() { delete manager; }
    StockExchange(const StockExchange&) = delete;
    StockExchange& operator=(const StockExchange&) = delete;

    void displayOpenOrders() { manager->orderTable->display(); }

    void displayTradeHistory() {
        if (manager->engine->tradeLog->isEmpty()) {
            cout << "No trades yet.\n";
            return;
        }
        manager->engine->tradeLog->display();
    }

    void displayMenu(User* user) {
        int ch;
        do {
            cout << "\n=== Welcome " << user->getName() << " ===\n";
            cout << "Balance: " << user->getUserBal() << "\n";
            cout << "1. Deposit\n2. Withdraw\n3. Create a Buy Order\n"
                << "4. Create a Sell Order\n5. Display Open Orders\n"
                << "6. Display Trade History\n7. Cancel Order\n"
                << "8. Search Order by ID\n9. Logout\n";
            ch = readInt("Enter Choice: ", 1, 9);

            switch (ch) {
            case 1: {
                double amount = readAmount("Enter Amount to Deposit: ");
                if (user->userDeposit(amount)) cout << amount << " Deposited!\n";
                else cout << "Deposit failed!\n";
                break;
            }
            case 2: {
                double amount = readAmount("Enter Amount to Withdraw: ");
                if (user->userWithdraw(amount)) cout << amount << " Withdrawn!\n";
                else cout << "Insufficient Funds!\n";
                break;
            }
            case 3: {
                double price = readAmount("Enter Price: ");
                int shares = readInt("Enter Shares: ", 1, 1000000);
                manager->placeBuyOrder(user, price, shares);
                cout << "Buy order placed.\n";
                break;
            }
            case 4: {
                double price = readAmount("Enter Price: ");
                int shares = readInt("Enter Shares: ", 1, 1000000);
                manager->placeSellOrder(user, price, shares);
                cout << "Sell order placed.\n";
                break;
            }
            case 5:
                displayOpenOrders();
                break;
            case 6:
                displayTradeHistory();
                break;
            case 7: {
                int id = readInt("Enter Order ID: ", 1, 2000000000);
                Order* o = manager->findOrder(id);
                if (o == nullptr) {
                    cout << "Order Not Found!\n";
                }
                else {
                    o->displayOrder();
                    manager->cancelOrder(o);
                    cout << "Order Cancelled\n";
                }
                break;
            }
            case 8: {
                int id = readInt("Enter Order ID: ", 1, 2000000000);
                Order* o = manager->findOrder(id);
                if (o == nullptr) {
                    cout << "Order Not Found!\n";
                }
                else {
                    cout << "Order Found!\n";
                    o->displayOrder();
                }
                break;
            }
            case 9:
                cout << "Logged out.\n";
                break;
            }
        } while (ch != 9);
    }
};
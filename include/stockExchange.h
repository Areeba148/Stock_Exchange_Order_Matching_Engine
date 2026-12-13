#pragma once
#include <iostream>
#include <cstdio>
#include "userLinkedList.h"
#include "inputHelper.h"
#include "orderManager.h"
#include "fileHandler.h"
// #include "hashTable.h"
using namespace std;

class StockExchange{
    private:
    OrderManager* manager;
    FileHandler fileHandler;
    public:
    // Constructor
    StockExchange(){ manager = new OrderManager(); }
    // Destructor
    ~StockExchange(){ delete manager; }
    // Stock Exchange Main Menu
    void displayMenu(User* &loggedInUser, UserLinkedList &users){
        printf("\n===Welcome %s===\n", loggedInUser->getName().c_str());
        printf("\n===Balance: %f===\n", loggedInUser->getUserBal());
        int ch, shares, searchOID;
        double amount, price;
        do{
            printf("1. Deposit\n");
            printf("2. Withdraw\n");
            printf("3. Check Balance\n");
            printf("4. Create a Buy Order\n");
            printf("5. Create a Sell Order\n");
            printf("6. Display Open Orders\n");
            printf("7. Display My Open Orders\n");
            printf("8. Display Trade History\n");
            printf("9. Cancel Order\n");
            printf("10. Search Order by ID\n");
            printf("11. Log Out\n");
            ch = readInt("Enter Choice: ", 1, 11);
            switch (ch){
            case 1:
                amount = enterAmount("Enter Amount to Deposit: ");
                try{
                    loggedInUser->userDeposit(amount);
                    printf("%.4f Deposited! \nBalance: %.4f\n", amount, loggedInUser->getUserBal());
                    saveData(users);
                } catch(const runtime_error &e){
                    printf("Error Occured: %s", e.what());
                }
                break;
            case 2:
                amount = enterAmount("Enter Amount to Withdraw: ");
                try{
                    loggedInUser->userWithdraw(amount);
                    printf("%.4f Withdrawn! \nBalance: %.4f\n", amount, loggedInUser->getUserBal());
                    saveData(users);
                } catch(const runtime_error &e){
                    printf("Error Occured: %s", e.what());
                }
                break;
            case 3:
                printf("Current Balance: %.4f\n", loggedInUser->getUserBal());
                break;
            case 4:
                enterPrice(price);
                enterShares(shares);
                manager->placeBuyOrder(loggedInUser, price, shares);
                printf("Buy Order Placed!\n");
                saveData(users);
                break;
            case 5:
                enterPrice(price);
                enterShares(shares);
                manager->placeSellOrder(loggedInUser, price, shares);
                printf("Sell Order Placed!\n");
                saveData(users);
                break;
            case 6:
                displayOpenOrders();
                break;
            case 7:
                manager->orderTable->displayUserOrders(loggedInUser);
                break;
            case 8:
                displayTradeHistory();
                break;
            case 9: {
                searchOID = readInt("Enter Order ID (Digits Only): ", 0);
                Order* o = manager->findOrder(searchOID);
                if((o == nullptr) || (o->getUser() != loggedInUser)){
                    printf("Order Not Found!\n");
                } else if(manager->cancelOrder(o)){
                    printf("Order Cancelled\n");
                    saveData(users);
                } else {
                    printf("Order could not be cancelled.\n");
                }
                break;
            }
            case 10: {
                searchOID = readInt("Enter Order ID (Digits Only): ", 0);
                Order* searchOrder = manager->findOrder(searchOID);
                if((searchOrder == nullptr) || (searchOrder->getUser() != loggedInUser)){
                    printf("Order Not Found!\n");
                } else {
                    printf("Order Found!\n");
                    searchOrder->displayOrder();
                }
                break;
            }
            case 11:
                printf("Logging Out...\n");
                loggedInUser = nullptr;
                break;
            default:
                printf("Invalid Option! Try Again\n");
                break;
            }
        }while(ch != 11);
    }
    // Display All Open Orders 
    void displayOpenOrders(){ manager->orderTable->display(); }
    // Display Trade Logs
    void displayTradeHistory(){ manager->engine->tradelog->display(); }
    // Load & Save Methods
    void loadData(UserLinkedList &users){ fileHandler.loadData(users, manager); }
    void saveData(UserLinkedList &users){ fileHandler.saveData(users, manager); }
};
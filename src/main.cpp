#include <iostream>
#include <cstdlib>
#include "../include/userLinkedList.h"
#include "../include/stockExchange.h"
#include "../include/mainMenu.h"
using namespace std;

int main(){
    // Seed Random Number Generator
    srand(static_cast<unsigned int>(time(nullptr)));
    UserLinkedList users;
    // Independent Scope to Ensure Destructor is Called Before Program Exit
    {
        StockExchange exchange;
        exchange.loadData(users);
        mainMenu(exchange, users);
        exchange.saveData(users);
    }
    users.destruct();
    return 0;
}

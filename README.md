# Stock Exchange Order Matching Engine (SEOME)

A console-based stock exchange simulator written in C++ for a **Data Structures** course. Users create accounts, place BUY and SELL orders, and the engine automatically matches compatible orders using **heaps, a queue, a hash table and linked lists**. All data is saved to text files and restored on the next run.

> **Constraint:** no STL containers (`vector`, `list`, `queue`, `map`, ...) are used. Every data structure is implemented by hand.

---

## Table of Contents

1. [Features](#1-features)
2. [Project Structure](#2-project-structure)
3. [Team Responsibilities](#3-team-responsibilities)
4. [Architecture](#4-architecture)
5. [Data Structures](#5-data-structures)
6. [How Matching Works](#6-how-matching-works)
7. [Password Security](#7-password-security)
8. [Persistence (Files)](#8-persistence-files)
9. [Memory Ownership](#9-memory-ownership)
10. [Building and Running](#10-building-and-running)
11. [Using the Program](#11-using-the-program)
12. [Test Scenarios](#12-test-scenarios)
13. [Troubleshooting](#13-troubleshooting)
14. [Known Limitations](#14-known-limitations)
15. [Git Workflow](#15-git-workflow)

---

## 1. Features

- Account Creation and Login (passwords stored as **Salted Hashes**)
- Deposit, Withdraw and Balance Check
- Place **BUY** and **SELL** limit orders
- Automatic Matching with **price-time priority** (best price first, then FIFO)
- **Partial fills** and **multiple matches** from a single order
- Self-Trade Prevention (a user's order never matches their own)
- View Open Orders, your own open orders and the trade history
- Search an order by ID and cancel your own open orders
- Full Persistence: users, orders and trades survive restarts, with no duplicate trades on reload

---

## 2. Project Structure

```
StockExchange/
├── include/                Header files (class definitions)
│   ├── account.h
│   ├── fileHandler.h
│   ├── hashTable.h
│   ├── inputHelper.h
│   ├── mainMenu.h
│   ├── matchingEngine.h
│   ├── order.h
│   ├── orderHeap.h
│   ├── orderLinkedList.h
│   ├── orderManager.h
│   ├── orderQueue.h
│   ├── passwordHash.h
│   ├── stockExchange.h
│   ├── trade.h
│   ├── tradeLog.h
│   ├── user.h
│   └── userLinkedList.h
│
├── src/                    Source files
│   ├── main.cpp            Entry point
│   ├── user.cpp            Static member definition (User::userCounter)
│   ├── order.cpp           Static member definitions (Order::idCounter, sequenceCounter)
│   └── trade.cpp           Static member definition (Trade::tradeCounter)
│
├── data/                   Saved data (created and rewritten by the program)
│   ├── users.txt
│   ├── orders.txt
│   ├── trades.txt
│   └── rawUserData.txt     User Data without Hashed Passwords and Salt
│
├── run.bat                 Build and run on Windows (Double-Click)
└── README.md
```

Classes are defined inside their headers. Only the **static data members** are defined in `.cpp` files, so each one exists exactly once in the program.

---

## 3. Team Responsibilities

| Member | Classes / Parts |
|---|---|
| **Hassaan** | `MatchingEngine`, `Trade`, `TradeLog`, `OrderHeap`, FNV-1a Salted Hashing, `FileHandler` Trade Save & Load, Final Integration |
| **Jannat** | `User`, `Account`, `UserLinkedList`, `OrderLinkedList`, `StockExchange`, Global Functions (menus, login, account creation, input helpers), `FileHandler` User Save & Load |
| **Areeba** | `Order`, `OrderType`, `HashTable`, `OrderManager`, `OrderQueue`, `FileHandler` Order Save & Load |

Each member works in their own branch and the final code is integrated into `main`.

---

## 4. Architecture

| Class | Responsibility |
|---|---|
| `Account` | Holds a balance. Validates deposits and withdrawals (positive amounts, no overdraft). |
| `User` | User ID, username, password hash, salt and `Account`. Static counter for unique IDs. Has a normal constructor and a restoring constructor. |
| `UserLinkedList` | Linked list that owns all `User` objects. |
| `Order` | One BUY or SELL order: ID, owner, price, original and remaining shares, sequence number, active flag. Static counters for IDs and sequence numbers. |
| `Trade` | One executed trade: ID, buy and sell order pointers, execution price, shares quantity, timestamp. |
| `TradeLog` | Linked list that owns all `Trade` objects. |
| `OrderQueue` | Linked queue of incoming orders. Also used temporarily by the engine to set aside a user's own orders. |
| `OrderHeap` | Array-based heap. One instance is the BUY max-heap, another is the SELL min-heap. |
| `HashTable` | Order lookup by ID using separate chaining. Holds **open** orders only. |
| `MatchingEngine` | Owns both heaps and the `TradeLog`. Matches incoming orders, handles partial fills and records trades. |
| `OrderLinkedList` | Linked list that owns **every** `Order` ever created. |
| `OrderManager` | Coordinates the queue, hash table, engine and order list. Creates, processes, finds and cancels orders. |
| `FileHandler` | Saves and loads users, orders and trades (`\|` separated text files). |
| `StockExchange` | Top-level coordinator. Owns the `OrderManager` and `FileHandler` and runs the logged-in user menu. |

**Global functions:** `main`, `mainMenu`, `createAccount`, `login`, plus the helpers `toLower`, `trimString`, `readInt`, `readDouble`, `roundTo4`, `enterPrice`, `enterShares`, `enterAmount`, `minimum`, `swapItems`, `generateSalt`, `hashPassword`.

---

## 5. Data Structures

| Data structure | Used for | Notes |
|---|---|---|
| **Max-heap** | Resting BUY orders | Highest price first; equal prices by lowest sequence number (FIFO) |
| **Min-heap** | Resting SELL orders | Lowest price first; equal prices by lowest sequence number (FIFO) |
| **Dynamic array** | Inside `OrderHeap` | Starts at capacity 10 and doubles when full |
| **Queue (linked)** | Incoming orders | FIFO. Orders are enqueued on placement and dequeued for matching |
| **Hash table** | Order lookup / cancellation | 100 buckets, `orderID % 100`, separate chaining |
| **Linked list** | Trade log | Stores executed trades |
| **Linked list** | All orders | Used for saving and for reconnecting trades on load |
| **Linked list** | All users | Used for login and saving |

| Operation | Complexity |
|---|---|
| Heap insert / remove top | O(log n) |
| Peek best order | O(1) |
| Hash table search / insert / remove | O(1) average |
| Queue enqueue / dequeue | O(1) |
| Append to trade log | O(1) |
| Find order in all-orders list, user lookup | O(n) |

---

## 6. How Matching Works

Every new order goes through the incoming **queue**, then the `MatchingEngine` processes it.

**Incoming BUY order**

1. Look at the best (lowest-priced) SELL order in the sell heap.
2. If the BUY price is lower than that SELL price, stop matching.
3. Inactive (cancelled) orders at the top are discarded.
4. Orders belonging to the same user are set aside (self-trade prevention) and put back afterwards.
5. Otherwise remove the SELL order and trade `min(buyRemaining, sellRemaining)` shares at the **resting SELL order's price**.
6. Reduce both orders. If the SELL order still has shares, put it back in the heap; if it is fully filled, remove it from the hash table.
7. Repeat while the BUY order has shares left. Any remainder is inserted into the buy heap.

An incoming **SELL** order works the same way in reverse against the buy heap.

**Rules to remember**

- The execution price is always the price of the order that was **already resting** in the book.
- At equal prices the **earlier order (lower sequence number)** goes first.
- Cancelled orders are removed from the hash table immediately but stay in the heap until they reach the top (**lazy deletion**), where they are skipped. They can never execute.
- A fully filled order becomes inactive and disappears from the open-order lookup.
- Loading saved orders **never runs the matching algorithm** again, so no duplicate trades are created.

**Example**

| Step | Action | Result |
|---|---|---|
| 1 | User A places BUY 10 @ $100 | No SELL orders, so it rests in the buy heap |
| 2 | User B places SELL 5 @ $95 | $100 >= $95: **trade of 5 shares at $100** (resting BUY's price) |
| 3 | Result | A's BUY has 5 shares left and stays in the heap. B's SELL is fully filled |

---

## 7. Password Security

Passwords are never stored as plain text.

1. When an account is created, a random **64-bit salt** is generated (`generateSalt`).
2. The stored value is `FNV-1a(salt + ":" + password)` (`hashPassword`).
3. At login the typed password is hashed with that user's salt and compared to the stored hash (`User::checkPassword`).

The salt means two users with the same password get different hashes. `srand()` is seeded once at the start of `main()`.

> FNV-1a is a simple, fast, non-cryptographic hash chosen for teaching purposes. Real systems use slow purpose-built functions such as bcrypt, scrypt or Argon2.

---

## 8. Persistence (Files)

Three text files in `data/`, using `|` as the separator. Pointers are saved as IDs and reconnected on load.

| File | Format |
|---|---|
| `users.txt` | `userID\|username\|passwordHash\|salt\|balance` |
| `orders.txt` | `orderID\|userID\|BUY or SELL\|price\|shares\|remainingShares\|sequenceNumber\|active` |
| `trades.txt` | `tradeID\|buyOrderID\|sellOrderID\|price\|quantity\|timestamp` |

Prices and balances are saved with 4 decimal places, and input is rounded to 4 decimals so values survive a reload unchanged.

**Load order**

1. Load **users**.
2. Load **orders**, reconnecting each to its `User`. Active orders with remaining shares go straight into the matching heap and the hash table.
3. Load **trades**, reconnecting each to its buy and sell `Order`.

The static ID counters (`userCounter`, `idCounter`, `sequenceCounter`, `tradeCounter`) are advanced during loading so new records always get fresh IDs.

Malformed or blank lines are skipped with a warning. Because the files are rewritten on every save, a skipped line is permanently dropped.

The files are saved after every action that changes data (deposit, withdraw, order placement, cancel, account creation) and again on exit.

---

## 9. Memory Ownership

```
main()
 ├── UserLinkedList            owns User objects (and each User's Account)
 └── StockExchange
      └── OrderManager
           ├── OrderQueue      owns queue nodes only
           ├── HashTable       owns hash nodes only
           ├── MatchingEngine
           │    ├── OrderHeap (buy)   owns its array only
           │    ├── OrderHeap (sell)  owns its array only
           │    └── TradeLog          owns Trade objects and list nodes
           └── OrderLinkedList  owns all Order objects
```

Destruction order matters because `Order` and `Trade` hold raw pointers to other objects:

1. `OrderManager` destroys the queue, hash table and engine (with the trade log) **before** deleting the `Order` objects.
2. `StockExchange` is created inside its own block in `main()`, so it and all its orders are destroyed **before** the users are deleted.

---

## 10. Building and Running

### Requirements

- A C++ compiler with **C++17** support (`g++` from MinGW-w64 on Windows, or GCC/Clang on Linux/macOS)
- `g++` must be on your `PATH` (check with `g++ --version`)

### Windows: `run.bat` (double-click)

`run.bat` in the project root (next to `include/` and `src/`):

```bat
@echo off
cd /d "%~dp0"
if not exist data mkdir data

echo Compiling...
g++ -std=c++17 -Iinclude src\*.cpp -o StockExchange.exe
if errorlevel 1 (
    echo.
    echo BUILD FAILED. Fix the errors above.
    pause
    exit /b 1
)

echo Build OK. Running...
echo.
StockExchange.exe
echo.
pause
```

Double-Click `run.bat`. It compiles every file in `src/` together, so the static member definitions are linked, creates the `data/` folder if missing, runs the program and keeps the window open at the end.

### Manual build

From the project root (`StockExchange/`):

```
g++ -std=c++17 -Iinclude src/*.cpp -o StockExchange
```

Run it with `StockExchange.exe` on Windows or `./StockExchange` on Linux/macOS.

| Flag | Meaning |
|---|---|
| `-std=c++17` | Use the C++17 standard |
| `-Iinclude` | Look for headers in `include/`, so `#include "user.h"` works |
| `src/*.cpp` | Compile **all** source files together (required for the static members) |
| `-Wall` | Show all common warnings (optional, removed for now) |

> **Always run the program from the project root.** The files are opened as `data/users.txt`, `data/orders.txt` and `data/trades.txt`, which are relative to the current directory. The `data/` folder must exist; `ofstream` will not create it.

---

## 11. Using the Program

### Start menu

```
1. Login
2. Create Account
3. Exit
```

Usernames are case-insensitive, must be unique and cannot contain `|`. Passwords cannot be empty or contain `|`. The initial balance can be `0`.

### User menu

```
 1. Deposit               
 2. Withdraw              
 3. Check Balance         
 4. Create a Buy Order   
 5. Create a Sell Order  
 6. Display Open Orders
 7. Display My Orders
 8. Display Trade History
 9. Cancel Order
 10. Search Order by ID
 11. Log Out
```

- Orders are displayed as `B101` / `S102`, but when searching or cancelling enter **digits only** (`101`).
- You can only cancel **your own** open orders.
- Price is limited to 0.0001 - 1,000,000 and shares to 1 - 1,000,000.
- All numeric input is validated, so letters or empty input simply re-prompt.
- Searching, cancelling and "My Orders" cover **open** orders only. Filled and cancelled orders are not in the hash table.

---

## 12. Test Scenarios

| # | Scenario | Expected result |
|---|---|---|
| 1 | BUY 10 @ 100, then another user SELL 10 @ 95 | 10 shares traded at **$100** (resting BUY's price). If the SELL was placed first, the price would be $95 |
| 2 | BUY 10 @ 100, then SELL 5 @ 95 | 5 shares traded, BUY keeps 5 remaining |
| 3 | Resting SELL 3 @ 90 and SELL 4 @ 95, then BUY 10 @ 100 | Two trades (3 @ 90, 4 @ 95), BUY keeps 3 remaining |
| 4 | BUY 10 @ 90, SELL 10 @ 100 | No trade, both stay open |
| 5 | Two SELLs at the same price, then a matching BUY | The earlier SELL is matched first |
| 6 | Place an order, cancel it | It disappears from open orders and never executes |
| 7 | Fully execute an order | It no longer appears in open-order display or search |
| 8 | Do the above, exit, run again | Users, balances, open orders and trade history are restored; no new trades appear |

Use two different accounts for matching tests. A user's own orders never match each other.

---

## 13. Troubleshooting

| Problem | Cause / Fix |
|---|---|
| `'g++' is not recognized` | The compiler is not on `PATH`. Add MinGW's `bin` folder to `PATH` and reopen the terminal |
| `undefined reference to Trade::tradeCounter` (or `Order::idCounter`, `User::userCounter`) | The `.cpp` holding the static definition was not compiled. Build with `src/*.cpp`, not just `main.cpp` |
| `multiple definition of ...` | A static member is defined twice (for example in both `main.cpp` and a `.cpp` file, or in a header). Keep exactly one definition |
| `No such file or directory` on an `#include` | Missing `-Iinclude`, or the filename case does not match the real file |
| `-Wreorder` warnings | Harmless. Initializer lists are in a different order from the member declarations. Reorder them to match to silence it |
| Nothing is saved / loaded | The program was not started from the project root, or `data/` does not exist |
| `Skipping Invalid ... Data Format` on start | A data line is malformed or from an older file format. Fix or delete that line (or the file) |

---

## 14. Known Limitations

- **No money settlement.** Trades do not change balances, and BUY orders do not check available funds. Deposits and withdrawals are independent of trading.
- **No share holdings.** Users can place SELL orders without owning shares.
- Open-order display and trade history show **all users'** data, not only the logged-in user's.
- Trade history is stored and displayed **oldest first**.
- FNV-1a is not a production-grade password hash.
- The order list and user list are searched linearly (O(n)).

---

## 15. Git Workflow

Each member develops in their own branch and the code is integrated into `main`.

```
git clone <repo-url>
cd <repo-folder>
git checkout -b <your-branch>
git add .
git commit -m "Describe your change"
git push -u origin <your-branch>
```

Suggested `.gitignore`:

```
*.exe
StockExchange
```
# Stock Exchange Order Matching Engine

A simple command-line (CLI) simulation of a stock exchange. It takes buy and sell requests for company shares, matches them when the price is suitable, and keeps a record of every deal while the program is running.

> This is a learning project. It is not connected to a real stock exchange and uses no real money.

## Problem

Matching buyers and sellers by hand is slow and error-prone once requests pile up. The engine solves these problems:

- Finding the buyer with the highest price and the seller with the lowest price.
- Treating people with the same price fairly.
- Completing only part of a request when needed.
- Finding or cancelling a request quickly.
- Keeping different companies' requests separate.
- Keeping a correct record of all deals.

## How It Works

Every company has its own list of waiting buyers and sellers. When a new request arrives, the engine checks whether someone on the other side agrees on the price. If yes, the deal is done. If not, the request waits in the list.

### Matching Rules

1. The buyer with the **highest** price goes first.
2. The seller with the **lowest** price goes first.
3. At the same price, whoever came **first** goes first.
4. A deal happens only if the buyer's price is **equal to or more than** the seller's price.
5. The deal is made at the price of the request that was **already waiting**.

### Example

Sara has a waiting request to sell 6 shares at Rs. 100 each. Ali then wants to buy 10 shares and can pay up to Rs. 110 each.

- Ali buys 6 shares from Sara at Rs. 100 each (Sara's price, since she was waiting first).
- Sara's request is complete.
- Ali's remaining 4 shares wait for another seller.

## Features

| Feature | Description |
|---|---|
| Add a company | Add a company whose shares can be traded |
| Buy request | Enter company, number of shares, and the highest price you will pay |
| Sell request | Enter company, number of shares, and the lowest price you will accept |
| Automatic matching | Buyers and sellers are matched by the program |
| Partial completion | Unmatched shares of a request keep waiting |
| Cancel a request | Remove a request or its remaining part |
| Search a request | Check the details and status of a request |
| View waiting requests | See waiting buyers and sellers ordered by price |
| View deal history | See all completed deals in order |

## Usage

The program shows a menu in the command line. Type the number of an option, then enter the details it asks for. The result is shown on screen.

The menu looks like this:

```
1. Add Stock Symbol
2. Place Buy Order
3. Place Sell Order
4. Cancel Order
5. Search Order
6. Show Order Book
7. Show Trade Log
0. Exit
```

1. Add a company (stock symbol) first.
2. Enter a buy or sell request. The program gives it an order ID.
3. The program checks for a match and completes the deal if possible.
4. View the order book, search, or cancel requests when needed.
5. View the trade log to see all completed deals.

## Data Structures Used

We made all data structures ourselves using `struct`, pointers, and `new`/`delete`. We did not use `vector`, `map`, or any other ready-made container.

| Data structure | Where we use it |
|---|---|
| Max-heap | Waiting buyer prices, highest price on top |
| Min-heap | Waiting seller prices, lowest price on top |
| Queue (linked list) | Requests at the same price, first come first served |
| Hash table | Find a request by its ID, and find a price level by price |
| Linked list | Order books of the companies, and the history of deals |

Each company has its own order book. The heaps keep one entry for each price, and each price has its own queue of requests.

## How to Build and Run

The code is in the `src` folder. We used g++ with C++11 or newer, so you need a C++ compiler such as g++ installed. Run the commands below from the project folder.

Build the main program:

```
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp src/heap.cpp src/orders.cpp src/book.cpp src/engine.cpp src/display.cpp -o engine.exe
```

Build the test program:

```
g++ -std=c++11 -Wall -Wextra -pedantic src/tests.cpp src/heap.cpp src/orders.cpp src/book.cpp src/engine.cpp src/display.cpp -o tests.exe
```

To run the program:

```
engine.exe
```

To run the tests:

```
tests.exe
```

The tests print `ALL TESTS PASSED` at the end when everything works.

### Source Files

| File | What it does |
|---|---|
| `structs.h` | All the structs and function prototypes |
| `heap.cpp` | Heap of price levels (max-heap for buyers, min-heap for sellers) |
| `orders.cpp` | Order table, order queue, level table, and trade log |
| `book.cpp` | Order books and price levels |
| `engine.cpp` | Matching and cancel |
| `display.cpp` | Printing and checks |
| `main.cpp` | Menu and input |
| `tests.cpp` | Test program |

### How Prices and Input Work

- A price like Rs. 50.25 is typed as `50.25` (up to 2 decimals). We save it as paisa, so it is stored as `5025`.
- A symbol (company name) is 1 to 15 letters or digits. It is changed to uppercase.
- A quantity is 1 to 1000000.
- The maximum price is Rs. 1000000.

## Objectives

- Match buyers and sellers automatically and correctly.
- Give everyone a fair turn by price and time.
- Let users search and cancel their requests.
- Keep a record of all completed deals.
- Be easy to use.

## Scope and Limitations

- Simulation only. No real stock exchange, no real money.
- No user accounts, so a buyer can trade with their own sell request.
- Data is kept in memory only and is lost when the program is closed.

## Expected Outcome

A working CLI program that matches buyers and sellers fairly, handles partial and cancelled requests, and shows the record of deals. It also helps in understanding how buying and selling works in a stock exchange.

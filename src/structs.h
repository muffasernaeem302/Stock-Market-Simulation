// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// structs.h: all structs, constants and function prototypes.
// Every other file includes this file.

#ifndef STRUCTS_H
#define STRUCTS_H

#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

// ---------- constants ----------

// side of an order
const int BUY = 0;
const int SELL = 1;

// limits and sizes
const int SYMBOL_SIZE = 16;                // 15 letters + the end character
const int HEAP_SIZE = 1000;                // waiting orders on one side of one stock
const int HASH_SIZE = 101;                 // number of buckets in the order id table

// ---------- structs ----------

// one order (price is saved in paisa, Rs. 50.25 is 5025)
struct Order
{
    int id;
    int side;
    long long price;
    int qty;
    int remaining;
    char symbol[SYMBOL_SIZE];
};

// heap of waiting orders (max-heap for buyers, min-heap for sellers)
struct Heap
{
    Order *items[HEAP_SIZE];
    int size;
    bool isMaxHeap;
};

// order book of one stock
struct OrderBook
{
    char symbol[SYMBOL_SIZE];
    Heap bids;
    Heap asks;
    OrderBook *next;
};

// one completed trade
struct Trade
{
    int tradeId;
    int buyId;
    int sellId;
    int qty;
    long long price;
    char symbol[SYMBOL_SIZE];
    Trade *next;
};

// linked list of all trades
struct TradeLog
{
    Trade *head;
    Trade *tail;
    int count;
};

// one node of the order id table (it only points to the order, the heap owns it)
struct HashNode
{
    Order *order;
    HashNode *next;
};

// the whole engine
struct Engine
{
    OrderBook *books;
    HashNode *table[HASH_SIZE];
    TradeLog log;
    int nextOrderId;
    int nextTradeId;
};

// ---------- heap.cpp ----------
void initHeap(Heap *h, bool isMax);
bool isBetter(Heap *h, Order *a, Order *b);          // price first, then the smaller id
void siftUp(Heap *h, int i);
void siftDown(Heap *h, int i);
bool heapPush(Heap *h, Order *o);                    // false if the heap is full
void heapPop(Heap *h);                               // removes the top order (not deleted)
Order *heapTop(Heap *h);                             // NULL if empty

// ---------- orders.cpp ----------
void initTable(Engine *e);
void tableAdd(Engine *e, Order *o);                  // call after the order is waiting in a heap
void tableRemove(Engine *e, int id);                 // call before the order is deleted
void freeTable(Engine *e);                           // frees the nodes only, not the orders
Order *findOrder(Engine *e, int id);                 // NULL if not found or already filled

void initLog(TradeLog *log);
void addTrade(TradeLog *log, int tradeId, const char *symbol, int buyId, int sellId, int qty, long long price);
void freeLog(TradeLog *log);

// ---------- book.cpp ----------
OrderBook *findBook(Engine *e, const char *symbol);  // NULL if not found
bool addBook(Engine *e, const char *symbol);         // false if empty, too long or already there
void freeBooks(Engine *e);                           // frees books and the orders still waiting

// ---------- engine.cpp ----------
void initEngine(Engine *e);
void freeEngine(Engine *e);
bool placeOrder(Engine *e, const char *symbol, int side, long long price, int qty, int *newId);

// ---------- display.cpp ----------
void printPrice(long long paisa);                    // prints like 50.25
const char *sideText(int side);
void showBook(OrderBook *book);
void showOrder(Order *o);
void showTrades(TradeLog *log);

#endif

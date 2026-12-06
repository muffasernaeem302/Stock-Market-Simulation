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

// status of an order
const int ACTIVE = 0;
const int PARTIAL = 1;
const int FILLED = 2;
const int CANCELLED = 3;

// result codes of placeOrder
const int PLACE_OK = 0;
const int BAD_SYMBOL = 1;
const int BAD_PRICE = 2;
const int BAD_QTY = 3;

// result codes of cancelOrder
const int CANCEL_OK = 0;
const int NOT_FOUND = 1;
const int ALREADY_FILLED = 2;
const int ALREADY_CANCELLED = 3;

// limits and sizes
const int SYMBOL_SIZE = 16;                // 15 letters + the end character
const int START_BUCKETS = 64;              // starting size of the order table
const int LEVEL_BUCKETS = 256;             // size of each level table
const long long MAX_PRICE = 100000000LL;   // Rs. 1,000,000 in paisa
const int MAX_QTY = 1000000;

// ---------- structs ----------

struct PriceLevel;
struct OrderBook;

// one order (price is saved in paisa, Rs. 50.25 is 5025)
struct Order
{
    int id;
    int side;
    long long price;
    int qty;
    int remaining;
    long long seq;
    int status;
    Order *prev;           // FIFO queue of the price level
    Order *next;
    Order *nextInBucket;   // chain of the order table
    PriceLevel *level;     // NULL if the order is not waiting
    OrderBook *book;
};

// all waiting orders of one price
struct PriceLevel
{
    long long price;
    Order *head;
    Order *tail;
    int heapIndex;         // position of this level inside its heap
    PriceLevel *nextInBucket;
};

// heap of price levels (max-heap for bids, min-heap for asks)
struct Heap
{
    PriceLevel **items;
    int size;
    int capacity;
    bool isMaxHeap;
};

// hash table: price to price level
struct LevelTable
{
    PriceLevel **buckets;
    int bucketCount;
};

// order book of one stock
struct OrderBook
{
    char symbol[SYMBOL_SIZE];
    Heap bids;
    Heap asks;
    LevelTable bidLevels;
    LevelTable askLevels;
    OrderBook *next;
};

// hash table: order id to order (it owns all orders)
struct OrderTable
{
    Order **buckets;
    int bucketCount;
    int count;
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

// the whole engine
struct Engine
{
    OrderBook *books;
    OrderTable orders;
    TradeLog log;
    int nextOrderId;
    int nextTradeId;
    long long nextSeq;
};

// ---------- heap.cpp ----------
void initHeap(Heap *h, bool isMax);
void freeHeap(Heap *h);                              // frees the items array only
bool isBetter(Heap *h, PriceLevel *a, PriceLevel *b);
void swapItems(Heap *h, int i, int j);               // updates both heapIndex values
void siftUp(Heap *h, int i);
void siftDown(Heap *h, int i);
void heapPush(Heap *h, PriceLevel *level);
void heapRemoveAt(Heap *h, int i);                   // sets removed level heapIndex to -1
PriceLevel *heapTop(Heap *h);                        // NULL if empty
bool checkHeap(Heap *h);                             // true if heap is fine

// ---------- orders.cpp ----------
void initOrderTable(OrderTable *t);
void addOrderToTable(OrderTable *t, Order *o);       // grows the table when needed
Order *findOrder(OrderTable *t, int id);             // NULL if not found
void freeAllOrders(OrderTable *t);                   // deletes every order and the buckets

void queueAppend(PriceLevel *level, Order *o);       // add at the tail
void queueUnlink(PriceLevel *level, Order *o);       // remove from head, middle or tail

void initLevelTable(LevelTable *t);
PriceLevel *findLevel(LevelTable *t, long long price);   // NULL if not found
void addLevelToTable(LevelTable *t, PriceLevel *level);
void removeLevelFromTable(LevelTable *t, PriceLevel *level);   // does not delete the level
void freeLevelTable(LevelTable *t);                  // frees the buckets array only

void initLog(TradeLog *log);
void addTrade(TradeLog *log, int tradeId, const char *symbol, int buyId, int sellId, int qty, long long price);
void freeLog(TradeLog *log);

// ---------- book.cpp ----------
OrderBook *findBook(Engine *e, const char *symbol);  // NULL if not found
bool addBook(Engine *e, const char *symbol);         // false if empty, too long or already there
PriceLevel *getLevel(OrderBook *book, int side, long long price);   // find or create
void removeFromBook(Order *o);                       // takes a waiting order out of its book
void freeBooks(Engine *e);                           // frees books, heaps, levels, level tables

// ---------- engine.cpp ----------
void initEngine(Engine *e);
void freeEngine(Engine *e);
int placeOrder(Engine *e, const char *symbol, int side, long long price, int qty, int *newId);
int cancelOrder(Engine *e, int id);

// ---------- display.cpp ----------
void priceToText(long long paisa, char *out);        // out needs at least 32 characters
const char *statusText(int status);
const char *sideText(int side);
void showBook(OrderBook *book);
void showOrder(Order *o);
void showTrades(TradeLog *log);
bool checkBook(OrderBook *book);                     // true if the book is fine

#endif

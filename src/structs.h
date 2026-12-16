// structs.h : all the structs, constants and function prototypes

#ifndef STRUCTS_H
#define STRUCTS_H

#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;


//  CONSTANTS :

const int BUY = 0;
const int SELL = 1;

const int SYMBOL_SIZE = 16;
const int HEAP_SIZE = 1000;
const int HASH_SIZE = 101;
const int LINE_SIZE = 200;


//  ORDER STRUCTURE :

struct Order
{
    int id;
    int side;
    long long price;
    int qty;
    int remaining;
    char symbol[SYMBOL_SIZE];
};


//  HEAP STRUCTURE :

struct Heap
{
    Order* items[HEAP_SIZE];
    int size;
    bool isMaxHeap;
};


//  ORDER BOOK (one node of the linked list, one for each company) :

struct OrderBook
{
    char symbol[SYMBOL_SIZE];
    Heap bids;
    Heap asks;
    OrderBook* next;
};

struct BookList
{
    OrderBook* head;
    OrderBook* tail;
    int count;
};


//  DEAL HISTORY (linked list) :

struct Deal
{
    int number;
    char symbol[SYMBOL_SIZE];
    int buyerId;
    int sellerId;
    long long price;
    int qty;
    Deal* next;
};

struct DealList
{
    Deal* head;
    Deal* tail;
    int count;
};


//  HASH NODE :

struct HashNode
{
    Order* order;
    HashNode* next;
};


//  Here We created the Structure of the Engine :

struct Engine
{
    BookList books;
    DealList deals;
    int nextOrderId;

    HashNode* hashTable[HASH_SIZE];
};


//  HEAP FUNCTIONS (heap.cpp) :

void initHeap(Heap* h, bool maxHeap);
bool compareOrder(Heap* h, Order* a, Order* b);
void swapOrder(Order*& a, Order*& b);
void heapifyUp(Heap* h, int index);
void heapifyDown(Heap* h, int index);
bool insertHeap(Heap* h, Order* order);
void deleteTop(Heap* h);
Order* getTop(Heap* h);


//  HASH TABLE FUNCTIONS (hashtable.cpp) :

int hashID(int id);
void tableAdd(Engine* e, Order* order);
void tableRemove(Engine* e, int id);
Order* tableFind(Engine* e, int id);
void tableFree(Engine* e);


//  ORDER BOOK AND DEAL LIST FUNCTIONS (book.cpp) :

bool addBook(Engine* e, const char* symbol);
OrderBook* findBook(Engine* e, const char* symbol);
void freeHeap(Heap* h);
void freeBooks(Engine* e);
void addDeal(Engine* e, const char* symbol, int buyerId,
             int sellerId, long long price, int qty);
void showDeals(Engine* e);
void freeDeals(Engine* e);


//  START, MATCH AND FREE FUNCTIONS (match.cpp) :

void initEngine(Engine* e);
void matchOrder(Engine* e, OrderBook* book, Order* order);
void freeEngine(Engine* e);


//  PLACE ORDER FUNCTION (engine.cpp) :

bool placeOrder(Engine* e, const char* symbol,
                int side, long long price,
                int qty, int* newId);


//  SEARCH FUNCTION (search.cpp) :

void showOrder(Engine* e, int id);


//  INPUT FUNCTIONS (input.cpp) :

bool readLine(char line[]);
long long readNumber(const char prompt[]);
long long readPrice();


//  PRINTING FUNCTIONS (display.cpp) :

void printPrice(long long paisa);
void sortOrders(Heap* h, Order** orders, int count);
void showSide(Heap* h);
void showBook(OrderBook* book);

#endif

// book.cpp : linked list of order books (one for each company)
//            and linked list of deals

#include "../structs.h"


//  FIND A COMPANY :
//  checks the nodes one by one, returns NULL if not found

OrderBook* findBook(Engine* e, const char* symbol)
{
    OrderBook* current = e->books.head;

    while(current != NULL)
    {
        if(strcmp(current->symbol, symbol) == 0)
            return current;

        current = current->next;
    }

    return NULL;
}


//  ADD A COMPANY :
//  refuses a wrong name or a copy, links the new node at the end

bool addBook(Engine* e, const char* symbol)
{
    if(strlen(symbol) == 0)
        return false;

    if(strlen(symbol) >= SYMBOL_SIZE)
        return false;

    if(findBook(e, symbol) != NULL)
        return false;

    OrderBook* book = new OrderBook;

    strcpy(book->symbol, symbol);

    initHeap(&book->bids, true);
    initHeap(&book->asks, false);

    book->next = NULL;

    if(e->books.head == NULL)
        e->books.head = book;
    else
        e->books.tail->next = book;

    e->books.tail = book;
    e->books.count++;

    return true;
}


//  FREE THE ORDERS OF ONE HEAP
//  (the heap owns the orders)

void freeHeap(Heap* h)
{
    for(int i = 0; i < h->size; i++)
    {
        delete h->items[i];
    }

    h->size = 0;
}


//  FREE ALL BOOKS :
//  saves the next node before deleting

void freeBooks(Engine* e)
{
    OrderBook* current = e->books.head;

    while(current != NULL)
    {
        OrderBook* next = current->next;

        freeHeap(&current->bids);
        freeHeap(&current->asks);

        delete current;

        current = next;
    }

    e->books.head = NULL;
    e->books.tail = NULL;
    e->books.count = 0;
}


//  ADD A DEAL :
//  links at the end, so the history stays in order

void addDeal(Engine* e, const char* symbol, int buyerId,
             int sellerId, long long price, int qty)
{
    Deal* deal = new Deal;

    e->deals.count++;

    deal->number = e->deals.count;
    strcpy(deal->symbol, symbol);
    deal->buyerId = buyerId;
    deal->sellerId = sellerId;
    deal->price = price;
    deal->qty = qty;
    deal->next = NULL;

    if(e->deals.head == NULL)
        e->deals.head = deal;
    else
        e->deals.tail->next = deal;

    e->deals.tail = deal;
}


//  SHOW ALL DEALS

void showDeals(Engine* e)
{
    if(e->deals.head == NULL)
    {
        cout << "No deals yet." << endl;
        return;
    }

    long long shares = 0;
    long long value = 0;

    cout << "\nDEAL HISTORY" << endl;

    Deal* current = e->deals.head;

    while(current != NULL)
    {
        cout << "Deal " << current->number;
        cout << " | " << current->symbol;
        cout << " | Buyer ID: " << current->buyerId;
        cout << " | Seller ID: " << current->sellerId;
        cout << " | Qty: " << current->qty;
        cout << " | Rs. ";

        printPrice(current->price);

        cout << endl;

        shares = shares + current->qty;
        value = value + current->price * current->qty;

        current = current->next;
    }

    cout << "Deals: " << e->deals.count;
    cout << " | Shares: " << shares;
    cout << " | Total value: Rs. ";

    printPrice(value);

    cout << endl;
}


//  FREE THE DEAL LIST :
//  deletes every deal node

void freeDeals(Engine* e)
{
    Deal* current = e->deals.head;

    while(current != NULL)
    {
        Deal* next = current->next;

        delete current;

        current = next;
    }

    e->deals.head = NULL;
    e->deals.tail = NULL;
    e->deals.count = 0;
}

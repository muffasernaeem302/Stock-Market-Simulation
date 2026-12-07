// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// book.cpp: list of order books.

#include "structs.h"

// find a book by its symbol, NULL if there is none
OrderBook *findBook(Engine *e, const char *symbol)
{
    OrderBook *current = e->books;
    while (current != NULL)
    {
        if (strcmp(current->symbol, symbol) == 0) return current;
        current = current->next;
    }
    return NULL;
}

// make a new book for a stock, false if the symbol is bad or already there
bool addBook(Engine *e, const char *symbol)
{
    int length = strlen(symbol);
    if (length == 0) return false;
    if (length >= SYMBOL_SIZE) return false;
    if (findBook(e, symbol) != NULL) return false;

    OrderBook *book = new OrderBook;
    strcpy(book->symbol, symbol);
    initHeap(&book->bids, true);
    initHeap(&book->asks, false);

    // put the new book at the head of the list
    book->next = e->books;
    e->books = book;
    return true;
}

// delete every order still waiting in a heap
static void deleteHeapOrders(Heap *h)
{
    for (int i = 0; i < h->size; i++)
    {
        delete h->items[i];
    }
    h->size = 0;
}

// free every book and the orders still waiting in it
void freeBooks(Engine *e)
{
    OrderBook *current = e->books;
    while (current != NULL)
    {
        OrderBook *nextBook = current->next;
        deleteHeapOrders(&current->bids);
        deleteHeapOrders(&current->asks);
        delete current;
        current = nextBook;
    }
    e->books = NULL;
}

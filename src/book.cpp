// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// book.cpp: list of order books, price levels and removing orders from a book.

#include "structs.h"

// pick the bid heap for BUY, the ask heap for SELL
static Heap *sideHeap(OrderBook *book, int side)
{
    if (side == BUY)
    {
        return &book->bids;
    }
    return &book->asks;
}

// pick the bid level table for BUY, the ask level table for SELL
static LevelTable *sideTable(OrderBook *book, int side)
{
    if (side == BUY)
    {
        return &book->bidLevels;
    }
    return &book->askLevels;
}

// find a book by its symbol, NULL if there is none
OrderBook *findBook(Engine *e, const char *symbol)
{
    // no symbol given, so there is nothing to look for
    if (symbol == NULL)
    {
        return NULL;
    }

    OrderBook *current = e->books;
    while (current != NULL)
    {
        if (strcmp(current->symbol, symbol) == 0)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// make a new book for a stock, false if the symbol is bad or already there
bool addBook(Engine *e, const char *symbol)
{
    // no symbol given, so we cannot make a book
    if (symbol == NULL)
    {
        return false;
    }

    int length = strlen(symbol);
    if (length == 0)
    {
        return false;
    }
    if (length >= SYMBOL_SIZE)
    {
        return false;
    }
    if (findBook(e, symbol) != NULL)
    {
        return false;
    }

    OrderBook *book = new OrderBook;
    strcpy(book->symbol, symbol);
    initHeap(&book->bids, true);
    initHeap(&book->asks, false);
    initLevelTable(&book->bidLevels);
    initLevelTable(&book->askLevels);

    // put the new book at the head of the list
    book->next = e->books;
    e->books = book;
    return true;
}

// find the level at this price, or make a new one
PriceLevel *getLevel(OrderBook *book, int side, long long price)
{
    Heap *heap = sideHeap(book, side);
    LevelTable *table = sideTable(book, side);

    PriceLevel *level = findLevel(table, price);
    if (level != NULL)
    {
        return level;
    }

    PriceLevel *newLevel = new PriceLevel;
    newLevel->price = price;
    newLevel->head = NULL;
    newLevel->tail = NULL;
    newLevel->heapIndex = -1;
    newLevel->nextInBucket = NULL;

    addLevelToTable(table, newLevel);
    heapPush(heap, newLevel);
    return newLevel;
}

// take a waiting order out of its book
void removeFromBook(Order *o)
{
    if (o->level == NULL)
    {
        return;
    }

    PriceLevel *level = o->level;
    queueUnlink(level, o);
    o->level = NULL;

    // if no order is left at this price, remove the price too
    if (level->head == NULL)
    {
        Heap *heap = sideHeap(o->book, o->side);
        LevelTable *table = sideTable(o->book, o->side);

        heapRemoveAt(heap, level->heapIndex);
        removeLevelFromTable(table, level);
        delete level;
    }
}

// delete every level that is still in a heap
static void deleteHeapLevels(Heap *h)
{
    for (int i = 0; i < h->size; i++)
    {
        delete h->items[i];
    }
}

// free every book, its heaps, its levels and its level tables
void freeBooks(Engine *e)
{
    OrderBook *current = e->books;
    while (current != NULL)
    {
        OrderBook *nextBook = current->next;

        deleteHeapLevels(&current->bids);
        deleteHeapLevels(&current->asks);
        freeHeap(&current->bids);
        freeHeap(&current->asks);
        freeLevelTable(&current->bidLevels);
        freeLevelTable(&current->askLevels);

        delete current;
        current = nextBook;
    }
    e->books = NULL;
}

// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// orders.cpp: search by order id and the trade log.

#include "structs.h"

// ---------- search by id ----------

// look for the id in every order of one heap
static Order *searchHeap(Heap *h, int id)
{
    for (int i = 0; i < h->size; i++)
    {
        if (h->items[i]->id == id) return h->items[i];
    }
    return NULL;
}

// find a waiting order by its id, NULL if it is not there
Order *findOrder(Engine *e, int id)
{
    OrderBook *book = e->books;
    while (book != NULL)
    {
        Order *found = searchHeap(&book->bids, id);
        if (found != NULL) return found;
        found = searchHeap(&book->asks, id);
        if (found != NULL) return found;
        book = book->next;
    }
    return NULL;
}

// ---------- trade log ----------

// make an empty trade log
void initLog(TradeLog *log)
{
    log->head = NULL;
    log->tail = NULL;
    log->count = 0;
}

// add a new trade at the end of the log
void addTrade(TradeLog *log, int tradeId, const char *symbol, int buyId, int sellId, int qty, long long price)
{
    Trade *newTrade = new Trade;
    newTrade->tradeId = tradeId;
    newTrade->buyId = buyId;
    newTrade->sellId = sellId;
    newTrade->qty = qty;
    newTrade->price = price;

    // copy the symbol, keep room for the end character
    strncpy(newTrade->symbol, symbol, SYMBOL_SIZE - 1);
    newTrade->symbol[SYMBOL_SIZE - 1] = '\0';
    newTrade->next = NULL;

    if (log->tail == NULL)
    {
        log->head = newTrade;
    }
    else
    {
        log->tail->next = newTrade;
    }
    log->tail = newTrade;
    log->count++;
}

// delete every trade in the log
void freeLog(TradeLog *log)
{
    Trade *current = log->head;
    while (current != NULL)
    {
        Trade *nextOne = current->next;
        delete current;
        current = nextOne;
    }

    log->head = NULL;
    log->tail = NULL;
    log->count = 0;
}

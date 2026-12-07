// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// orders.cpp: order id table (hash table), search by order id and the trade log.

#include "structs.h"

// ---------- order id table ----------

// find the bucket number of an id
static int bucketOf(int id)
{
    int bucket = id % HASH_SIZE;
    return bucket;
}

// make every bucket empty
void initTable(Engine *e)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        e->table[i] = NULL;
    }
}

// add a waiting order to the table
void tableAdd(Engine *e, Order *o)
{
    int bucket = bucketOf(o->id);
    HashNode *newNode = new HashNode;
    newNode->order = o;
    newNode->next = e->table[bucket];
    e->table[bucket] = newNode;
}

// take an order out of the table (the order itself is not deleted here)
void tableRemove(Engine *e, int id)
{
    int bucket = bucketOf(id);
    HashNode *current = e->table[bucket];
    HashNode *previous = NULL;
    while (current != NULL)
    {
        if (current->order->id == id)
        {
            if (previous == NULL)
            {
                e->table[bucket] = current->next;
            }
            else
            {
                previous->next = current->next;
            }
            delete current;
            return;
        }
        previous = current;
        current = current->next;
    }
}

// delete every node of the table
void freeTable(Engine *e)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        HashNode *current = e->table[i];
        while (current != NULL)
        {
            HashNode *nextNode = current->next;
            delete current;
            current = nextNode;
        }
        e->table[i] = NULL;
    }
}

// ---------- search by id ----------

// find a waiting order by its id, NULL if it is not there
Order *findOrder(Engine *e, int id)
{
    int bucket = bucketOf(id);
    HashNode *current = e->table[bucket];
    while (current != NULL)
    {
        if (current->order->id == id) return current->order;
        current = current->next;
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

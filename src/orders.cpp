// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// orders.cpp: order table, price queue, level table and trade log.

#include "structs.h"

// ---------- order table ----------

// make an empty order table
void initOrderTable(OrderTable *t)
{
    t->bucketCount = START_BUCKETS;
    t->count = 0;
    t->buckets = new Order *[t->bucketCount];

    for (int i = 0; i < t->bucketCount; i++)
    {
        t->buckets[i] = NULL;
    }
}

// make the table twice as big and move every order to its new bucket
static void growOrderTable(OrderTable *t)
{
    int newCount = t->bucketCount * 2;
    Order **newBuckets = new Order *[newCount];

    for (int i = 0; i < newCount; i++)
    {
        newBuckets[i] = NULL;
    }

    // relink every old order, do not copy it
    for (int i = 0; i < t->bucketCount; i++)
    {
        Order *current = t->buckets[i];
        while (current != NULL)
        {
            Order *nextOne = current->nextInBucket;
            int index = current->id % newCount;
            current->nextInBucket = newBuckets[index];
            newBuckets[index] = current;
            current = nextOne;
        }
    }

    delete[] t->buckets;
    t->buckets = newBuckets;
    t->bucketCount = newCount;
}

// add an order to the table, grow it first if it is too full
void addOrderToTable(OrderTable *t, Order *o)
{
    if (t->count + 1 > 2 * t->bucketCount)
    {
        growOrderTable(t);
    }

    int index = o->id % t->bucketCount;
    o->nextInBucket = t->buckets[index];
    t->buckets[index] = o;
    t->count++;
}

// find an order by its id, NULL if it is not there
Order *findOrder(OrderTable *t, int id)
{
    int index = id % t->bucketCount;
    Order *current = t->buckets[index];

    while (current != NULL)
    {
        if (current->id == id)
        {
            return current;
        }
        current = current->nextInBucket;
    }
    return NULL;
}

// delete every order and the bucket array
void freeAllOrders(OrderTable *t)
{
    for (int i = 0; i < t->bucketCount; i++)
    {
        Order *current = t->buckets[i];
        while (current != NULL)
        {
            Order *nextOne = current->nextInBucket;
            delete current;
            current = nextOne;
        }
    }

    delete[] t->buckets;
    t->buckets = NULL;
    t->count = 0;
    t->bucketCount = 0;
}

// ---------- price queue (orders at one price) ----------

// add an order at the tail of the queue
void queueAppend(PriceLevel *level, Order *o)
{
    if (level->tail == NULL)
    {
        level->head = o;
        level->tail = o;
        o->prev = NULL;
        o->next = NULL;
    }
    else
    {
        level->tail->next = o;
        o->prev = level->tail;
        o->next = NULL;
        level->tail = o;
    }
}

// take an order out of the queue (works for head, middle, tail and only order)
void queueUnlink(PriceLevel *level, Order *o)
{
    // join the order before it to the order after it
    if (o->prev != NULL)
    {
        o->prev->next = o->next;
    }
    else
    {
        level->head = o->next;
    }

    if (o->next != NULL)
    {
        o->next->prev = o->prev;
    }
    else
    {
        level->tail = o->prev;
    }

    o->prev = NULL;
    o->next = NULL;
}

// ---------- level table (price to price level) ----------

// make an empty level table
void initLevelTable(LevelTable *t)
{
    t->bucketCount = LEVEL_BUCKETS;
    t->buckets = new PriceLevel *[t->bucketCount];

    for (int i = 0; i < t->bucketCount; i++)
    {
        t->buckets[i] = NULL;
    }
}

// find the level with this price, NULL if not found
PriceLevel *findLevel(LevelTable *t, long long price)
{
    int index = (int)(price % t->bucketCount);
    PriceLevel *current = t->buckets[index];

    while (current != NULL)
    {
        if (current->price == price)
        {
            return current;
        }
        current = current->nextInBucket;
    }
    return NULL;
}

// put a level at the head of its bucket
void addLevelToTable(LevelTable *t, PriceLevel *level)
{
    int index = (int)(level->price % t->bucketCount);
    level->nextInBucket = t->buckets[index];
    t->buckets[index] = level;
}

// take a level out of its bucket (the level is not deleted here)
void removeLevelFromTable(LevelTable *t, PriceLevel *level)
{
    int index = (int)(level->price % t->bucketCount);
    PriceLevel *current = t->buckets[index];

    if (current == level)
    {
        t->buckets[index] = level->nextInBucket;
    }
    else
    {
        while (current != NULL && current->nextInBucket != level)
        {
            current = current->nextInBucket;
        }
        if (current != NULL)
        {
            current->nextInBucket = level->nextInBucket;
        }
    }
    level->nextInBucket = NULL;
}

// delete the bucket array only
void freeLevelTable(LevelTable *t)
{
    delete[] t->buckets;
    t->buckets = NULL;
    t->bucketCount = 0;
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

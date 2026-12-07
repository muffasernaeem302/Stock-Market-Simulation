// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// engine.cpp: start and stop the engine, place orders (with matching).

#include "structs.h"

// trade the incoming order against the other side of the book
static void matchOrder(Engine *e, OrderBook *book, Order *order)
{
    // the orders we can trade with are on the other side
    Heap *opposite = &book->asks;
    if (order->side == SELL) opposite = &book->bids;

    while (order->remaining > 0)
    {
        Order *resting = heapTop(opposite);
        if (resting == NULL) return;

        // a deal needs the buyer price to be at least the seller price
        if (order->side == BUY && order->price < resting->price) return;
        if (order->side == SELL && order->price > resting->price) return;

        // the order that was waiting first decides the price
        int tradeQty = order->remaining;
        if (resting->remaining < tradeQty) tradeQty = resting->remaining;
        long long tradePrice = resting->price;

        order->remaining -= tradeQty;
        resting->remaining -= tradeQty;

        int buyId = order->id;
        int sellId = resting->id;
        if (order->side == SELL)
        {
            buyId = resting->id;
            sellId = order->id;
        }
        addTrade(&e->log, e->nextTradeId, book->symbol, buyId, sellId, tradeQty, tradePrice);
        e->nextTradeId++;

        // the waiting order is deleted when it is fully filled
        if (resting->remaining == 0)
        {
            heapPop(opposite);
            tableRemove(e, resting->id);
            delete resting;
        }
    }
}

// make an empty engine
void initEngine(Engine *e)
{
    e->books = NULL;
    initTable(e);
    initLog(&e->log);
    e->nextOrderId = 1;
    e->nextTradeId = 1;
}

// free everything the engine holds
void freeEngine(Engine *e)
{
    freeBooks(e);
    freeTable(e);
    freeLog(&e->log);
}

// check the order, match it, and keep the rest waiting in the book
bool placeOrder(Engine *e, const char *symbol, int side, long long price, int qty, int *newId)
{
    OrderBook *book = findBook(e, symbol);
    if (book == NULL)
    {
        cout << "Stock symbol not found" << endl;
        return false;
    }
    if (price <= 0)
    {
        cout << "Wrong price" << endl;
        return false;
    }
    if (qty <= 0)
    {
        cout << "Wrong quantity" << endl;
        return false;
    }

    Order *order = new Order;
    order->id = e->nextOrderId;
    e->nextOrderId++;
    order->side = side;
    order->price = price;
    order->qty = qty;
    order->remaining = qty;
    strcpy(order->symbol, symbol);
    *newId = order->id;

    matchOrder(e, book, order);

    // a filled order is deleted
    if (order->remaining == 0)
    {
        delete order;
        return true;
    }

    // whatever is left waits in its own heap
    Heap *own = &book->asks;
    if (side == BUY) own = &book->bids;
    if (!heapPush(own, order))
    {
        cout << "Book is full, the rest of the order is dropped" << endl;
        delete order;
        return true;
    }

    // the order is waiting now, so it goes in the id table too
    tableAdd(e, order);
    return true;
}

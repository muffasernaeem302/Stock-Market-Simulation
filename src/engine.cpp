// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// engine.cpp: start and stop the engine, place orders (with matching) and cancel orders.

#include "structs.h"

// check if an incoming order can trade with the best waiting price
static bool crosses(Order *order, PriceLevel *best)
{
    if (order->side == BUY)
    {
        return order->price >= best->price;
    }
    return order->price <= best->price;
}

// trade the incoming order against the other side of the book
static void matchOrder(Engine *e, OrderBook *book, Order *order)
{
    while (order->remaining > 0)
    {
        // the orders we can trade with are on the other side
        Heap *opposite = &book->asks;
        if (order->side == SELL)
        {
            opposite = &book->bids;
        }

        PriceLevel *best = heapTop(opposite);
        if (best == NULL)
        {
            return;
        }
        if (!crosses(order, best))
        {
            return;
        }

        // the order that was waiting first decides the price
        Order *resting = best->head;
        int tradeQty = order->remaining;
        if (resting->remaining < tradeQty)
        {
            tradeQty = resting->remaining;
        }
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

        // the waiting order leaves the book when it is fully filled
        if (resting->remaining == 0)
        {
            resting->status = FILLED;
            removeFromBook(resting);
        }
        else
        {
            resting->status = PARTIAL;
        }

        if (order->remaining == 0)
        {
            order->status = FILLED;
        }
        else
        {
            order->status = PARTIAL;
        }
    }
}

// make an empty engine
void initEngine(Engine *e)
{
    e->books = NULL;
    initOrderTable(&e->orders);
    initLog(&e->log);
    e->nextOrderId = 1;
    e->nextTradeId = 1;
    e->nextSeq = 1;
}

// free everything the engine holds
void freeEngine(Engine *e)
{
    freeAllOrders(&e->orders);
    freeBooks(e);
    freeLog(&e->log);
}

// check the order, match it, and keep the rest waiting in the book
int placeOrder(Engine *e, const char *symbol, int side, long long price, int qty, int *newId)
{
    OrderBook *book = findBook(e, symbol);
    if (book == NULL)
    {
        return BAD_SYMBOL;
    }
    if (price <= 0 || price > MAX_PRICE)
    {
        return BAD_PRICE;
    }
    if (qty <= 0 || qty > MAX_QTY)
    {
        return BAD_QTY;
    }

    Order *order = new Order;
    order->id = e->nextOrderId;
    e->nextOrderId++;
    order->seq = e->nextSeq;
    e->nextSeq++;
    order->side = side;
    order->price = price;
    order->qty = qty;
    order->remaining = qty;
    order->status = ACTIVE;
    order->prev = NULL;
    order->next = NULL;
    order->nextInBucket = NULL;
    order->level = NULL;
    order->book = book;
    addOrderToTable(&e->orders, order);

    if (newId != NULL)
    {
        *newId = order->id;
    }

    matchOrder(e, book, order);

    // whatever is left waits in the book
    if (order->remaining > 0)
    {
        PriceLevel *level = getLevel(book, side, price);
        queueAppend(level, order);
        order->level = level;
    }
    return PLACE_OK;
}

// cancel a waiting order (partly filled orders can be cancelled too)
int cancelOrder(Engine *e, int id)
{
    Order *order = findOrder(&e->orders, id);
    if (order == NULL)
    {
        return NOT_FOUND;
    }
    if (order->status == FILLED)
    {
        return ALREADY_FILLED;
    }
    if (order->status == CANCELLED)
    {
        return ALREADY_CANCELLED;
    }

    removeFromBook(order);
    order->status = CANCELLED;
    return CANCEL_OK;
}

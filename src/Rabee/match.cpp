// match.cpp : start the engine, match orders, free everything

#include "../structs.h"


//  INITIALIZE ENGINE

void initEngine(Engine* e)
{
    e->books.head = NULL;
    e->books.tail = NULL;
    e->books.count = 0;

    e->deals.head = NULL;
    e->deals.tail = NULL;
    e->deals.count = 0;

    e->nextOrderId = 1;

    for(int i = 0; i < HASH_SIZE; i++)
    {
        e->hashTable[i] = NULL;
    }
}


//  MATCH ORDER

void matchOrder(Engine* e, OrderBook* book, Order* order)
{
    Heap* oppositeHeap;

    if(order->side == BUY)
        oppositeHeap = &book->asks;
    else
        oppositeHeap = &book->bids;

    while(order->remaining > 0 && oppositeHeap->size > 0)
    {
        Order* best = getTop(oppositeHeap);

        if(order->side == BUY && order->price < best->price)
            break;

        if(order->side == SELL && order->price > best->price)
            break;

        int tradedQty;

        if(order->remaining < best->remaining)
            tradedQty = order->remaining;
        else
            tradedQty = best->remaining;

        order->remaining -= tradedQty;
        best->remaining -= tradedQty;

        int buyerId;
        int sellerId;

        if(order->side == BUY)
        {
            buyerId = order->id;
            sellerId = best->id;
        }
        else
        {
            buyerId = best->id;
            sellerId = order->id;
        }

        addDeal(e, book->symbol, buyerId, sellerId, best->price, tradedQty);

        cout << "\nTRADE EXECUTED";
        cout << "\nBuy/Sell Order ID: " << order->id;
        cout << "\nMatched Order ID: " << best->id;
        cout << "\nExecution Price: ";

        printPrice(best->price);

        cout << "\nQuantity: " << tradedQty << endl;

        if(best->remaining == 0)
        {
            tableRemove(e, best->id);

            deleteTop(oppositeHeap);

            delete best;
        }
    }
}


//  FREE EVERYTHING WHEN THE PROGRAM CLOSES

void freeEngine(Engine* e)
{
    tableFree(e);
    freeBooks(e);
    freeDeals(e);
}

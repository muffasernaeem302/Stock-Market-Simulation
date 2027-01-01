   // engine.cpp : place an order

#include "structs.h"


//  PLACE ORDER

bool placeOrder(Engine* e, const char* symbol,
                int side, long long price,
                int qty, int* newId)
{
    OrderBook* book = findBook(e, symbol);

    if(book == NULL)
    {
        cout << "Stock Symbol Not Found" << endl;
        return false;
    }

    if(side != BUY && side != SELL)
    {
        cout << "Invalid Order Side" << endl;
        return false;
    }

    if(price <= 0)
    {
        cout << "Invalid Price" << endl;
        return false;
    }

    if(qty <= 0)
    {
        cout << "Invalid Quantity" << endl;
        return false;
    }

    Order* order = new Order;

    order->id = e->nextOrderId;
    e->nextOrderId++;

    order->side = side;
    order->price = price;

    order->qty = qty;
    order->remaining = qty;

    strcpy(order->symbol, symbol);

    *newId = order->id;

    matchOrder(e, book, order);

    if(order->remaining == 0)
    {
        delete order;
        return true;
    }

    Heap* ownHeap;

    if(side == BUY)
        ownHeap = &book->bids;
    else
        ownHeap = &book->asks;

    if(!insertHeap(ownHeap, order))
    {
        cout << "Heap Is Full. Remaining Order Discarded" << endl;

        delete order;
        return true;
    }

    tableAdd(e, order);

    return true;
}

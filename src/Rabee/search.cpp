// search.cpp : search an order by its ID and show it

#include "../structs.h"


//  SHOW ONE ORDER

void showOrder(Engine* e, int id)
{
    Order* order = tableFind(e, id);

    if(order == NULL)
    {
        cout << "Order not found" << endl;
        return;
    }

    cout << "\nOrder ID: " << order->id << endl;
    cout << "Company: " << order->symbol << endl;

    if(order->side == BUY)
        cout << "Side: BUY" << endl;
    else
        cout << "Side: SELL" << endl;

    cout << "Price: Rs. ";

    printPrice(order->price);

    cout << endl;

    cout << "Remaining: " << order->remaining;
    cout << " / " << order->qty << endl;
}

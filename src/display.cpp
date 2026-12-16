// display.cpp : printing of prices, order books, deals and one order

#include "structs.h"


//  PRINT PRICE
//  (paisa is changed to rupees, 5025 -> 50.25)

void printPrice(long long paisa)
{
    long long rupees = paisa / 100;
    long long remainingPaisa = paisa % 100;

    cout << rupees << ".";

    if(remainingPaisa < 10)
        cout << "0";

    cout << remainingPaisa;
}


//  SORT ORDERS

void sortOrders(Heap* h, Order** orders, int count)
{
    for(int i = 1; i < count; i++)
    {
        Order* current = orders[i];

        int j = i - 1;

        while(j >= 0 && compareOrder(h, current, orders[j]))
        {
            orders[j + 1] = orders[j];

            j--;
        }

        orders[j + 1] = current;
    }
}


//  DISPLAY HEAP SIDE

void showSide(Heap* h)
{
    if(h->size == 0)
    {
        cout << "  No Orders Available" << endl;
        return;
    }

    Order** orders = new Order*[h->size];

    for(int i = 0; i < h->size; i++)
    {
        orders[i] = h->items[i];
    }

    sortOrders(h, orders, h->size);

    for(int i = 0; i < h->size; i++)
    {
        cout << "Rs. ";

        printPrice(orders[i]->price);

        cout << " | Order ID: " << orders[i]->id;

        cout << " | Remaining: " << orders[i]->remaining;

        cout << " / " << orders[i]->qty << endl;
    }

    delete[] orders;
}


//  DISPLAY ORDER BOOK

void showBook(OrderBook* book)
{
    cout << "\nOrder Book: " << book->symbol << endl;

    cout << "\nSELL Orders (Lowest Price First)" << endl;

    showSide(&book->asks);

    cout << "\nBUY Orders (Highest Price First)" << endl;

    showSide(&book->bids);
}

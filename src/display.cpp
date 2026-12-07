// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// display.cpp: printing the order book, orders and trades.

#include "structs.h"

// print paisa like rupees and paisa, 5025 -> 50.25
void printPrice(long long paisa)
{
    long long rupees = paisa / 100;
    long long rest = paisa % 100;
    cout << rupees << ".";
    if (rest < 10)
    {
        cout << "0";
    }
    cout << rest;
}

// the name of a side
const char *sideText(int side)
{
    if (side == BUY)
    {
        return "BUY";
    }
    return "SELL";
}

// sort a copy of the order list (insertion sort, best order first)
static void sortOrders(Heap *h, Order **list, int count)
{
    for (int i = 1; i < count; i++)
    {
        Order *key = list[i];
        int j = i - 1;
        while (j >= 0 && isBetter(h, key, list[j]))
        {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

// print one side of the book, the heap itself is not changed
static void showSide(Heap *h)
{
    if (h->size == 0)
    {
        cout << "  (no orders)" << endl;
        return;
    }

    // copy the order pointers so the heap is not touched
    Order **sorted = new Order *[h->size];
    for (int i = 0; i < h->size; i++)
    {
        sorted[i] = h->items[i];
    }
    sortOrders(h, sorted, h->size);

    // best price first, same price: first come first served
    for (int i = 0; i < h->size; i++)
    {
        cout << "  Rs. ";
        printPrice(sorted[i]->price);
        cout << " | Order " << sorted[i]->id << ": remaining "
             << sorted[i]->remaining << " of " << sorted[i]->qty << endl;
    }
    delete[] sorted;
}

// print the sell side and the buy side of one book
void showBook(OrderBook *book)
{
    cout << "Order book: " << book->symbol << endl;
    cout << "SELL side (lowest price first)" << endl;
    showSide(&book->asks);
    cout << "BUY side (highest price first)" << endl;
    showSide(&book->bids);
}

// print all details of one order
void showOrder(Order *o)
{
    cout << "Order ID: " << o->id << endl;
    cout << "Stock: " << o->symbol << endl;
    cout << "Side: " << sideText(o->side) << endl;
    cout << "Price: Rs. ";
    printPrice(o->price);
    cout << endl;
    cout << "Quantity: " << o->qty << endl;
    cout << "Remaining: " << o->remaining << endl;
}

// print every trade in the log
void showTrades(TradeLog *log)
{
    if (log->count == 0)
    {
        cout << "No trades yet." << endl;
        return;
    }
    cout << "Trade log:" << endl;
    Trade *current = log->head;
    while (current != NULL)
    {
        cout << "Trade " << current->tradeId
             << " | Stock " << current->symbol
             << " | Buy ID " << current->buyId
             << " | Sell ID " << current->sellId
             << " | Qty " << current->qty
             << " | Rs. ";
        printPrice(current->price);
        cout << endl;
        current = current->next;
    }
    cout << "Total trades: " << log->count << endl;
}

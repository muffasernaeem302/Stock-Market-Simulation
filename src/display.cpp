// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// display.cpp: printing the order book, orders and trades, and checking the book.

#include "structs.h"

// turn paisa into text, like 5025 -> "50.25"
void priceToText(long long paisa, char *out)
{
    long long rupees = paisa / 100;
    long long rest = paisa % 100;

    // write the rupees digits in reverse into a temp array
    char temp[30];
    int count = 0;
    if (rupees == 0)
    {
        temp[count] = '0';
        count++;
    }
    while (rupees > 0)
    {
        temp[count] = '0' + rupees % 10;
        count++;
        rupees = rupees / 10;
    }

    // copy the digits back in the right order
    int pos = 0;
    for (int i = count - 1; i >= 0; i--)
    {
        out[pos] = temp[i];
        pos++;
    }

    // the dot and the two digits after it
    out[pos] = '.';
    pos++;
    out[pos] = '0' + rest / 10;
    pos++;
    out[pos] = '0' + rest % 10;
    pos++;
    out[pos] = '\0';
}

// the name of a status
const char *statusText(int status)
{
    if (status == ACTIVE)
    {
        return "ACTIVE";
    }
    if (status == PARTIAL)
    {
        return "PARTIAL";
    }
    if (status == FILLED)
    {
        return "FILLED";
    }
    return "CANCELLED";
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

// sort a copy of the level list (insertion sort, best price first)
static void sortLevels(Heap *h, PriceLevel **list, int count)
{
    for (int i = 1; i < count; i++)
    {
        PriceLevel *key = list[i];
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

    // copy the level pointers so the heap is not touched
    PriceLevel **sorted = new PriceLevel *[h->size];
    for (int i = 0; i < h->size; i++)
    {
        sorted[i] = h->items[i];
    }
    sortLevels(h, sorted, h->size);

    char text[32];
    for (int i = 0; i < h->size; i++)
    {
        priceToText(sorted[i]->price, text);
        cout << "  Rs. " << text << endl;

        // orders at this price, first come first served
        Order *current = sorted[i]->head;
        while (current != NULL)
        {
            cout << "     Order " << current->id << ": remaining "
                 << current->remaining << " of " << current->qty << endl;
            current = current->next;
        }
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
    char text[32];
    priceToText(o->price, text);
    int filled = o->qty - o->remaining;
    cout << "Order ID: " << o->id << endl;
    cout << "Stock: " << o->book->symbol << endl;
    cout << "Side: " << sideText(o->side) << endl;
    cout << "Price: Rs. " << text << endl;
    cout << "Quantity: " << o->qty << endl;
    cout << "Remaining: " << o->remaining << endl;
    cout << "Filled: " << filled << endl;
    cout << "Status: " << statusText(o->status) << endl;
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
    char text[32];
    Trade *current = log->head;
    while (current != NULL)
    {
        priceToText(current->price, text);
        cout << "Trade " << current->tradeId
             << " | Stock " << current->symbol
             << " | Buy ID " << current->buyId
             << " | Sell ID " << current->sellId
             << " | Qty " << current->qty
             << " | Rs. " << text << endl;
        current = current->next;
    }
    cout << "Total trades: " << log->count << endl;
}

// count the levels stored in all buckets of a level table
static int countTableLevels(LevelTable *t)
{
    int count = 0;
    for (int b = 0; b < t->bucketCount; b++)
    {
        PriceLevel *current = t->buckets[b];
        while (current != NULL)
        {
            count++;
            current = current->nextInBucket;
        }
    }
    return count;
}

// check the FIFO queue of one level
static bool checkLevelQueue(PriceLevel *level)
{
    if (level->head->prev != NULL)
    {
        cout << "Book error: first order has a previous order" << endl;
        return false;
    }
    if (level->tail->next != NULL)
    {
        cout << "Book error: last order has a next order" << endl;
        return false;
    }

    Order *current = level->head;
    Order *last = NULL;
    while (current != NULL)
    {
        if (current->level != level)
        {
            cout << "Book error: order " << current->id << " has the wrong level" << endl;
            return false;
        }
        if (current->remaining <= 0)
        {
            cout << "Book error: order " << current->id << " has no quantity left" << endl;
            return false;
        }
        if (current->status != ACTIVE && current->status != PARTIAL)
        {
            cout << "Book error: order " << current->id << " is not waiting" << endl;
            return false;
        }
        if (current->next != NULL && current->next->prev != current)
        {
            cout << "Book error: broken link at order " << current->id << endl;
            return false;
        }
        last = current;
        current = current->next;
    }
    if (last != level->tail)
    {
        cout << "Book error: queue does not end at the tail" << endl;
        return false;
    }
    return true;
}

// check one side: heap levels, level table and queues
static bool checkSide(Heap *h, LevelTable *t)
{
    for (int i = 0; i < h->size; i++)
    {
        PriceLevel *level = h->items[i];
        if (findLevel(t, level->price) != level)
        {
            cout << "Book error: level is not in the level table" << endl;
            return false;
        }
        if (!checkLevelQueue(level))
        {
            return false;
        }
    }
    if (countTableLevels(t) != h->size)
    {
        cout << "Book error: level table count does not match heap size" << endl;
        return false;
    }
    return true;
}

// check the whole book, print a message if something is wrong
bool checkBook(OrderBook *book)
{
    if (!checkHeap(&book->bids))
    {
        return false;
    }
    if (!checkHeap(&book->asks))
    {
        return false;
    }

    // best buyer must pay less than the best seller asks
    if (book->bids.size > 0 && book->asks.size > 0)
    {
        PriceLevel *bestBid = heapTop(&book->bids);
        PriceLevel *bestAsk = heapTop(&book->asks);
        if (bestBid->price >= bestAsk->price)
        {
            cout << "Book error: best bid is not below best ask" << endl;
            return false;
        }
    }

    if (!checkSide(&book->bids, &book->bidLevels))
    {
        return false;
    }
    if (!checkSide(&book->asks, &book->askLevels))
    {
        return false;
    }
    return true;
}

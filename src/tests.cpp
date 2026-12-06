// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// tests.cpp: test program for the engine

#include "structs.h"
#include <cstddef>
#include <cstdio>

// ---------- test counters ----------

int passed = 0;
int failed = 0;

// number of memory blocks that are still in use (new minus delete)
int liveAllocs = 0;

// count one check, print the name if it fails
void check(bool condition, const char *name)
{
    if (condition)
    {
        passed++;
    }
    else
    {
        failed++;
        printf("FAIL: %s\n", name);
    }
}

// check every book of the engine
void checkAll(Engine *e)
{
    OrderBook *book = e->books;
    while (book != NULL)
    {
        check(checkBook(book), "book is valid after an action");
        book = book->next;
    }
}

// place an order, then check all books
int place(Engine *e, const char *symbol, int side, long long price, int qty, int *id)
{
    int code = placeOrder(e, symbol, side, price, qty, id);
    checkAll(e);
    return code;
}

// cancel an order, then check all books
int cancel(Engine *e, int id)
{
    int code = cancelOrder(e, id);
    checkAll(e);
    return code;
}

// copy the order ids of a level queue (at most maxIds), return how many
int levelIds(PriceLevel *level, int *ids, int maxIds)
{
    int count = 0;
    if (level == NULL)
    {
        return 0;
    }
    Order *current = level->head;
    while (current != NULL && count < maxIds)
    {
        ids[count] = current->id;
        count++;
        current = current->next;
    }
    return count;
}

// add up the qty of all trades that use this order id
int sumTradesOf(TradeLog *log, int id)
{
    int sum = 0;
    Trade *current = log->head;
    while (current != NULL)
    {
        if (current->buyId == id || current->sellId == id)
        {
            sum += current->qty;
        }
        current = current->next;
    }
    return sum;
}

// ---------- memory counting (replaces the normal new and delete) ----------

void *operator new(std::size_t size)
{
    liveAllocs++;
    if (size == 0)
    {
        size = 1;
    }
    return malloc(size);
}

void *operator new[](std::size_t size)
{
    liveAllocs++;
    if (size == 0)
    {
        size = 1;
    }
    return malloc(size);
}

void operator delete(void *p) noexcept
{
    if (p != NULL)
    {
        liveAllocs--;
        free(p);
    }
}

void operator delete[](void *p) noexcept
{
    if (p != NULL)
    {
        liveAllocs--;
        free(p);
    }
}

void operator delete(void *p, std::size_t) noexcept
{
    if (p != NULL)
    {
        liveAllocs--;
        free(p);
    }
}

void operator delete[](void *p, std::size_t) noexcept
{
    if (p != NULL)
    {
        liveAllocs--;
        free(p);
    }
}

// ---------- scenario 1: buy 10 against sell 6 ----------
void testPartialFill()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int sellId = 0;
    int buyId = 0;
    check(place(e, "ABC", SELL, 10000, 6, &sellId) == PLACE_OK, "sell 6 placed");
    check(place(e, "ABC", BUY, 11000, 10, &buyId) == PLACE_OK, "buy 10 placed");

    check(e->log.count == 1, "exactly one trade");
    if (e->log.count == 1)
    {
        Trade *t = e->log.head;
        check(t->qty == 6, "trade qty is 6");
        check(t->price == 10000, "trade price is the resting sell price");
        check(t->sellId == sellId, "trade sell id is the sell");
        check(t->buyId == buyId, "trade buy id is the buy");
    }

    Order *sellO = findOrder(&e->orders, sellId);
    Order *buyO = findOrder(&e->orders, buyId);
    check(sellO->status == FILLED, "sell order is FILLED");
    check(buyO->status == PARTIAL, "buy order is PARTIAL");
    check(buyO->remaining == 4, "buy order has 4 left");
    check(buyO->level != NULL, "buy order rests in the book");

    OrderBook *book = findBook(e, "ABC");
    PriceLevel *top = heapTop(&book->bids);
    check(top != NULL && top->price == 11000, "best bid is 11000");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in partial fill test");
}

// ---------- scenario 2: two sells at one price, buy takes the first ----------
void testSamePriceSells()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int firstSell = 0;
    int secondSell = 0;
    int buyId = 0;
    place(e, "ABC", SELL, 10000, 5, &firstSell);
    place(e, "ABC", SELL, 10000, 5, &secondSell);
    place(e, "ABC", BUY, 10000, 1, &buyId);

    check(e->log.count == 1, "one trade");
    if (e->log.count == 1)
    {
        check(e->log.head->sellId == firstSell, "trade is with the first sell");
        check(e->log.head->qty == 1, "trade qty is 1");
    }

    Order *first = findOrder(&e->orders, firstSell);
    Order *second = findOrder(&e->orders, secondSell);
    check(first->remaining == 4, "first sell has 4 left");
    check(first->status == PARTIAL, "first sell is PARTIAL");
    check(second->remaining == 5, "second sell untouched");
    check(second->status == ACTIVE, "second sell is still ACTIVE");
    check(second->level != NULL, "second sell still waits");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in same price test");
}

// ---------- scenario 3: cancel head, middle or tail of one queue ----------
void testCancelQueue(int pick)
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int ids[3];
    for (int i = 0; i < 3; i++)
    {
        ids[i] = 0;
        place(e, "ABC", BUY, 10000, 1, &ids[i]);
    }

    check(cancel(e, ids[pick]) == CANCEL_OK, "cancel of queue order works");

    // the two orders left must keep their order
    int expected[2];
    int n = 0;
    for (int i = 0; i < 3; i++)
    {
        if (i != pick)
        {
            expected[n] = ids[i];
            n++;
        }
    }

    OrderBook *book = findBook(e, "ABC");
    PriceLevel *level = findLevel(&book->bidLevels, 10000);
    int seen[3];
    int count = levelIds(level, seen, 3);
    check(count == 2, "two orders left in the queue");
    check(count == 2 && seen[0] == expected[0] && seen[1] == expected[1], "queue order kept after cancel");
    check(book->bids.size == 1, "price 10000 still in the heap");
    check(e->orders.count == 3, "order table still holds 3 orders");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in cancel queue test");
}

// ---------- scenario 4: cancel the only order at a middle price ----------
void testCancelMiddlePrice()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int lowId = 0;
    int midId = 0;
    int highId = 0;
    place(e, "ABC", BUY, 9000, 2, &lowId);
    place(e, "ABC", BUY, 9500, 2, &midId);
    place(e, "ABC", BUY, 10000, 2, &highId);

    check(cancel(e, midId) == CANCEL_OK, "cancel of 9500 order works");

    OrderBook *book = findBook(e, "ABC");
    check(book->bids.size == 2, "heap has 2 prices left");
    check(findLevel(&book->bidLevels, 9500) == NULL, "level 9500 is gone");
    PriceLevel *top = heapTop(&book->bids);
    check(top != NULL && top->price == 10000, "best bid is still 10000");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in cancel middle price test");
}

// ---------- scenario 5: empty a price, then add it again ----------
void testEmptyThenAgain()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int firstId = 0;
    int secondId = 0;
    place(e, "ABC", BUY, 10000, 5, &firstId);
    check(cancel(e, firstId) == CANCEL_OK, "cancel the only order at 10000");
    place(e, "ABC", BUY, 10000, 3, &secondId);

    OrderBook *book = findBook(e, "ABC");
    check(book->bids.size == 1, "exactly one level for 10000");
    check(findLevel(&book->bidLevels, 10000) != NULL, "level 10000 is in the table");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in empty then add test");
}

// ---------- scenario 6: cancel errors and partial cancel ----------
void testCancelErrors()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    // a sell that is filled by a buy
    int filledSell = 0;
    int filledBuy = 0;
    place(e, "ABC", SELL, 10000, 5, &filledSell);
    place(e, "ABC", BUY, 10000, 5, &filledBuy);

    // a buy that is cancelled
    int cancelledBuy = 0;
    place(e, "ABC", BUY, 3000, 2, &cancelledBuy);
    check(cancel(e, cancelledBuy) == CANCEL_OK, "cancel of a waiting buy works");

    // a sell that is only partly filled
    int partSell = 0;
    int partBuy = 0;
    place(e, "ABC", SELL, 20000, 10, &partSell);
    place(e, "ABC", BUY, 20000, 4, &partBuy);

    check(e->log.count == 2, "two trades so far");
    int ordersBefore = e->orders.count;
    int tradesBefore = e->log.count;

    check(cancel(e, 999) == NOT_FOUND, "unknown id gives NOT_FOUND");
    check(cancel(e, filledSell) == ALREADY_FILLED, "filled order gives ALREADY_FILLED");
    check(cancel(e, cancelledBuy) == ALREADY_CANCELLED, "cancelled order gives ALREADY_CANCELLED");

    check(e->orders.count == ordersBefore, "failed cancels do not change orders");
    check(e->log.count == tradesBefore, "failed cancels do not change trades");

    // partly filled order can be cancelled, old trades stay
    Order *part = findOrder(&e->orders, partSell);
    check(part->status == PARTIAL, "sell 10 is PARTIAL before cancel");
    check(cancel(e, partSell) == CANCEL_OK, "partly filled order can be cancelled");
    check(part->status == CANCELLED, "partly filled order is CANCELLED");
    check(e->log.count == 2, "trades stay in the log after cancel");

    OrderBook *book = findBook(e, "ABC");
    check(book->asks.size == 0, "no asks left after cancel");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in cancel errors test");
}

// ---------- scenario 7: one buy sweeps three ask prices ----------
void testSweep()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int askA = 0;
    int askB = 0;
    int askC = 0;
    place(e, "ABC", SELL, 10000, 2, &askA);
    place(e, "ABC", SELL, 10100, 3, &askB);
    place(e, "ABC", SELL, 10200, 4, &askC);

    int buyId = 0;
    place(e, "ABC", BUY, 10200, 10, &buyId);

    check(e->log.count == 3, "three trades for the sweep");
    if (e->log.count == 3)
    {
        Trade *t1 = e->log.head;
        Trade *t2 = t1->next;
        Trade *t3 = t2->next;
        check(t1->price == 10000 && t1->qty == 2, "first trade at 10000, qty 2");
        check(t1->sellId == askA, "first trade is with the 10000 seller");
        check(t2->price == 10100 && t2->qty == 3, "second trade at 10100, qty 3");
        check(t2->sellId == askB, "second trade is with the 10100 seller");
        check(t3->price == 10200 && t3->qty == 4, "third trade at 10200, qty 4");
        check(t3->sellId == askC, "third trade is with the 10200 seller");
    }

    Order *buyO = findOrder(&e->orders, buyId);
    check(buyO->remaining == 1, "buy has 1 left");
    check(buyO->status == PARTIAL, "buy is PARTIAL");

    OrderBook *book = findBook(e, "ABC");
    check(book->asks.size == 0, "all asks are gone");
    PriceLevel *top = heapTop(&book->bids);
    check(top != NULL && top->price == 10200, "leftover rests at 10200");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in sweep test");
}

// ---------- scenario 8: buy in ABC, sell in XYZ, no trade ----------
void testTwoBooks()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");
    check(addBook(e, "XYZ"), "addBook XYZ");

    int buyId = 0;
    int sellId = 0;
    place(e, "ABC", BUY, 10000, 5, &buyId);
    place(e, "XYZ", SELL, 9000, 5, &sellId);

    check(e->log.count == 0, "no trade between different stocks");
    check(findOrder(&e->orders, buyId)->level != NULL, "ABC buy rests");
    check(findOrder(&e->orders, sellId)->level != NULL, "XYZ sell rests");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in two books test");
}

// ---------- scenario 9: rejected orders and bad symbols ----------
void testRejects()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int nextBefore = e->nextOrderId;
    int countBefore = e->orders.count;
    int id = 0;

    check(place(e, "ABC", BUY, 0, 5, &id) == BAD_PRICE, "price 0 rejected");
    check(place(e, "ABC", BUY, -5, 5, &id) == BAD_PRICE, "negative price rejected");
    check(place(e, "ABC", BUY, MAX_PRICE + 1, 5, &id) == BAD_PRICE, "price above max rejected");

    check(place(e, "ABC", SELL, 100, 0, &id) == BAD_QTY, "qty 0 rejected");
    check(place(e, "ABC", SELL, 100, -3, &id) == BAD_QTY, "negative qty rejected");
    check(place(e, "ABC", SELL, 100, MAX_QTY + 1, &id) == BAD_QTY, "qty above max rejected");

    check(place(e, "ZZZ", BUY, 100, 5, &id) == BAD_SYMBOL, "unknown symbol rejected");

    check(!addBook(e, "ABCDEFGHIJKLMNOP"), "16 character symbol is not added");
    check(place(e, "ABCDEFGHIJKLMNOP", BUY, 100, 5, &id) == BAD_SYMBOL, "16 character symbol rejected");
    check(!addBook(e, ""), "empty symbol is not added");
    check(!addBook(e, "ABC"), "duplicate symbol is not added");

    check(e->nextOrderId == nextBefore, "rejected orders do not use an id");
    check(e->orders.count == countBefore, "rejected orders are not stored");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in rejects test");
}

// ---------- scenario 10: price rules ----------
void testPriceRules()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    // buyer below seller: no trade
    int sellId = 0;
    int lowBuyId = 0;
    place(e, "ABC", SELL, 10000, 10, &sellId);
    place(e, "ABC", BUY, 9900, 5, &lowBuyId);
    check(e->log.count == 0, "buyer below seller gives no trade");
    check(findOrder(&e->orders, lowBuyId)->level != NULL, "low buyer rests");

    // equal prices: trade at that price
    int equalBuyId = 0;
    place(e, "ABC", BUY, 10000, 4, &equalBuyId);
    check(e->log.count == 1, "equal prices give a trade");
    if (e->log.count == 1)
    {
        check(e->log.head->price == 10000, "equal price trade is at 10000");
        check(e->log.head->qty == 4, "equal price trade qty is 4");
    }
    check(findOrder(&e->orders, sellId)->remaining == 6, "sell has 6 left");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in price rules test");
}

// ---------- scenario 10b: a sell hits a resting buy, trade at the buy price ----------
void testSellHitsBuy()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int buyId = 0;
    int sellId = 0;
    place(e, "ABC", BUY, 10500, 10, &buyId);
    place(e, "ABC", SELL, 10000, 3, &sellId);

    check(e->log.count == 1, "sell hits the resting buy");
    if (e->log.count == 1)
    {
        check(e->log.head->price == 10500, "trade is at the resting buy price");
        check(e->log.head->buyId == buyId, "trade buy id is the resting buy");
        check(e->log.head->sellId == sellId, "trade sell id is the new sell");
    }

    freeEngine(e);
    check(liveAllocs == before, "no leaks in sell hits buy test");
}

// ---------- scenario 11: heap with random levels ----------
void testHeapRandom(bool isMax)
{
    int before = liveAllocs;
    Heap h;
    initHeap(&h, isMax);

    PriceLevel *levels[200];
    Order *dummies[200];

    // push 200 levels
    for (int i = 0; i < 200; i++)
    {
        dummies[i] = new Order;
        levels[i] = new PriceLevel;
        levels[i]->price = 100 + rand() % 1000;
        levels[i]->head = dummies[i];
        levels[i]->tail = dummies[i];
        levels[i]->heapIndex = -1;
        levels[i]->nextInBucket = NULL;
        heapPush(&h, levels[i]);
        check(checkHeap(&h), "heap is valid after push");
    }
    check(h.size == 200, "heap has 200 levels");

    // remove 100 levels at random positions
    for (int step = 0; step < 100; step++)
    {
        int pos = rand() % h.size;
        PriceLevel *gone = h.items[pos];
        heapRemoveAt(&h, pos);
        check(gone->heapIndex == -1, "removed level has heapIndex -1");
        check(checkHeap(&h), "heap is valid after remove");
    }
    check(h.size == 100, "heap has 100 levels left");

    // free everything
    for (int i = 0; i < 200; i++)
    {
        delete levels[i];
        delete dummies[i];
    }
    freeHeap(&h);
    check(liveAllocs == before, "no leaks in heap test");
}

// ---------- scenario 12: order table growth ----------
void testOrderTable()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    // 1000 buys far below any sell, so nothing trades
    for (int i = 0; i < 1000; i++)
    {
        int newId = 0;
        place(e, "ABC", BUY, 100 + i % 50, 1, &newId);
    }

    int found = 0;
    for (int id = 1; id <= 1000; id++)
    {
        Order *o = findOrder(&e->orders, id);
        if (o != NULL && o->id == id)
        {
            found++;
        }
    }
    check(found == 1000, "findOrder finds all ids 1..1000");
    check(findOrder(&e->orders, 1001) == NULL, "id 1001 is not found");
    check(e->orders.count == 1000, "order count is 1000");
    check(e->orders.bucketCount > START_BUCKETS, "order table has grown");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in order table test");
}

// ---------- scenario 13: display functions and price text ----------
void testDisplay()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);
    check(addBook(e, "ABC"), "addBook ABC");

    int sellId = 0;
    int buyId = 0;
    int restBuy = 0;
    place(e, "ABC", SELL, 5025, 5, &sellId);
    place(e, "ABC", BUY, 5025, 2, &buyId);
    place(e, "ABC", BUY, 4900, 3, &restBuy);

    OrderBook *book = findBook(e, "ABC");
    showBook(book);
    showOrder(findOrder(&e->orders, sellId));
    showTrades(&e->log);

    char text[32];
    priceToText(5025, text);
    check(strcmp(text, "50.25") == 0, "priceToText(5025) is 50.25");
    priceToText(10000, text);
    check(strcmp(text, "100.00") == 0, "priceToText(10000) is 100.00");
    priceToText(5, text);
    check(strcmp(text, "0.05") == 0, "priceToText(5) is 0.05");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in display test");
}

// ---------- random stress test ----------
void testStress()
{
    int before = liveAllocs;
    Engine eng;
    Engine *e = &eng;
    initEngine(e);

    const char *names[3] = {"AAA", "BBB", "CCC"};
    for (int i = 0; i < 3; i++)
    {
        check(addBook(e, names[i]), "addBook for stress test");
    }

    // codes returned by cancel: OK, NOT_FOUND, ALREADY_FILLED, ALREADY_CANCELLED
    int cancelCodes[4] = {0, 0, 0, 0};

    srand(12345);
    for (int step = 0; step < 5000; step++)
    {
        int roll = rand() % 100;
        if (roll < 70)
        {
            // place a random order
            int bookNo = rand() % 3;
            int side = BUY;
            if (rand() % 2 == 1)
            {
                side = SELL;
            }
            long long price = 9000 + (rand() % 21) * 100;
            int qty = 1 + rand() % 20;
            int newId = 0;
            place(e, names[bookNo], side, price, qty, &newId);
        }
        else
        {
            // cancel a random id, some of them do not exist
            int id = 1 + rand() % (e->nextOrderId + 3);
            int code = cancel(e, id);
            cancelCodes[code]++;
        }
    }

    printf("stress: %d orders, %d trades\n", e->orders.count, e->log.count);
    printf("stress: cancel codes OK=%d NOT_FOUND=%d FILLED=%d CANCELLED=%d\n",
           cancelCodes[0], cancelCodes[1], cancelCodes[2], cancelCodes[3]);

    // (a), (c): check every order
    int lastId = e->nextOrderId - 1;
    for (int id = 1; id <= lastId; id++)
    {
        Order *o = findOrder(&e->orders, id);
        check(o != NULL, "stress: order found by id");
        if (o != NULL)
        {
            check(o->qty - o->remaining == sumTradesOf(&e->log, id), "stress: filled qty matches trades");

            if (o->status == FILLED)
            {
                check(o->remaining == 0 && o->level == NULL, "stress: FILLED has nothing left");
            }
            if (o->status == CANCELLED)
            {
                check(o->level == NULL, "stress: CANCELLED is not waiting");
            }
            if ((o->status == ACTIVE || o->status == PARTIAL) && o->level != NULL)
            {
                check(o->remaining > 0, "stress: waiting order has quantity");
            }
            if (o->status == ACTIVE)
            {
                check(o->remaining == o->qty, "stress: ACTIVE order is untouched");
            }
            if (o->status != FILLED && o->status != CANCELLED)
            {
                check(o->level != NULL, "stress: unfinished order is in a book");
            }
        }
    }

    // (b), (d): check every trade
    int expectTradeId = 1;
    Trade *t = e->log.head;
    while (t != NULL)
    {
        check(t->tradeId == expectTradeId, "stress: trade ids are 1, 2, 3, ...");
        expectTradeId++;
        check(t->qty > 0, "stress: trade qty is positive");

        // the smaller id is the order that was waiting
        int restId = t->buyId;
        if (t->sellId < restId)
        {
            restId = t->sellId;
        }
        Order *resting = findOrder(&e->orders, restId);
        check(resting != NULL && resting->price == t->price, "stress: trade price is the resting price");

        Order *buyO = findOrder(&e->orders, t->buyId);
        Order *sellO = findOrder(&e->orders, t->sellId);
        check(buyO != NULL && sellO != NULL && buyO->price >= sellO->price, "stress: buy price is at least sell price");

        t = t->next;
    }
    check(expectTradeId - 1 == e->log.count, "stress: trade count matches the log");

    freeEngine(e);
    check(liveAllocs == before, "no leaks in stress test");
}

// ---------- main ----------
int main()
{
    testPartialFill();
    testSamePriceSells();
    testCancelQueue(0);
    testCancelQueue(1);
    testCancelQueue(2);
    testCancelMiddlePrice();
    testEmptyThenAgain();
    testCancelErrors();
    testSweep();
    testTwoBooks();
    testRejects();
    testPriceRules();
    testSellHitsBuy();
    testHeapRandom(true);
    testHeapRandom(false);
    testOrderTable();
    testDisplay();
    testStress();

    int total = passed + failed;
    if (failed == 0)
    {
        printf("ALL TESTS PASSED (%d checks)\n", total);
        return 0;
    }
    printf("TESTS FAILED: %d of %d\n", failed, total);
    return 1;
}

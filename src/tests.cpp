// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// tests.cpp: a small test program for the engine.

#include "structs.h"

int passed = 0;
int failed = 0;

// count one check and print PASS or FAIL
void check(bool condition, const char *name)
{
    if (condition)
    {
        passed++;
        cout << "PASS: " << name << endl;
    }
    else
    {
        failed++;
        cout << "FAIL: " << name << endl;
    }
}

// place an order and return its id (the order must be accepted)
int place(Engine *e, const char *symbol, int side, long long price, int qty)
{
    int id = 0;
    placeOrder(e, symbol, side, price, qty, &id);
    return id;
}

// same price: buyer and seller match
void testSamePrice()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    int sellId = place(&e, "ABC", SELL, 10000, 10);
    int buyId = place(&e, "ABC", BUY, 10000, 10);

    check(e.log.count == 1, "same price: one trade");
    check(e.log.head->qty == 10, "same price: trade quantity is 10");
    check(e.log.head->price == 10000, "same price: trade price is 10000");
    check(findOrder(&e, sellId) == NULL, "same price: seller is filled");
    check(findOrder(&e, buyId) == NULL, "same price: buyer is filled");

    freeEngine(&e);
}

// buyer price is lower than seller price: no trade
void testNoTrade()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    int sellId = place(&e, "ABC", SELL, 11000, 10);
    int buyId = place(&e, "ABC", BUY, 10000, 10);

    check(e.log.count == 0, "lower buyer: no trade");
    check(findOrder(&e, sellId) != NULL, "lower buyer: seller keeps waiting");
    check(findOrder(&e, buyId) != NULL, "lower buyer: buyer keeps waiting");

    freeEngine(&e);
}

// only a part of the request is done
void testPartial()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    int sellId = place(&e, "ABC", SELL, 10000, 6);
    int buyId = place(&e, "ABC", BUY, 11000, 10);

    check(e.log.count == 1, "partial: one trade");
    check(e.log.head->qty == 6, "partial: trade quantity is 6");
    check(findOrder(&e, sellId) == NULL, "partial: seller is filled");

    Order *buyer = findOrder(&e, buyId);
    check(buyer != NULL, "partial: buyer keeps waiting");
    if (buyer != NULL)
    {
        check(buyer->remaining == 4, "partial: buyer has 4 shares left");
    }

    freeEngine(&e);
}

// many sellers at the same price: the first one is served first
void testSellerQueue()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    int s1 = place(&e, "ABC", SELL, 10000, 5);
    int s2 = place(&e, "ABC", SELL, 10000, 5);
    int s3 = place(&e, "ABC", SELL, 10000, 5);
    place(&e, "ABC", BUY, 10000, 5);

    check(e.log.count == 1, "seller queue: one trade");
    check(e.log.head->sellId == s1, "seller queue: first seller is served");
    check(findOrder(&e, s1) == NULL, "seller queue: first seller is filled");
    check(findOrder(&e, s2) != NULL, "seller queue: second seller waits");
    check(findOrder(&e, s3) != NULL, "seller queue: third seller waits");

    freeEngine(&e);
}

// many buyers at the same price: the first one is served first
void testBuyerQueue()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    int b1 = place(&e, "ABC", BUY, 10000, 5);
    int b2 = place(&e, "ABC", BUY, 10000, 5);
    place(&e, "ABC", SELL, 10000, 5);

    check(e.log.count == 1, "buyer queue: one trade");
    check(e.log.head->buyId == b1, "buyer queue: first buyer is served");
    check(findOrder(&e, b2) != NULL, "buyer queue: second buyer waits");

    freeEngine(&e);
}

// the buyer with the highest price goes first
void testHighestBuyer()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    place(&e, "ABC", BUY, 9000, 1);
    int high = place(&e, "ABC", BUY, 9500, 1);
    place(&e, "ABC", BUY, 9200, 1);
    place(&e, "ABC", SELL, 9000, 1);

    check(e.log.count == 1, "highest buyer: one trade");
    check(e.log.head->buyId == high, "highest buyer: 9500 is served first");

    freeEngine(&e);
}

// the seller with the lowest price goes first
void testLowestSeller()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    place(&e, "ABC", SELL, 12000, 1);
    int low = place(&e, "ABC", SELL, 11000, 1);
    place(&e, "ABC", SELL, 11500, 1);
    place(&e, "ABC", BUY, 12000, 1);

    check(e.log.count == 1, "lowest seller: one trade");
    check(e.log.head->sellId == low, "lowest seller: 11000 is served first");

    freeEngine(&e);
}

// the deal price is the price of the waiting request
void testTradePrice()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");
    addBook(&e, "XYZ");

    place(&e, "ABC", SELL, 10000, 1);
    place(&e, "ABC", BUY, 12000, 1);
    check(e.log.tail->price == 10000, "price: waiting seller price is used");

    place(&e, "XYZ", BUY, 12000, 1);
    place(&e, "XYZ", SELL, 10000, 1);
    check(e.log.tail->price == 12000, "price: waiting buyer price is used");

    freeEngine(&e);
}

// search for ids
void testSearch()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    int waiting = place(&e, "ABC", SELL, 11000, 5);
    Order *found = findOrder(&e, waiting);
    check(found != NULL, "search: waiting order is found");
    if (found != NULL)
    {
        check(found->id == waiting, "search: found the right order");
    }
    check(findOrder(&e, 9999) == NULL, "search: unknown id gives NULL");

    int buyId = place(&e, "ABC", BUY, 11000, 5);
    check(findOrder(&e, buyId) == NULL, "search: filled order gives NULL");
    check(findOrder(&e, waiting) == NULL, "search: filled seller gives NULL");

    freeEngine(&e);
}

// ids that share a bucket in the id table (id 1 and id 102 both use bucket 1)
void testCollision()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    // ids 1 to 101 are at price 10000, ids 102 to 106 are cheaper
    for (int i = 0; i < HASH_SIZE; i++)
    {
        place(&e, "ABC", SELL, 10000, 1);
    }
    for (int i = 0; i < 5; i++)
    {
        place(&e, "ABC", SELL, 9000, 1);
    }

    bool allFound = true;
    for (int id = 1; id <= HASH_SIZE + 5; id++)
    {
        if (findOrder(&e, id) == NULL) allFound = false;
    }
    check(allFound, "collision: every waiting id is found");

    // the buyer takes id 102, which is first in its bucket
    place(&e, "ABC", BUY, 20000, 1);
    check(findOrder(&e, 102) == NULL, "collision: filled id 102 is gone");
    check(findOrder(&e, 1) != NULL, "collision: id 1 in the same bucket is still found");
    check(findOrder(&e, 103) != NULL, "collision: id 103 is still found");

    freeEngine(&e);
}

// buy in one company, sell in another: no trade
void testTwoCompanies()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");
    addBook(&e, "XYZ");

    place(&e, "ABC", SELL, 10000, 5);
    place(&e, "XYZ", BUY, 10000, 5);

    check(e.log.count == 0, "two companies: no trade");

    freeEngine(&e);
}

// wrong input is rejected
void testBadInput()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");
    int id = 0;

    bool ok = placeOrder(&e, "ABC", BUY, 10000, 0, &id);
    check(ok == false, "bad input: zero quantity");

    ok = placeOrder(&e, "ABC", BUY, 10000, -5, &id);
    check(ok == false, "bad input: negative quantity");

    ok = placeOrder(&e, "ABC", BUY, -100, 5, &id);
    check(ok == false, "bad input: negative price");

    ok = placeOrder(&e, "ABC", SELL, 0, 5, &id);
    check(ok == false, "bad input: zero price");

    ok = placeOrder(&e, "NOPE", BUY, 10000, 5, &id);
    check(ok == false, "bad input: unknown company");

    ok = placeOrder(&e, "ABC", BUY, 10000, 5, &id);
    check(ok == true, "good input is accepted");

    check(addBook(&e, "ABC") == false, "adding the same company twice fails");

    freeEngine(&e);
}

// a full heap drops the extra order
void testFullBook()
{
    Engine e;
    initEngine(&e);
    addBook(&e, "ABC");

    for (int i = 0; i < HEAP_SIZE; i++)
    {
        place(&e, "ABC", BUY, 1000 + i, 1);
    }
    OrderBook *book = findBook(&e, "ABC");
    check(book->bids.size == HEAP_SIZE, "full book: heap is full");

    int extra = place(&e, "ABC", BUY, 500, 1);
    check(book->bids.size == HEAP_SIZE, "full book: extra order is dropped");
    check(findOrder(&e, extra) == NULL, "full book: extra order is not waiting");

    freeEngine(&e);
}

int main()
{
    testSamePrice();
    testNoTrade();
    testPartial();
    testSellerQueue();
    testBuyerQueue();
    testHighestBuyer();
    testLowestSeller();
    testTradePrice();
    testSearch();
    testCollision();
    testTwoCompanies();
    testBadInput();
    testFullBook();

    cout << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    if (failed == 0)
    {
        cout << "ALL TESTS PASSED" << endl;
        return 0;
    }
    cout << "SOME TESTS FAILED" << endl;
    return 1;
}

// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// main.cpp: the menu and the input checking for the program.

#include <cctype>
#include "structs.h"

// read one whole number, false if it is not a number or the input has ended
static bool readNumber(const char *prompt, int *value)
{
    cout << prompt;
    int number = 0;
    cin >> number;
    if (!cin)
    {
        // if the input has not ended, throw away the bad line
        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "That is not a number" << endl;
        }
        return false;
    }
    cin.ignore(10000, '\n');
    *value = number;
    return true;
}

// read a stock symbol and make it uppercase
static bool readSymbol(char *symbol)
{
    cout << "Stock symbol: ";
    cin.getline(symbol, SYMBOL_SIZE);
    if (!cin)
    {
        // the symbol was too long, throw away the rest of the line
        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Symbol is too long (15 characters at most)" << endl;
        }
        return false;
    }

    int length = strlen(symbol);
    for (int i = 0; i < length; i++)
    {
        symbol[i] = toupper((unsigned char)symbol[i]);
    }
    return true;
}

// read the price in two parts: rupees and paisa
static bool readPrice(long long *paisa)
{
    int rupees = 0;
    int cents = 0;
    if (!readNumber("Price, rupees (whole number): ", &rupees))
    {
        return false;
    }
    if (!readNumber("Price, paisa (0 to 99): ", &cents))
    {
        return false;
    }
    if (cents < 0)
    {
        cout << "Paisa must be from 0 to 99" << endl;
        return false;
    }
    if (cents > 99)
    {
        cout << "Paisa must be from 0 to 99" << endl;
        return false;
    }

    // Rs. 50 and 25 paisa is saved as 5025
    long long total = rupees;
    total = total * 100;
    total = total + cents;
    *paisa = total;
    return true;
}

// print the menu
static void showMenu()
{
    cout << endl;
    cout << "1. Add Stock Symbol" << endl;
    cout << "2. Place Buy Order" << endl;
    cout << "3. Place Sell Order" << endl;
    cout << "4. Search Order" << endl;
    cout << "5. Show Order Book" << endl;
    cout << "6. Show Trade Log" << endl;
    cout << "0. Exit" << endl;
}

// option 1: add a new stock
static void handleAddStock(Engine *e)
{
    char symbol[SYMBOL_SIZE];
    if (!readSymbol(symbol))
    {
        return;
    }
    if (addBook(e, symbol))
    {
        cout << "Stock added: " << symbol << endl;
    }
    else
    {
        cout << "Could not add the stock (empty or already exists)" << endl;
    }
}

// option 2 and 3: place a buy or a sell order
static void handlePlaceOrder(Engine *e, int side)
{
    char symbol[SYMBOL_SIZE];
    long long price = 0;
    int qty = 0;
    if (!readSymbol(symbol))
    {
        return;
    }
    if (!readPrice(&price))
    {
        return;
    }
    if (!readNumber("Quantity: ", &qty))
    {
        return;
    }

    int newId = 0;
    if (placeOrder(e, symbol, side, price, qty, &newId))
    {
        cout << "Order placed. ID: " << newId << endl;
    }
}

// option 4: search an order by id
static void handleSearch(Engine *e)
{
    int id = 0;
    if (!readNumber("Order ID: ", &id))
    {
        return;
    }
    Order *found = findOrder(e, id);
    if (found == NULL)
    {
        cout << "Order not found (or it is already filled)" << endl;
    }
    else
    {
        showOrder(found);
    }
}

// option 5: show the order book of one stock
static void handleShowBook(Engine *e)
{
    char symbol[SYMBOL_SIZE];
    if (!readSymbol(symbol))
    {
        return;
    }
    OrderBook *book = findBook(e, symbol);
    if (book == NULL)
    {
        cout << "Stock symbol not found" << endl;
    }
    else
    {
        showBook(book);
    }
}

int main()
{
    cout << "=== Stock Exchange Order Matching Engine ===" << endl;

    Engine engine;
    initEngine(&engine);

    bool running = true;
    while (running)
    {
        showMenu();
        int choice = 0;
        if (!readNumber("Choose: ", &choice))
        {
            // real end of input, stop the program
            if (cin.eof())
            {
                break;
            }
            // not a number, show the menu again
            continue;
        }

        if (choice == 1)
        {
            handleAddStock(&engine);
        }
        else if (choice == 2)
        {
            handlePlaceOrder(&engine, BUY);
        }
        else if (choice == 3)
        {
            handlePlaceOrder(&engine, SELL);
        }
        else if (choice == 4)
        {
            handleSearch(&engine);
        }
        else if (choice == 5)
        {
            handleShowBook(&engine);
        }
        else if (choice == 6)
        {
            showTrades(&engine.log);
        }
        else if (choice == 0)
        {
            running = false;
        }
        else
        {
            cout << "Wrong choice" << endl;
        }
    }

    freeEngine(&engine);
    cout << "Goodbye" << endl;
    return 0;
}

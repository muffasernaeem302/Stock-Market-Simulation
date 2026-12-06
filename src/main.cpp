// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// main.cpp: the menu and the input checking for the program.

#include <cctype>
#include "structs.h"

// read one whole line into buf (buf must hold 100 characters)
// returns false if the input has ended or the line is too long
static bool readLine(const char *prompt, char *buf)
{
    cout << prompt;
    cin.getline(buf, 100);
    if (!cin)
    {
        // the line was too long, skip the rest of it
        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input is too long" << endl;
        }
        return false;
    }
    return true;
}

// read a stock symbol, remove spaces at both ends, make it uppercase
static bool readSymbol(char *symbol)
{
    char line[100];
    if (!readLine("Stock symbol: ", line))
    {
        return false;
    }

    // find the first and the last character that is not a space
    int start = 0;
    while (line[start] == ' ')
    {
        start++;
    }
    int end = strlen(line);
    while (end > start && line[end - 1] == ' ')
    {
        end--;
    }

    int length = end - start;
    if (length < 1 || length > 15)
    {
        cout << "Symbol must be 1 to 15 letters or digits" << endl;
        return false;
    }

    // only letters and digits are allowed
    for (int i = 0; i < length; i++)
    {
        if (!isalnum((unsigned char)line[start + i]))
        {
            cout << "Symbol must be 1 to 15 letters or digits" << endl;
            return false;
        }
    }

    // copy it in uppercase
    for (int i = 0; i < length; i++)
    {
        symbol[i] = toupper((unsigned char)line[start + i]);
    }
    symbol[length] = '\0';
    return true;
}

// turn digits into a number, the number must not be bigger than maxValue
static bool textToInt(const char *text, int maxValue, int *value)
{
    int length = strlen(text);
    if (length == 0)
    {
        return false;
    }
    long long result = 0;
    for (int i = 0; i < length; i++)
    {
        if (!isdigit((unsigned char)text[i]))
        {
            return false;
        }
        result = result * 10 + (text[i] - '0');
        if (result > maxValue)
        {
            return false;
        }
    }
    *value = (int)result;
    return true;
}

// read a quantity, 1 to MAX_QTY, digits only
static bool readQty(int *qty)
{
    char line[100];
    if (!readLine("Quantity: ", line))
    {
        return false;
    }
    int value = 0;
    if (!textToInt(line, MAX_QTY, &value))
    {
        cout << "Wrong quantity" << endl;
        return false;
    }
    if (value < 1)
    {
        cout << "Wrong quantity" << endl;
        return false;
    }
    *qty = value;
    return true;
}

// read an order id, digits only, at most 9 digits
static bool readId(int *id)
{
    char line[100];
    if (!readLine("Order ID: ", line))
    {
        return false;
    }
    int value = 0;
    if (strlen(line) > 9)
    {
        cout << "Wrong ID" << endl;
        return false;
    }
    if (!textToInt(line, 999999999, &value))
    {
        cout << "Wrong ID" << endl;
        return false;
    }
    *id = value;
    return true;
}

// read a price like 50, 50.5 or 50.25 and save it in paisa
static bool readPrice(long long *paisa)
{
    char line[100];
    if (!readLine("Price (Rs.): ", line))
    {
        return false;
    }

    int length = strlen(line);
    long long rupees = 0;     // digits before the dot
    long long cents = 0;      // digits after the dot
    int digitCount = 0;       // all digits typed
    int decimalCount = 0;     // digits after the dot
    bool seenDot = false;

    for (int i = 0; i < length; i++)
    {
        char c = line[i];
        if (c == '.')
        {
            if (seenDot)
            {
                cout << "Wrong price" << endl;
                return false;
            }
            seenDot = true;
        }
        else if (isdigit((unsigned char)c))
        {
            int digit = c - '0';
            digitCount++;
            if (!seenDot)
            {
                rupees = rupees * 10 + digit;
                // stop before the price gets too big
                if (rupees > MAX_PRICE / 100)
                {
                    cout << "Wrong price" << endl;
                    return false;
                }
            }
            else
            {
                decimalCount++;
                if (decimalCount > 2)
                {
                    cout << "Wrong price (at most 2 decimals)" << endl;
                    return false;
                }
                if (decimalCount == 1)
                {
                    cents = digit * 10;
                }
                else
                {
                    cents = cents + digit;
                }
            }
        }
        else
        {
            cout << "Wrong price" << endl;
            return false;
        }
    }

    if (digitCount == 0)
    {
        cout << "Wrong price" << endl;
        return false;
    }

    long long total = rupees * 100 + cents;
    if (total <= 0 || total > MAX_PRICE)
    {
        cout << "Wrong price" << endl;
        return false;
    }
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
    cout << "4. Cancel Order" << endl;
    cout << "5. Search Order" << endl;
    cout << "6. Show Order Book" << endl;
    cout << "7. Show Trade Log" << endl;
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
        cout << "Stock already exists" << endl;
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
    if (!readQty(&qty))
    {
        return;
    }

    int newId = 0;
    int code = placeOrder(e, symbol, side, price, qty, &newId);
    if (code == PLACE_OK)
    {
        cout << "Order placed. ID: " << newId << endl;
        Order *placed = findOrder(&e->orders, newId);
        showOrder(placed);
    }
    else if (code == BAD_SYMBOL)
    {
        cout << "Stock symbol not found" << endl;
    }
    else if (code == BAD_PRICE)
    {
        cout << "Wrong price" << endl;
    }
    else
    {
        cout << "Wrong quantity" << endl;
    }
}

// option 4: cancel an order
static void handleCancel(Engine *e)
{
    int id = 0;
    if (!readId(&id))
    {
        return;
    }
    int code = cancelOrder(e, id);
    if (code == CANCEL_OK)
    {
        cout << "Order cancelled" << endl;
    }
    else if (code == NOT_FOUND)
    {
        cout << "Order not found" << endl;
    }
    else if (code == ALREADY_FILLED)
    {
        cout << "Order is already filled" << endl;
    }
    else
    {
        cout << "Order is already cancelled" << endl;
    }
}

// option 5: search an order by id
static void handleSearch(Engine *e)
{
    int id = 0;
    if (!readId(&id))
    {
        return;
    }
    Order *found = findOrder(&e->orders, id);
    if (found == NULL)
    {
        cout << "Order not found" << endl;
    }
    else
    {
        showOrder(found);
    }
}

// option 6: show the order book of one stock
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

    char choice[100];
    bool running = true;
    while (running)
    {
        showMenu();
        if (!readLine("Choose: ", choice))
        {
            // real end of input, stop the program
            if (cin.eof())
            {
                break;
            }
            // the line was too long, show the menu again
            continue;
        }

        if (strcmp(choice, "1") == 0)
        {
            handleAddStock(&engine);
        }
        else if (strcmp(choice, "2") == 0)
        {
            handlePlaceOrder(&engine, BUY);
        }
        else if (strcmp(choice, "3") == 0)
        {
            handlePlaceOrder(&engine, SELL);
        }
        else if (strcmp(choice, "4") == 0)
        {
            handleCancel(&engine);
        }
        else if (strcmp(choice, "5") == 0)
        {
            handleSearch(&engine);
        }
        else if (strcmp(choice, "6") == 0)
        {
            handleShowBook(&engine);
        }
        else if (strcmp(choice, "7") == 0)
        {
            showTrades(&engine.log);
        }
        else if (strcmp(choice, "0") == 0)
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

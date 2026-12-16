// main.cpp : menu, reading input and the main program loop

#include "../structs.h"


//  READ STOCK SYMBOL :
//  removes outer spaces and changes it to capital letters

bool readSymbol(char symbol[])
{
    char line[LINE_SIZE];

    cout << "Stock Symbol: ";

    if(!readLine(line))
    {
        cout << "Invalid symbol." << endl;
        return false;
    }

    char* start = line;

    while(*start == ' ')
        start++;

    int length = strlen(start);

    while(length > 0 && start[length - 1] == ' ')
    {
        start[length - 1] = '\0';
        length--;
    }

    if(length == 0 || length >= SYMBOL_SIZE)
    {
        cout << "Symbol must be 1 to 15 characters." << endl;
        return false;
    }

    for(int i = 0; i < length; i++)
    {
        if(start[i] >= 'a' && start[i] <= 'z')
            start[i] = start[i] - 'a' + 'A';
    }

    strcpy(symbol, start);

    return true;
}


//  SHOW MENU

void showMenu()
{
    cout << "\n========== STOCK EXCHANGE ==========" << endl;
    cout << "1. Add Stock Symbol" << endl;
    cout << "2. Place Buy Order" << endl;
    cout << "3. Place Sell Order" << endl;
    cout << "4. Search Order" << endl;
    cout << "5. Show Order Book" << endl;
    cout << "6. Show Trade Log" << endl;
    cout << "0. Exit" << endl;
    cout << "Enter Choice: ";
}


//  MENU 1 : ADD A COMPANY

void addSymbol(Engine* e)
{
    char symbol[SYMBOL_SIZE];

    if(!readSymbol(symbol))
        return;

    if(addBook(e, symbol))
        cout << "Stock symbol added. Total: " << e->books.count << endl;
    else
        cout << "Stock symbol already exists." << endl;
}


//  MENU 2 AND 3 : PLACE A BUY OR SELL ORDER

void orderMenu(Engine* e, int side)
{
    char symbol[SYMBOL_SIZE];

    if(!readSymbol(symbol))
        return;

    long long price = readPrice();

    // stop here if the price was wrong
    if(price < 0)
        return;

    long long qty = readNumber("Enter Quantity: ");

    int newId;

    if(placeOrder(e, symbol, side, price, (int)qty, &newId))
    {
        cout << "\nOrder Submitted";
        cout << "\nOrder ID: " << newId << endl;
    }
}


//  MENU 4 : SEARCH AN ORDER BY ID

void searchMenu(Engine* e)
{
    long long id = readNumber("Enter Order ID: ");

    showOrder(e, (int)id);
}


//  MENU 5 : SHOW ALL ORDER BOOKS

void showAllBooks(Engine* e)
{
    if(e->books.head == NULL)
    {
        cout << "No stock symbols yet." << endl;
        return;
    }

    OrderBook* current = e->books.head;

    while(current != NULL)
    {
        showBook(current);

        current = current->next;
    }
}


//  MAIN PROGRAM LOOP

int main()
{
    Engine engine;

    initEngine(&engine);

    char line[LINE_SIZE];

    while(true)
    {
        showMenu();

        if(!readLine(line))
        {
            if(cin.eof())
                break;

            line[0] = '\0';
        }

        if(strcmp(line, "0") == 0)
        {
            cout << "Exiting Program..." << endl;
            break;
        }
        else if(strcmp(line, "1") == 0)
            addSymbol(&engine);
        else if(strcmp(line, "2") == 0)
            orderMenu(&engine, BUY);
        else if(strcmp(line, "3") == 0)
            orderMenu(&engine, SELL);
        else if(strcmp(line, "4") == 0)
            searchMenu(&engine);
        else if(strcmp(line, "5") == 0)
            showAllBooks(&engine);
        else if(strcmp(line, "6") == 0)
            showDeals(&engine);
        else
            cout << "Invalid Choice" << endl;
    }

    freeEngine(&engine);

    return 0;
}

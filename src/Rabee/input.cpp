// input.cpp : read lines, numbers and prices from the user

#include "../structs.h"


//  READ ONE FULL LINE
//  (false if the line is too long or the input ended)

bool readLine(char line[])
{
    cin.getline(line, LINE_SIZE);

    if(cin.fail())
    {
        if(!cin.eof())
        {
            cin.clear();
            cin.ignore(10000, '\n');
        }

        return false;
    }

    return true;
}


//  READ A NUMBER
//  (digits only, 1 to 7 digits, gives -1 if it is wrong)

long long readNumber(const char prompt[])
{
    char line[LINE_SIZE];

    cout << prompt;

    if(!readLine(line))
        return -1;

    int length = strlen(line);

    if(length == 0 || length > 7)
        return -1;

    long long number = 0;

    for(int i = 0; i < length; i++)
    {
        if(line[i] < '0' || line[i] > '9')
            return -1;

        number = number * 10 + (line[i] - '0');
    }

    return number;
}


//  READ A PRICE
//  (rupees first, then paisa, saved as paisa, gives -1 if it is wrong)

long long readPrice()
{
    long long rupees = readNumber("Enter Price Rupees : ");

    if(rupees < 0)
    {
        cout << "Invalid rupees. Type digits only, no dot (example: 50)." << endl;
        return -1;
    }

    long long paisa = readNumber("Enter Price Paisa (0 to 99) : ");

    if(paisa < 0 || paisa > 99)
    {
        cout << "Invalid paisa. Type a number from 0 to 99 (example: 25)." << endl;
        return -1;
    }

    long long price = rupees * 100 + paisa;

    if(price == 0)
    {
        cout << "Price must be more than zero." << endl;
        return -1;
    }

    return price;
}

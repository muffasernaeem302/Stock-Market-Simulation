// hashtable.cpp : hash table to find a waiting request by its ID

#include "../structs.h"


//  HASH FUNCTION

int hashID(int id)
{
    if(id<0){
        return -1;
    }
    return id % HASH_SIZE;
}


//  ADD ORDER TO HASH TABLE

void tableAdd(Engine* e, Order* order)
{
    int index = hashID(order->id);
    if(index == -1){
        cout<<"Order id is Negative, It can not be negative"<<endl;
        return;
    }

    HashNode* node = new HashNode;

    node->order = order;
    node->next = e->hashTable[index];

    e->hashTable[index] = node;
}


//  REMOVE ORDER FROM HASH TABLE
//  (only the node is deleted, the heap owns the order)

void tableRemove(Engine* e, int id)
{
    int index = hashID(id);

    if(index == -1)
        return;

    HashNode* current = e->hashTable[index];
    HashNode* previous = NULL;

    while(current != NULL)
    {
        if(current->order->id == id)
        {
            if(previous == NULL)
                e->hashTable[index] = current->next;
            else
                previous->next = current->next;

            delete current;
            return;
        }

        previous = current;
        current = current->next;
    }
}


//  FIND ORDER BY ID
//  (returns NULL if the order is not found)

Order* tableFind(Engine* e, int id)
{
    int index = hashID(id);

    if(index == -1)
        return NULL;

    HashNode* current = e->hashTable[index];

    while(current != NULL)
    {
        if(current->order->id == id)
            return current->order;

        current = current->next;
    }

    return NULL;
}


//  FREE HASH TABLE
//  (only the nodes are deleted, not the orders)

void tableFree(Engine* e)
{
    for(int i = 0; i < HASH_SIZE; i++)
    {
        HashNode* current = e->hashTable[i];

        while(current != NULL)
        {
            HashNode* next = current->next;

            delete current;

            current = next;
        }

        e->hashTable[i] = NULL;
    }
}

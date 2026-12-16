// heap.cpp : max-heap for buyers and min-heap for sellers

#include "../structs.h"


//  INITIALIZE HEAP

void initHeap(Heap* h, bool maxHeap)
{
    h->size = 0;
    h->isMaxHeap = maxHeap;
}


//  COMPARE ORDERS :

bool compareOrder(Heap* h, Order* a, Order* b)
{
    if(a->price != b->price)
    {
        if(h->isMaxHeap)
            return a->price > b->price;

        return a->price < b->price;
    }

    return a->id < b->id;
}


//  SWAP ORDERS

void swapOrder(Order*& a, Order*& b)
{
    Order* temp = a;
    a = b;
    b = temp;
}


//  HEAPIFY UP :

void heapifyUp(Heap* h, int index)
{
    while(index > 0)
    {
        int parent = (index - 1) / 2;

        if(!compareOrder(h, h->items[index], h->items[parent]))
            break;

        swapOrder(h->items[index], h->items[parent]);

        index = parent;
    }
}


//  HEAPIFY DOWN

void heapifyDown(Heap* h, int index)
{
    while(true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        int best = index;

        if(left < h->size &&
           compareOrder(h, h->items[left], h->items[best]))
        {
            best = left;
        }

        if(right < h->size &&
           compareOrder(h, h->items[right], h->items[best]))
        {
            best = right;
        }

        if(best == index)
            break;

        swapOrder(h->items[index], h->items[best]);

        index = best;
    }
}


//  INSERT ORDER INTO HEAP

bool insertHeap(Heap* h, Order* order)
{
    if(h->size >= HEAP_SIZE)
        return false;

    h->items[h->size] = order;

    h->size++;

    heapifyUp(h, h->size - 1);

    return true;
}


//  DELETE TOP ORDER

void deleteTop(Heap* h)
{
    if(h->size == 0)
        return;

    h->items[0] = h->items[h->size - 1];

    h->size--;

    if(h->size > 0)
        heapifyDown(h, 0);
}


//  GET TOP ORDER

Order* getTop(Heap* h)
{
    if(h->size == 0)
        return NULL;

    return h->items[0];
}

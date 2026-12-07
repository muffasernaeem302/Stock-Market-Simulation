// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// heap.cpp: the heap of waiting orders (max-heap for buyers, min-heap for sellers).

#include "structs.h"

// make an empty heap
void initHeap(Heap *h, bool isMax)
{
    h->size = 0;
    h->isMaxHeap = isMax;
}

// is order a better than order b for this heap?
// the price decides, and at the same price the earlier order (smaller id) is better
bool isBetter(Heap *h, Order *a, Order *b)
{
    if (a->price != b->price)
    {
        if (h->isMaxHeap)
        {
            return a->price > b->price;
        }
        return a->price < b->price;
    }
    return a->id < b->id;
}

// move the order at i up until its parent is better
void siftUp(Heap *h, int i)
{
    int current = i;
    while (current > 0)
    {
        int parent = (current - 1) / 2;
        if (!isBetter(h, h->items[current], h->items[parent]))
        {
            break;
        }
        Order *temp = h->items[current];
        h->items[current] = h->items[parent];
        h->items[parent] = temp;
        current = parent;
    }
}

// move the order at i down until its children are not better
void siftDown(Heap *h, int i)
{
    int current = i;
    while (true)
    {
        int left = 2 * current + 1;
        int right = 2 * current + 2;
        int best = current;
        if (left < h->size && isBetter(h, h->items[left], h->items[best]))
        {
            best = left;
        }
        if (right < h->size && isBetter(h, h->items[right], h->items[best]))
        {
            best = right;
        }
        if (best == current)
        {
            break;
        }
        Order *temp = h->items[current];
        h->items[current] = h->items[best];
        h->items[best] = temp;
        current = best;
    }
}

// add an order at the end and move it up, false if the heap is full
bool heapPush(Heap *h, Order *o)
{
    if (h->size == HEAP_SIZE) return false;
    h->items[h->size] = o;
    h->size++;
    siftUp(h, h->size - 1);
    return true;
}

// remove the top order (the order itself is not deleted)
void heapPop(Heap *h)
{
    // the last order goes to the top and sinks down
    h->size--;
    if (h->size > 0)
    {
        h->items[0] = h->items[h->size];
        siftDown(h, 0);
    }
}

// the best order, or NULL if the heap is empty
Order *heapTop(Heap *h)
{
    if (h->size == 0) return NULL;
    return h->items[0];
}

// Stock Exchange Order Matching Engine
// COMSATS University Islamabad, Lahore Campus
// Made by: Amna Usman (FA25-BCS-138), Muhammad Rabee Umar (FA25-BCS-156),
//          Muffaser Naeem (FA25-BCS-167)
//
// heap.cpp: the heap of price levels (max-heap for buyers, min-heap for sellers).

#include "structs.h"

// make an empty heap with room for 16 levels
void initHeap(Heap *h, bool isMax)
{
    h->items = new PriceLevel *[16];
    h->size = 0;
    h->capacity = 16;
    h->isMaxHeap = isMax;
}

// free the array only, the levels are not deleted here
void freeHeap(Heap *h)
{
    delete[] h->items;
    h->items = NULL;
    h->size = 0;
    h->capacity = 0;
}

// is price a better than price b for this heap?
bool isBetter(Heap *h, PriceLevel *a, PriceLevel *b)
{
    if (h->isMaxHeap)
    {
        return a->price > b->price;
    }
    return a->price < b->price;
}

// swap two levels and update both heap indexes
void swapItems(Heap *h, int i, int j)
{
    PriceLevel *temp = h->items[i];
    h->items[i] = h->items[j];
    h->items[j] = temp;
    h->items[i]->heapIndex = i;
    h->items[j]->heapIndex = j;
}

// move the level at i up until its parent is better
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
        swapItems(h, current, parent);
        current = parent;
    }
}

// move the level at i down until its children are not better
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
        swapItems(h, current, best);
        current = best;
    }
}

// add a level at the end and move it up
void heapPush(Heap *h, PriceLevel *level)
{
    // the array is full, make it twice as big
    if (h->size == h->capacity)
    {
        int newCapacity = h->capacity * 2;
        PriceLevel **bigger = new PriceLevel *[newCapacity];
        for (int i = 0; i < h->size; i++)
        {
            bigger[i] = h->items[i];
        }
        delete[] h->items;
        h->items = bigger;
        h->capacity = newCapacity;
    }
    h->items[h->size] = level;
    level->heapIndex = h->size;
    h->size++;
    siftUp(h, h->size - 1);
}

// remove the level at position i (the level itself is not deleted)
void heapRemoveAt(Heap *h, int i)
{
    PriceLevel *removed = h->items[i];
    removed->heapIndex = -1;
    h->size--;
    // the last level takes the empty place
    if (i < h->size)
    {
        PriceLevel *last = h->items[h->size];
        h->items[i] = last;
        last->heapIndex = i;
        siftUp(h, i);
        siftDown(h, last->heapIndex);
    }
}

// the best level, or NULL if the heap is empty
PriceLevel *heapTop(Heap *h)
{
    if (h->size == 0)
    {
        return NULL;
    }
    return h->items[0];
}

// check the heap rules, print a message if something is wrong
bool checkHeap(Heap *h)
{
    for (int i = 0; i < h->size; i++)
    {
        if (h->items[i]->heapIndex != i)
        {
            cout << "Heap error: wrong heap index at position " << i << endl;
            return false;
        }
        if (h->items[i]->head == NULL)
        {
            cout << "Heap error: empty price level at position " << i << endl;
            return false;
        }
        // the parent must not be worse than the child
        if (i > 0)
        {
            int parent = (i - 1) / 2;
            if (isBetter(h, h->items[i], h->items[parent]))
            {
                cout << "Heap error: child is better than parent at position " << i << endl;
                return false;
            }
        }
    }
    return true;
}

#ifndef HEAP_H
#define HEAP_H

#include "Task.h"

const int MAX_SIZE = 100;

class MaxHeap {
private:
    Task heap[MAX_SIZE];
    int size;

    // Recursive heapify up (called after insertion)
    void heapifyUp(int index);

    // Recursive heapify down (called after extraction)
    void heapifyDown(int index);

    void swap(Task &a, Task &b);

public:
    MaxHeap();

    void insert(const Task &task);
    bool extractMax(Task &result);
    bool peek(Task &result) const;

    void display() const;
    bool isEmpty() const;
    int getSize() const;
};

#endif

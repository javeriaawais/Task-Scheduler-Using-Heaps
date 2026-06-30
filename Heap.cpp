
#include "Heap.h"
#include "Colors.h"
#include <iostream>
#include <iomanip>
using namespace std;
 
MaxHeap::MaxHeap() {
    size = 0;
}
 
void MaxHeap::swap(Task &a, Task &b) {
    Task temp = a;
    a = b;
    b = temp;
}
 
//  RECURSIVE HEAPIFY
// After inserting at the end, we bubble the new element up
void MaxHeap::heapifyUp(int index) {
    if (index == 0) return;  // Base case: reached root
 
    int parent = (index - 1) / 2;
 
    if (heap[index].priority > heap[parent].priority) {
        swap(heap[index], heap[parent]);
        heapifyUp(parent);  //we make Recursive call
    }
}
 
void MaxHeap::heapifyDown(int index) {
    int largest = index;
    int left  = 2 * index + 1;
    int right = 2 * index + 2;
 
    if (left < size && heap[left].priority > heap[largest].priority)
        largest = left;
 
    if (right < size && heap[right].priority > heap[largest].priority)
        largest = right;
 
    if (largest != index) {
        swap(heap[index], heap[largest]);
        heapifyDown(largest);  
    }
    
}
 
void MaxHeap::insert(const Task &task) {
    if (size >= MAX_SIZE) {
        cout << "[ERROR] Scheduler is full!\n";
        return;
    }
    heap[size] = task;
    heapifyUp(size);
    size++;
}
 
bool MaxHeap::extractMax(Task &result) {
    if (isEmpty()) return false;
 
    result = heap[0];          
    heap[0] = heap[size - 1]; 
    size--;
    heapifyDown(0);            
    return true;
}
 
bool MaxHeap::peek(Task &result) const {
    if (isEmpty()) return false;
    result = heap[0];
    return true;
}
 
void MaxHeap::display() const {
    if (isEmpty()) {
        cout << "\n  " << YELLOW << "[No tasks in scheduler]" << RESET << "\n";
        return;
    }
 
    cout << "\n  " << BOLD << CYAN
         << left
         << setw(5)  << "No."
         << setw(20) << "Task Name"
         << setw(10) << "Priority"
         << setw(15) << "Arrival Time"
         << RESET << "\n";
    cout << "  " << CYAN << string(50, '-') << RESET << "\n";
 
    for (int i = 0; i < size; i++) {
        // we set  priority: high=red, medium=yellow, low=green
        const char* color;
        if      (heap[i].priority >= 8) color = BRIGHT_RED;
        else if (heap[i].priority >= 5) color = BRIGHT_YELLOW;
        else                            color = BRIGHT_GREEN;
 
        cout << "  " << left
             << setw(5)  << (i + 1);
        cout << color << BOLD
             << setw(20) << heap[i].name
             << RESET
             << color
             << setw(10) << heap[i].priority
             << RESET
             << setw(15) << heap[i].arrivalTime
             << "\n";
    }
}
 
bool MaxHeap::isEmpty() const {
    return size == 0;
}
 
int MaxHeap::getSize() const {
    return size;
}
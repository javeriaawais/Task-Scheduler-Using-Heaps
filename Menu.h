#ifndef MENU_H
#define MENU_H

#include "Heap.h"

void showMenu();
void addTask(MaxHeap &scheduler);
void executeNextTask(MaxHeap &scheduler);
void peekNextTask(MaxHeap &scheduler);
void viewAllTasks(MaxHeap &scheduler);
void executeAllTasks(MaxHeap &scheduler);
void runScheduler(MaxHeap &scheduler);

#endif

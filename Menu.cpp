#include "Menu.h"
#include "Colors.h"
#include <iostream>
#include <string>
#include <limits>
using namespace std;
 
void showMenu() {
    cout << "\n" << BOLD << CYAN;
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║       PRIORITY TASK SCHEDULER        ║\n";
    cout << "  ╚══════════════════════════════════════╝\n";
    cout << RESET;
 
    cout << "  " << BRIGHT_WHITE << "1." << RESET << " Add New Task\n";
    cout << "  " << BRIGHT_WHITE << "2." << RESET << " Execute Highest Priority Task\n";
    cout << "  " << BRIGHT_WHITE << "3." << RESET << " Peek at Next Task (without removing)\n";
    cout << "  " << BRIGHT_WHITE << "4." << RESET << " View All Pending Tasks\n";
    cout << "  " << BRIGHT_WHITE << "5." << RESET << " Execute All Tasks (in order)\n";
    cout << "  " << BRIGHT_WHITE << "6." << RESET << " Exit\n";
 
    cout << CYAN << "  ════════════════════════════════════════\n" << RESET;
    cout << "  " << BOLD << "Enter choice: " << RESET;
}
 
void addTask(MaxHeap &scheduler) {
    string name;
    int priority, arrivalTime;
 
    cout << "\n  " << BOLD << BLUE << "--- Add New Task ---" << RESET << "\n";
    cout << "  Task name       : ";
    cin.ignore();
    getline(cin, name);
 
    if (name.empty()) {
        cout << "  " << BRIGHT_RED << "[ERROR]" << RESET << " Task name cannot be empty.\n";
        return;
    }
 
    cout << "  Priority (1-10) : ";
    cin >> priority;
 
    if (priority < 1 || priority > 10) {
        cout << "  " << BRIGHT_RED << "[ERROR]" << RESET << " Priority must be between 1 and 10.\n";
        return;
    }
 
    cout << "  Arrival time    : ";
    cin >> arrivalTime;
 
    if (arrivalTime < 0) {
        cout << "  " << BRIGHT_RED << "[ERROR]" << RESET << " Arrival time cannot be negative.\n";
        return;
    }
 
    Task newTask(name, priority, arrivalTime);
    scheduler.insert(newTask);
    cout << "  " << BRIGHT_GREEN << "[OK]" << RESET << " Task \"" << BOLD << name << RESET << "\" added successfully!\n";
}
 
void executeNextTask(MaxHeap &scheduler) {
    Task result;
    cout << "\n  " << BOLD << MAGENTA << "--- Execute Next Task ---" << RESET << "\n";
 
    if (scheduler.extractMax(result)) {
        cout << "  Executing : " << BOLD << BRIGHT_YELLOW << result.name << RESET << "\n";
        cout << "  Priority  : " << BRIGHT_YELLOW << result.priority << RESET << "\n";
        cout << "  Arrived   : " << result.arrivalTime << "\n";
        cout << "  " << BRIGHT_GREEN << "[DONE]" << RESET << " Task completed.\n";
    } else {
        cout << "  " << YELLOW << "[INFO]" << RESET << " No tasks to execute.\n";
    }
}
 
void peekNextTask(MaxHeap &scheduler) {
    Task result;
    cout << "\n  " << BOLD << BLUE << "--- Next Task (Peek) ---" << RESET << "\n";
 
    if (scheduler.peek(result)) {
        cout << "  Next task : " << BOLD << BRIGHT_CYAN << result.name << RESET << "\n";
        cout << "  Priority  : " << BRIGHT_CYAN << result.priority << RESET << "\n";
        cout << "  Arrived   : " << result.arrivalTime << "\n";
    } else {
        cout << "  " << YELLOW << "[INFO]" << RESET << " Scheduler is empty.\n";
    }
}
 
void viewAllTasks(MaxHeap &scheduler) {
    cout << "\n  " << BOLD << BLUE << "--- All Pending Tasks ("
         << scheduler.getSize() << " total) ---" << RESET;
    scheduler.display();
}
 
void executeAllTasks(MaxHeap &scheduler) {
    cout << "\n  " << BOLD << MAGENTA << "--- Executing All Tasks (Highest Priority First) ---" << RESET << "\n";
 
    if (scheduler.isEmpty()) {
        cout << "  " << YELLOW << "[INFO]" << RESET << " No tasks to execute.\n";
        return;
    }
 
    int count = 1;
    Task result;
    while (scheduler.extractMax(result)) {
        cout << "  " << BRIGHT_WHITE << "[" << count++ << "]" << RESET << " "
             << BOLD << result.name << RESET
             << "  (Priority: " << BRIGHT_YELLOW << result.priority << RESET
             << ", Arrived: " << result.arrivalTime << ")\n";
    }
    cout << "  " << BRIGHT_GREEN << "[DONE]" << RESET << " All tasks executed.\n";
}
 
void runScheduler(MaxHeap &scheduler) {
    int choice;
    bool running = true;
 
    while (running) {
        showMenu();
        cin >> choice;
 
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  " << BRIGHT_RED << "[ERROR]" << RESET << " Invalid input. Please enter a number.\n";
            continue;
        }
 
        switch (choice) {
            case 1: addTask(scheduler);         break;
            case 2: executeNextTask(scheduler);  break;
            case 3: peekNextTask(scheduler);     break;
            case 4: viewAllTasks(scheduler);     break;
            case 5: executeAllTasks(scheduler);  break;
            case 6:
                cout << "\n  " << BRIGHT_GREEN << "Goodbye!" << RESET << "\n\n";
                running = false;
                break;
            default:
                cout << "  " << BRIGHT_RED << "[ERROR]" << RESET << " Invalid choice. Try again.\n";
        }
    }
}
 
#ifndef TASK_H
#define TASK_H

#include <string>
using namespace std;

struct Task {
    string name;
    int priority;      
    int arrivalTime;   

    Task() : name(""), priority(0), arrivalTime(0) {}
    Task(string n, int p, int a) : name(n), priority(p), arrivalTime(a) {}
};

#endif

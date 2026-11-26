#pragma once

#include <iostream>
#include <string>
using namespace std;

struct UndoNode
{
    int trackingID;
    string previousStatus;
    string currentStatus;
    int requestType;
    int priority;
    int arrivalOrder;
    UndoNode* next;

    UndoNode(int id, string previous, string current, int type, int p, int order);
};

class Stack
{
    UndoNode* top;
    int count;

public:
    Stack();

    bool isEmpty();
    void push(int trackingID, string previousStatus, string currentStatus, int requestType = 0, int priority = 0, int arrivalOrder = 0);
    UndoNode* pop();
    UndoNode* peek();
    void display();
    int size();
    UndoNode* getTop();
    void clear();

    ~Stack();
};
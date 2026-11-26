#pragma once

#include <iostream>
using namespace std;

struct RequestNode
{
    int trackingID;
    int arrivalOrder;
    RequestNode* next;

    RequestNode(int id, int order);
};

class Queue
{
    RequestNode* front;
    RequestNode* rear;
    int count;

public:
    Queue();

    bool isEmpty();
    void enqueue(int trackingID, int arrivalOrder);
    void enqueueFront(int trackingID, int arrivalOrder);
    RequestNode* dequeue();
    bool remove(int trackingID);
    RequestNode* peek();
    void display();
    int size();
    RequestNode* getFront();
    void clear();

    ~Queue();
};
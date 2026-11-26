#pragma once

#include <iostream>
using namespace std;

struct UrgentRequest
{
    int trackingID;
    int priority;
    int arrivalOrder;

    UrgentRequest();
    UrgentRequest(int id, int p, int order);
};

class Heap
{
    UrgentRequest* arr;
    int capacity;
    int count;

public:
    Heap(int size = 10);
    bool hasHigherPriority(UrgentRequest a,UrgentRequest b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void resize();
    bool isEmpty();
    void insert(int trackingID, int priority, int arrivalOrder);
    UrgentRequest* extractMax();
    bool remove(int trackingID);
    UrgentRequest* peek();
    void display();
    int size();
    UrgentRequest* getAt(int index);

    ~Heap();
};
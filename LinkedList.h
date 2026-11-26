#pragma once

#include <iostream>
#include <string>
using namespace std;

struct HistoryNode
{
    int trackingID;
    string status;
    HistoryNode* next;

    HistoryNode(int id, string s)
    {
        trackingID = id;
        status = s;
        next = nullptr;
    }
};

class LinkedList
{
    HistoryNode* head;
    HistoryNode* tail;
    int count;

public:
    LinkedList();

    bool isEmpty();
    void insert(int trackingID, string status);
    void display();
    int size();
    HistoryNode* getHead();
    void clear();

    ~LinkedList();
};
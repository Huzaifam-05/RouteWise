#pragma once
#include <string>
using namespace std;

struct CustomerNode
{
    int customerID;
    string name;
    string phone;
    string address;
    CustomerNode* next;

    CustomerNode(int id, string customerName, string customerPhone, string customerAddress);
};

class CustomerList
{
    CustomerNode* head;
    int count;

public:
    CustomerList();
    bool exists(int id);
    CustomerNode* find(int id);
    bool insert(int id, string name, string phone, string address);
    bool remove(int id);
    void display();
    int size();
    CustomerNode* getHead();
    void clear();
    ~CustomerList();
};
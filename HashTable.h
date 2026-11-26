#pragma once

#include <iostream>
#include <string>
using namespace std;

struct Parcel
{
    int trackingID;
    int customerID;
    string source;
    string destination;
    float weight;
    int priority;
    string status;

    Parcel();
    Parcel(int id, int cID, string s, string d, float w, int p, string st);
};

struct HashNode
{
    Parcel data;
    bool occupied;
    bool deleted;

    HashNode();
};

class HashTable
{
    HashNode* table;
    int capacity;
    int count;

public:
    HashTable(int size = 10);
    ~HashTable();

    int hashFunction(int trackingID);
    void resize();
    void insertWithoutResize(Parcel parcel);
    bool isEmpty();
    bool insert(Parcel parcel);
    Parcel* search(int trackingID);
    bool remove(int trackingID);
    void display();
    int size();
    int getCapacity();
    Parcel* getParcelAt(int index);

};
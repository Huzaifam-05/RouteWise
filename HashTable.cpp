#include "HashTable.h"

Parcel::Parcel()
{
    trackingID = 0;
    customerID = 0;
    weight = 0;
    priority = 0;
    status = "Pending";
}

Parcel::Parcel(int id, int cID, string s, string d, float w, int p, string st)
{
    trackingID = id;
    customerID = cID;
    source = s;
    destination = d;
    weight = w;
    priority = p;
    status = st;
}

HashNode::HashNode()
{
    occupied = false;
    deleted = false;
}

HashTable::HashTable(int size)
{
    if (size < 1)
    {
        size = 10;
    }

    capacity = size;
    count = 0;
    table = new HashNode[capacity];
}

int HashTable::hashFunction(int trackingID)
{
    return (trackingID % capacity + capacity) % capacity;
}

bool HashTable::isEmpty()
{
    return count == 0;
}

void HashTable::insertWithoutResize(Parcel parcel)
{
    int index = hashFunction(parcel.trackingID);
    int start = index;

    while (table[index].occupied)
    {
        index = (index + 1) % capacity;

        if (index == start)
        {
            return;
        }
    }

    table[index].data = parcel;
    table[index].occupied = true;
    table[index].deleted = false;

    count++;
}

void HashTable::resize()
{
    HashNode* oldTable = table;
    int oldCapacity = capacity;

    capacity = capacity * 2;
    table = new HashNode[capacity];

    count = 0;

    for (int i = 0; i < oldCapacity; i++)
    {
        if (oldTable[i].occupied && !oldTable[i].deleted)
        {
            insertWithoutResize(oldTable[i].data);
        }
    }

    delete[] oldTable;
}

bool HashTable::insert(Parcel parcel)
{
    if (search(parcel.trackingID) != nullptr)
    {
        cout << "\t\t\t\t\t\tParcel Already Exists" << endl;
        return false;
    }

    if ((count + 1) * 10 >= capacity * 7)
    {
        resize();
    }

    int index = hashFunction(parcel.trackingID);

    while (table[index].occupied && !table[index].deleted)
    {
        index = (index + 1) % capacity;
    }

    table[index].data = parcel;
    table[index].occupied = true;
    table[index].deleted = false;

    count++;

    return true;
}

Parcel* HashTable::search(int trackingID)
{
    int index = hashFunction(trackingID);
    int start = index;

    while (table[index].occupied || table[index].deleted)
    {
        if (table[index].occupied && !table[index].deleted && table[index].data.trackingID == trackingID)
        {
            return &table[index].data;
        }

        index = (index + 1) % capacity;

        if (index == start)
        {
            break;
        }
    }

    return nullptr;
}

bool HashTable::remove(int trackingID)
{
    int index = hashFunction(trackingID);
    int start = index;

    while (table[index].occupied || table[index].deleted)
    {
        if (table[index].occupied && !table[index].deleted && table[index].data.trackingID == trackingID)
        {
            table[index].occupied = false;
            table[index].deleted = true;

            count--;

            return true;
        }

        index = (index + 1) % capacity;

        if (index == start)
        {
            break;
        }
    }

    return false;
}

void HashTable::display()
{
    if (isEmpty())
    {
        cout << "\t\t\t\t\t\tHash Table is Empty" << endl;
        return;
    }

    for (int i = 0; i < capacity; i++)
    {
        if (table[i].occupied && !table[i].deleted)
        {
            cout << "\t\tIndex: " << i;
            cout << "| Tracking ID: " << table[i].data.trackingID;
            cout << "| Customer ID: " << table[i].data.customerID;
            cout << "| Source: " << table[i].data.source;
            cout << "| Destination: " << table[i].data.destination;
            cout << "| Weight: " << table[i].data.weight;
            cout << "| Priority: " << table[i].data.priority;
            cout << "| Status: " << table[i].data.status << endl;
        }
    }
}

int HashTable::size()
{
    return count;
}

int HashTable::getCapacity()
{
    return capacity;
}

Parcel* HashTable::getParcelAt(int index)
{
    if (index < 0 || index >= capacity || !table[index].occupied || table[index].deleted)
    {
        return nullptr;
    }

    return &table[index].data;
}

HashTable::~HashTable()
{
    delete[] table;
}
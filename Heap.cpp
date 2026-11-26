#include "Heap.h"

UrgentRequest::UrgentRequest()
{
    trackingID = 0;
    priority = 0;
    arrivalOrder = 0;
}

UrgentRequest::UrgentRequest(int id, int p, int order)
{
    trackingID = id;
    priority = p;
    arrivalOrder = order;
}
Heap::Heap(int size)
{
    if (size < 1)
    {
        size = 10;
    }

    capacity = size;
    count = 0;

    arr = new UrgentRequest[capacity];
}

bool Heap::isEmpty()
{
    return count == 0;
}

bool Heap::hasHigherPriority(UrgentRequest a, UrgentRequest b)
{
    if (a.priority > b.priority)
    {
        return true;
    }

    if (a.priority == b.priority && a.arrivalOrder < b.arrivalOrder)
    {
        return true;
    }

    return false;
}

void Heap::resize()
{
    capacity = capacity * 2;

    UrgentRequest* newArr = new UrgentRequest[capacity];

    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }

    delete[] arr;
    arr = newArr;
}

void Heap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (hasHigherPriority(arr[index], arr[parent]))
        {
            UrgentRequest temp = arr[index];
            arr[index] = arr[parent];
            arr[parent] = temp;

            index = parent;
        }
        else
        {
            break;
        }
    }
}

void Heap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;

        if (left < count && hasHigherPriority(arr[left], arr[highest]))
        {
            highest = left;
        }

        if (right < count && hasHigherPriority(arr[right], arr[highest]))
        {
            highest = right;
        }

        if (highest != index)
        {
            UrgentRequest temp = arr[index];
            arr[index] = arr[highest];
            arr[highest] = temp;

            index = highest;
        }
        else
        {
            break;
        }
    }
}

void Heap::insert(int trackingID, int priority, int arrivalOrder)
{
    if (count == capacity)
    {
        resize();
    }

    arr[count] = UrgentRequest(trackingID, priority, arrivalOrder);

    heapifyUp(count);

    count++;
}

UrgentRequest* Heap::extractMax()
{
    if (isEmpty())
    {
        return nullptr;
    }

    UrgentRequest* result = new UrgentRequest(arr[0]);

    arr[0] = arr[count - 1];
    count--;

    if (count > 0)
    {
        heapifyDown(0);
    }

    return result;
}

bool Heap::remove(int trackingID)
{
    for (int i = 0; i < count; i++)
    {
        if (arr[i].trackingID == trackingID)
        {
            arr[i] = arr[count - 1];
            count--;

            if (i < count)
            {
                if (i > 0 && hasHigherPriority(arr[i], arr[(i - 1) / 2]))
                {
                    heapifyUp(i);
                }
                else
                {
                    heapifyDown(i);
                }
            }

            return true;
        }
    }

    return false;
}

UrgentRequest* Heap::peek()
{
    if (isEmpty())
    {
        return nullptr;
    }

    return &arr[0];
}

void Heap::display()
{
    if (isEmpty())
    {
        cout << "\t\t\t\t\t\tHeap is Empty" << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "\t\t\t\t\tTracking ID: " << arr[i].trackingID;
        cout << "| Priority: " << arr[i].priority;
        cout << "| Arrival: " << arr[i].arrivalOrder << endl;
    }
}

int Heap::size()
{
    return count;
}

UrgentRequest* Heap::getAt(int index)
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }

    return &arr[index];
}

Heap::~Heap()
{
    delete[] arr;
}
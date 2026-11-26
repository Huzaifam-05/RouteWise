#include "Queue.h"


RequestNode::RequestNode(int id, int order)
{
    trackingID = id;
    arrivalOrder = order;
    next = nullptr;
}

Queue::Queue()
{
    front = rear = nullptr;
    count = 0;
}

bool Queue::isEmpty()
{
    return count == 0;
}

void Queue::enqueue(int trackingID, int arrivalOrder)
{
    RequestNode* newNode = new RequestNode(trackingID, arrivalOrder);

    if (isEmpty())
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    count++;
}

void Queue::enqueueFront(int trackingID, int arrivalOrder)
{
    RequestNode* newNode = new RequestNode(trackingID, arrivalOrder);

    if (isEmpty())
    {
        front = rear = newNode;
    }
    else
    {
        newNode->next = front;
        front = newNode;
    }

    count++;
}

RequestNode* Queue::dequeue()
{
    if (isEmpty())
    {
        return nullptr;
    }

    RequestNode* temp = front;
    front = front->next;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    temp->next = nullptr;
    count--;

    return temp;
}

bool Queue::remove(int trackingID)
{
    RequestNode* current = front;
    RequestNode* previous = nullptr;

    while (current != nullptr)
    {
        if (current->trackingID == trackingID)
        {
            if (previous == nullptr)
            {
                front = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            if (current == rear)
            {
                rear = previous;
            }

            delete current;
            count--;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

RequestNode* Queue::peek()
{
    return front;
}

void Queue::display()
{
    RequestNode* temp = front;

    if (isEmpty())
    {
        cout << "\t\t\t\t\t\t\tQueue is Empty" << endl;
        return;
    }

    while (temp != nullptr)
    {
        cout << "\t\t\t\t\t\tTracking ID: " << temp->trackingID;
        cout << "| Arrival: " << temp->arrivalOrder << endl;

        temp = temp->next;
    }
}

int Queue::size()
{
    return count;
}

RequestNode* Queue::getFront()
{
    return front;
}

void Queue::clear()
{
    RequestNode* temp = front;

    while (temp != nullptr)
    {
        front = front->next;
        delete temp;
        temp = front;
    }

    rear = nullptr;
    count = 0;
}

Queue::~Queue()
{
    clear();
}
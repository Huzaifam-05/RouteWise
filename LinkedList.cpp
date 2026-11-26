#include "LinkedList.h"

LinkedList::LinkedList()
{
    head = tail = nullptr;
    count = 0;
}

bool LinkedList::isEmpty()
{
    return count == 0;
}

void LinkedList::insert(int trackingID, string status)
{
    HistoryNode* newNode = new HistoryNode(trackingID, status);

    if (isEmpty())
    {
        head = tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }

    count++;
}

void LinkedList::display()
{
    HistoryNode* temp = head;

    if (isEmpty())
    {
        cout << "\t\t\t\t\t\tNo Delivery History" << endl;
        return;
    }

    while (temp != nullptr)
    {
        cout << "\t\t\t\t\t\tTracking ID: " << temp->trackingID;
        cout << "| Status: " << temp->status << endl;

        temp = temp->next;
    }
}

int LinkedList::size()
{
    return count;
}

HistoryNode* LinkedList::getHead()
{
    return head;
}

void LinkedList::clear()
{
    HistoryNode* temp = head;

    while (temp != nullptr)
    {
        head = head->next;
        delete temp;
        temp = head;
    }

    tail = nullptr;
    count = 0;
}

LinkedList::~LinkedList()
{
    clear();
}
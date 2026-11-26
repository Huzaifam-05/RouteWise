#include "Stack.h"

UndoNode::UndoNode(int id, string previous, string current, int type, int p, int order)
{
    trackingID = id;
    previousStatus = previous;
    currentStatus = current;
    requestType = type;
    priority = p;
    arrivalOrder = order;
    next = nullptr;
}

Stack::Stack()
{
    top = nullptr;
    count = 0;
}

bool Stack::isEmpty()
{
    return count == 0;
}

void Stack::push(int trackingID, string previousStatus, string currentStatus, int requestType, int priority, int arrivalOrder)
{
    UndoNode* newNode = new UndoNode(trackingID, previousStatus, currentStatus, requestType, priority, arrivalOrder);

    newNode->next = top;
    top = newNode;

    count++;
}

UndoNode* Stack::pop()
{
    if (isEmpty())
    {
        return nullptr;
    }

    UndoNode* temp = top;
    top = top->next;

    temp->next = nullptr;
    count--;

    return temp;
}

UndoNode* Stack::peek()
{
    return top;
}

void Stack::display()
{
    UndoNode* temp = top;

    if (isEmpty())
    {
        cout << "\t\t\t\t\t\tUndo Stack is Empty" << endl;
        return;
    }

    while (temp != nullptr)
    {
        cout << "\t\t\tTracking ID: " << temp->trackingID;
        cout << "| Previous: " << temp->previousStatus;
        cout << "| Current: " << temp->currentStatus << endl;

        temp = temp->next;
    }
}

int Stack::size()
{
    return count;
}

UndoNode* Stack::getTop()
{
    return top;
}

void Stack::clear()
{
    UndoNode* temp = top;

    while (temp != nullptr)
    {
        top = top->next;
        delete temp;
        temp = top;
    }

    count = 0;
}

Stack::~Stack()
{
    clear();
}
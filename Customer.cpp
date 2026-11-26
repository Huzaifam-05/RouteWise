#include "Customer.h"
#include <iostream>

using namespace std;

CustomerNode::CustomerNode(int id, string customerName, string customerPhone, string customerAddress)
{
    customerID = id;
    name = customerName;
    phone = customerPhone;
    address = customerAddress;
    next = nullptr;
}

CustomerList::CustomerList()
{
    head = nullptr;
    count = 0;
}

bool CustomerList::exists(int id)
{
    return find(id) != nullptr;
}

CustomerNode* CustomerList::find(int id)
{
    CustomerNode* current = head;

    while (current != nullptr)
    {
        if (current->customerID == id)
        {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

bool CustomerList::insert(int id, string name, string phone, string address)
{
    if (id <= 0 || name.empty() || phone.empty() || address.empty() || exists(id))
    {
        return false;
    }

    CustomerNode* node = new CustomerNode(id, name, phone, address);

    node->next = head;
    head = node;

    count++;

    return true;
}

bool CustomerList::remove(int id)
{
    CustomerNode* current = head;
    CustomerNode* previous = nullptr;

    while (current != nullptr)
    {
        if (current->customerID == id)
        {
            if (previous == nullptr)
            {
                head = current->next;
            }
            else
            {
                previous->next = current->next;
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

void CustomerList::display()
{
    if (head == nullptr)
    {
        cout << "\t\t\t\t\t\tNo customers registered.\n";
        return;
    }

    CustomerNode* current = head;
    cout << endl;

    while (current != nullptr)
    {
        cout << "\t\t\t\tCustomer ID: " << current->customerID;
        cout << "| Name: " << current->name;
        cout << "| Phone: " << current->phone;
        cout << "| Address: " << current->address << '\n';

        current = current->next;
    }
}
int CustomerList::size()
{
    return count;
}

CustomerNode* CustomerList::getHead()
{
    return head;
}

void CustomerList::clear()
{
    while (head != nullptr)
    {
        CustomerNode* temp = head;

        head = head->next;

        delete temp;
    }

    count = 0;
}

CustomerList::~CustomerList()
{
    clear();
}
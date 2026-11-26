#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <windows.h>

#include "Customer.h"   
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "BST.h"
#include "AVL.h"
#include "Heap.h"
#include "Graph.h"
#include "HashTable.h"
using namespace std;

class RouteWise
{
    CustomerList customers;
    HashTable parcels;
    Queue normalQueue;
    Heap urgentHeap;
    Stack undoStack;
    LinkedList deliveryHistory;
    Graph cityNetwork;

    int nextArrival;
    int nextTrackingID;
    int nextCustomerID;
    int operationsCount;

public:
    RouteWise()
    {
        nextArrival = 1;
        nextTrackingID = 6001;
        nextCustomerID = 105;
        operationsCount = 0;
        loadData();
    }

    void loadData()
    {
        ifstream in("RouteWiseData.txt");

        if (!in)
        {
            cout << "\n\t\t\t\t\t\tNo saved data found. Starting with an empty system.\n";
            return;
        }

        string tag;

        while (in >> tag)
        {
            if (tag == "CUSTOMERS")
            {
                while (in >> tag && tag != "END_CUSTOMERS")
                {
                    int id;
                    string name, phone, address;

                    in >> id >> quoted(name) >> quoted(phone) >> quoted(address);

                    if (id > 0)
                    {
                        customers.insert(id, name, phone, address);

                        if (id >= nextCustomerID)
                        {
                            nextCustomerID = id + 1;
                        }
                    }
                }
            }
            else if (tag == "LOCATIONS")
            {
                while (in >> tag && tag != "END_LOCATIONS")
                {
                    string name;

                    in >> quoted(name);

                    if (tag == "L")
                    {
                        cityNetwork.addLocation(name);
                    }
                }
            }
            else if (tag == "ROADS")
            {
                while (in >> tag && tag != "END_ROADS")
                {
                    string a, b;
                    int weight;

                    in >> quoted(a) >> quoted(b) >> weight;

                    if (tag == "R")
                    {
                        cityNetwork.addRoad(a, b, weight);
                    }
                }
            }
            else if (tag == "PARCELS")
            {
                while (in >> tag && tag != "END_PARCELS")
                {
                    int id, customerID, priority;
                    float weight;
                    string source, destination, status;

                    in >> id >> customerID >> quoted(source) >> quoted(destination) >> weight >> priority >> quoted(status);

                    if (tag == "P")
                    {
                        parcels.insert(Parcel(id, customerID, source, destination, weight, priority, status));

                        if (id >= nextTrackingID)
                        {
                            nextTrackingID = id + 1;
                        }
                    }
                }
            }
            else if (tag == "NORMAL_QUEUE")
            {
                while (in >> tag && tag != "END_NORMAL_QUEUE")
                {
                    int id, order;

                    in >> id >> order;

                    if (tag == "Q")
                    {
                        normalQueue.enqueue(id, order);

                        if (order >= nextArrival)
                        {
                            nextArrival = order + 1;
                        }
                    }
                }
            }
            else if (tag == "URGENT_QUEUE")
            {
                while (in >> tag && tag != "END_URGENT_QUEUE")
                {
                    int id, priority, order;

                    in >> id >> priority >> order;

                    if (tag == "U")
                    {
                        urgentHeap.insert(id, priority, order);

                        if (order >= nextArrival)
                        {
                            nextArrival = order + 1;
                        }
                    }
                }
            }
            else if (tag == "HISTORY")
            {
                while (in >> tag && tag != "END_HISTORY")
                {
                    int id;
                    string status;

                    in >> id >> quoted(status);

                    if (tag == "H")
                    {
                        deliveryHistory.insert(id, status);
                    }
                }
            }
            else
            {
                cout << "\n\t\t\t\t\t\tInvalid data file format.\n";
                return;
            }
        }

        cout << "\n\t\t\t\t\t\tSaved data loaded from RouteWiseData.txt\n";
        waitAndClear();

    }

    bool saveData()
    {
        ofstream out("RouteWiseData.txt");

        if (!out)
        {
            cout << "\n\t\t\t\t\t\tUnable to write data file.\n";
            return false;
        }

        out << "CUSTOMERS\n";

        for (CustomerNode* c = customers.getHead(); c; c = c->next)
        {
            out << "C " << c->customerID << ' ' << quoted(c->name) << ' ' << quoted(c->phone) << ' ' << quoted(c->address) <<'\n';
        }

        out << "END_CUSTOMERS\n\n";

        out << "LOCATIONS\n";

        for (int i = 0; i < cityNetwork.size(); i++)
        {
            out << "L " << quoted(cityNetwork.getLocationName(i)) << '\n';
        }

        out << "END_LOCATIONS\n\n";

        out << "ROADS\n";

        for (int i = 0; i < cityNetwork.size(); i++)
        {
            for (int j = i + 1; j < cityNetwork.size(); j++)
            {
                int weight = cityNetwork.getRoadWeight(i, j);

                if (weight > 0)
                {
                    out << "R "
                        << quoted(cityNetwork.getLocationName(i)) << ' '
                        << quoted(cityNetwork.getLocationName(j)) << ' '
                        << weight << '\n';
                }
            }
        }

        out << "END_ROADS\n\n";

        out << "PARCELS\n";

        for (int i = 0; i < parcels.getCapacity(); i++)
        {
            Parcel* p = parcels.getParcelAt(i);

            if (p != nullptr)
            {
                out << "P "
                    << p->trackingID << ' '
                    << p->customerID << ' '
                    << quoted(p->source) << ' '
                    << quoted(p->destination) << ' '
                    << p->weight << ' '
                    << p->priority << ' '
                    << quoted(p->status) << '\n';
            }
        }

        out << "END_PARCELS\n\n";

        out << "NORMAL_QUEUE\n";

        for (RequestNode* q = normalQueue.getFront(); q; q = q->next)
        {
            out << "Q " << q->trackingID << ' '
                << q->arrivalOrder << '\n';
        }

        out << "END_NORMAL_QUEUE\n\n";

        out << "URGENT_QUEUE\n";

        for (int i = 0; i < urgentHeap.size(); i++)
        {
            UrgentRequest* u = urgentHeap.getAt(i);

            out << "U "
                << u->trackingID << ' '
                << u->priority << ' '
                << u->arrivalOrder << '\n';
        }

        out << "END_URGENT_QUEUE\n\n";

        out << "HISTORY\n";

        for (HistoryNode* h = deliveryHistory.getHead(); h; h = h->next)
        {
            out << "H " << h->trackingID << ' '
                << quoted(h->status) << '\n';
        }

        out << "END_HISTORY\n";

        out.close();

        if (!out)
        {
            cout << "\n\t\t\t\t\t\tError while saving data.\n";
            return false;
        }

        cout << "\n\t\t\t\t\t\t  Data saved successfully to RouteWiseData.txt\n";
        return true;
    }

    void color(int c)
    {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
    }

    void run()
    {
        bool running = true;

        while (running)
        {
            showMenu();

            int section;
            cin >> section;
            cout << endl;
            cout << endl;
            while (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');

                color(12);
                cout << "\t\t\t\t\t\t\tInvalid input! Enter a number: ";
                color(7);
                cin >> section;
            }

            cin.ignore(1000, '\n');

            if (section == 5)
            {
                saveData();
                color(10);
                cout << "\n\t\t\t\t\t\t\t\tGoodbye from RouteWise.\n\n\n\n\n\n";
                color(7);
                running = false;
                continue;
            }

            if (section < 1 || section > 4)
            {
                color(12);
                cout << "\n\t\t\t\t\t\tInvalid section. Select 1-5.\n";
                color(7);
                waitAndClear();
                continue;
            }

            bool inSection = true;

            while (inSection)
            {
                showSectionMenu(section);

                int choice;
                cin >> choice;
                cout << endl;

                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');

                    color(12);
                    cout << "\t\t\t\t\t\tInvalid input! Enter a number: ";
                    color(7);
                    cin >> choice;
                }

                cin.ignore(1000, '\n');

                if (choice == 0)
                {
                    inSection = false;
                    continue;
                }

                if (section == 1)
                {
                    switch (choice)
                    {
                    case 1: registerCustomer(); break;
                    case 2: registerParcel(); break;
                    case 3: searchParcel(); break;
                    case 4: markDelivered(); break;
                    case 5: displayPendingDeliveries(); break;
                    case 6: displayParcelRecords(); break;
                    case 7: customers.display(); break;

                    default:
                        cout << "\n\t\t\t\t\t\tInvalid option. Select 1-7.\n";
                        break;
                    }
                }
                else if (section == 2)
                {
                    switch (choice)
                    {
                    case 1: addDeliveryRequest(false); break;
                    case 2: addDeliveryRequest(true); break;
                    case 3: processNextDelivery(); break;
                    case 4: undoLastOperation(); break;

                    default:
                        cout << "\n\t\t\t\t\t\tInvalid option. Select 1-4.\n";
                        break;
                    }
                }
                else if (section == 3)
                {
                    switch (choice)
                    {
                    case 1:
                        cityNetwork.display();
                        break;

                    case 2:
                    {
                        string s;
                        cout << "\n\t\t\t\t\t\tStarting location: ";
                        getline(cin, s);
                        cityNetwork.BFS(s);
                        break;
                    }

                    case 3:
                    {
                        string s;
                        cout << "\n\t\t\t\t\t\tStarting location: ";
                        getline(cin, s);
                        cityNetwork.DFS(s);
                        break;
                    }

                    case 4:
                    {
                        string s, d;
                        cout << "\n\t\t\t\t\t\tSource location: ";
                        getline(cin, s);

                        cout << "\t\t\t\t\t\tDestination location: ";
                        getline(cin, d);

                        cityNetwork.shortestPath(s, d);
                        break;
                    }

                    case 5: cityNetwork.PrimMST(); break;
                    case 6: addLocation(); break;
                    case 7: addRoad(); break;
                    case 8: checkReachability(); break;

                    default:
                        cout << "\n\t\t\t\t\t\tInvalid option. Select 1-8.\n";
                        break;
                    }
                }
                else if (section == 4)
                {
                    switch (choice)
                    {
                    case 1:
                        compareTrees();
                        break;

                    case 2:
                        displayStatistics();
                        cout << "\n\t\t\t\t\t\tDelivery history:\n";
                        deliveryHistory.display();
                        break;

                    case 3:
                        saveData();
                        break;

                    default:
                        cout << "\n\t\t\t\t\t\tInvalid option. Select 1-3.\n";
                        break;
                    }
                }

                waitAndClear();
            }
        }

        color(7);
    }

    void showSectionMenu(int section)
    {
        system("cls");

        color(11);
        cout << "\n\n\t\t\t\t\t\t ROUTEWISE | ";

        color(15);

        if (section == 1)
            cout << "CUSTOMER & PARCEL MANAGEMENT\n";
        else if (section == 2)
            cout << "\tDELIVERY OPERATIONS\n";
        else if (section == 3)
            cout << "\tCITY NETWORK & ROUTING\n";
        else if (section == 4)
            cout << "\tDATA & ANALYSIS\n";

        color(8);
        cout << "\t\t\t\t\t\t-----------------------------------------------\n\n";

        color(7);

        if (section == 1)
        {
            cout << "\t\t\t\t\t\t1. Register Customer\n";
            cout << "\t\t\t\t\t\t2. Register Parcel\n";
            cout << "\t\t\t\t\t\t3. Search Parcel\n";
            cout << "\t\t\t\t\t\t4. Mark Parcel Delivered\n";
            cout << "\t\t\t\t\t\t5. Pending Deliveries\n";
            cout << "\t\t\t\t\t\t6. Parcel Records\n";
            cout << "\t\t\t\t\t\t7. Show Customers\n";
        }
        else if (section == 2)
        {
            cout << "\t\t\t\t\t\t1. Add Normal Request\n";
            cout << "\t\t\t\t\t\t2. Add Urgent Request\n";
            cout << "\t\t\t\t\t\t3. Process Delivery\n";
            cout << "\t\t\t\t\t\t4. Undo Operation\n";
        }
        else if (section == 3)
        {
            cout << "\t\t\t\t\t\t1. Display City Network\n";
            cout << "\t\t\t\t\t\t2. Breadth First Search (BFS)\n";
            cout << "\t\t\t\t\t\t3. Depth First Search (DFS)\n";
            cout << "\t\t\t\t\t\t4. Shortest Route\n";
            cout << "\t\t\t\t\t\t5. Minimum Spanning Tree (MST)\n";
            cout << "\t\t\t\t\t\t6. Add Location\n";
            cout << "\t\t\t\t\t\t7. Add Road\n";
            cout << "\t\t\t\t\t\t8. Check Reachability\n";
        }
        else if (section == 4)
        {
            cout << "\t\t\t\t\t\t1. Compare BST and AVL\n";
            cout << "\t\t\t\t\t\t2. System Statistics & History\n";
            cout << "\t\t\t\t\t\t3. Save Data\n";
        }

        cout << "\n";

        color(8);
        cout << "\t\t\t\t\t\t-----------------------------------------------\n";

        color(7);
        cout << "\t\t\t\t\t\t0. Back to Main Menu\n\n";
        cout << "\t\t\t\t\t\tSelect an option: ";
    }

    void showMenu()
    {
        system("cls");

        color(3);
        cout << "\n\n\n\n\n\n\n\n\n";
        cout << "\t\t\t\t\t\t\t ==================================\n";
        cout << "\t\t\t\t\t\t\t ROUTEWISE | PARCEL DELIVERY SYSTEM\n";
        cout << "\t\t\t\t\t\t\t ==================================\n\n";

        color(7);
        cout << "\t\t\t\t     +--------------------------------+    +--------------------------------+\n";

        cout << "\t\t\t\t     ";
        cout << "|";
        cout << "     1. CUSTOMER & PARCEL       ";
        cout << "|    |";
        cout << "          2. DELIVERY           ";
        cout << "|\n";
        cout << "\t\t\t\t     +--------------------------------+    +--------------------------------+\n\n\n";

        cout << "\t\t\t\t     +--------------------------------+    +--------------------------------+\n";

        cout << "\t\t\t\t     ";
        cout << "|";
        cout << "        3. CITY NETWORK         ";
        cout << "|    |";
        cout << "       4. DATA & ANALYSIS       ";
        cout << "|\n";

        cout << "\t\t\t\t     +--------------------------------+    +--------------------------------+\n\n";

        color(2);
        cout << "\t\t\t\t\t\t\t\t    [ 5. EXIT ]\n\n";

        color(8);
        cout << "\t\t\t\t\t\t\t\t Select a section: ";

        color(7);
    }

    void clearScreen()
    {
        system("cls");
    }

    void waitAndClear()
    {
        cout << "\n\t\t\t\t\t\tPress ENTER to continue...";
        cin.ignore(1000, '\n');
        cin.get();
        clearScreen();
    }

    void recordStatus(Parcel* parcel, string status)
    {
        if (parcel == nullptr)
        {
            return;
        }

        parcel->status = status;
        deliveryHistory.insert(parcel->trackingID, status);
    }

    void registerCustomer()
    {
        int id;

        cout << "\n\t\t\t\t\t\tCustomer ID (0 = automatic): ";
        cin >> id;

        if (id < 0)
        {
            cout << "\t\t\t\t\t\tCustomer ID cannot be negative.\n";
            return;
        }

        if (id == 0)
        {
            id = nextCustomerID;
        }

        string name, phone, address;

        cout << "\t\t\t\t\t\tCustomer name: ";
        getline(cin >> ws, name);

        cout << "\t\t\t\t\t\tPhone number: ";
        getline(cin >> ws, phone);

        cout << "\t\t\t\t\t\tAddress: ";
        getline(cin >> ws, address);

        if (customers.insert(id, name, phone, address))
        {
            if (id >= nextCustomerID)
            {
                nextCustomerID = id + 1;
            }

            undoStack.push(id, "Not Registered", "Registered", 5);
            operationsCount++;

            cout << "\n\t\t\t\t\t\tCustomer registered. ID: " << id << '\n';
        }
        else
        {
            cout << "\n\t\t\t\t\t\tInvalid customer information or ID already exists.\n";
        }
    }

    void registerParcel()
    {

        int customerID;
        cout << "\n\t\t\t\t\t\tCustomer ID: ";
        cin >> customerID;
        if (!customers.exists(customerID))
        {
            cout << "\t\t\t\t\t\tCustomer not found.\n";
            return;
        }
        string source, destination;
        cout << "\t\t\t\t\t\tSource location: ";
        getline(cin >> ws, source);
        cout << "\t\t\t\t\t\tDestination location: ";
        getline(cin >> ws, destination);
        if (cityNetwork.findLocation(source) == -1 || cityNetwork.findLocation(destination) == -1)
        {
            cout << "\t\t\t\t\t\tBoth locations must exist in the network.\n";
            return;
        }
        float weight;

        int priority;
        cout << "\t\t\t\t\t\tWeight (kg): ";
        cin >> weight;
        cout << "\t\t\t\t\t\tPriority (1-10): ";
        cin >> priority;
        if (weight <= 0 || priority < 1 || priority > 10)
        {
            cout << "\t\t\t\t\t\tWeight must be positive and priority 1-10.\n";
            return;
        }

        int id = nextTrackingID;

        Parcel newParcel(id, customerID, source, destination, weight, priority, "Registered");

        if (!parcels.insert(newParcel))
        {
            cout << "\n\t\t\t\t\t\tParcel registration failed.\n";
            return;
        }

        nextTrackingID++;

        undoStack.push(id, "Not Registered", "Registered", 4, priority, 0);
        deliveryHistory.insert(id, "Registered");
        operationsCount++;

        cout << "\n\t\t\t\t\t\tParcel registered. Tracking ID: " << id << '\n';
    }

    void searchParcel()
    {
        int id;
        cout << "\n\t\t\t\t\t\tTracking ID: ";
        cin >> id;
        Parcel* p = parcels.search(id);
        if (!p)
        {
            cout << "\t\t\t\t\t\tParcel not found.\n";
            return;
        }
        cout << "\n\t\t\t\t\t\tTracking ID : " << p->trackingID << "\n\t\t\t\t\t\tCustomer ID : " << p->customerID
            << "\n\t\t\t\t\t\tRoute       : " << p->source << " -> " << p->destination
            << "\n\t\t\t\t\t\tWeight      : " << p->weight << " kg\n\t\t\t\t\t\tPriority    : " << p->priority
            << "\n\t\t\t\t\t\tStatus      : " << p->status << '\n';
    }

    void checkReachability()
    {
        string source, destination;

        cout << "\n\t\t\t\t\t\tSource location: ";
        getline(cin >> ws, source);

        cout << "\t\t\t\t\t\tDestination location: ";
        getline(cin >> ws, destination);

        if (cityNetwork.findLocation(source) == -1 || cityNetwork.findLocation(destination) == -1)
        {
            cout << "\n\t\t\t\t\t\tOne or both locations do not exist.\n";
            return;
        }

        if (cityNetwork.isReachable(source, destination))
        {
            cout << "\n\t\t\t\t\t\tDestination is reachable from source.\n";
        }
        else
        {
            cout << "\n\t\t\t\t\t\tDestination is NOT reachable from source.\n";
        }
    }

    void addDeliveryRequest(bool urgent)
    {

        int id;
        cout << "\n\t\t\t\t\t\tParcel tracking ID: ";
        cin >> id;
        Parcel* p = parcels.search(id);
        if (!p)
        {
            cout << "\t\t\t\t\t\tParcel not found.\n";
            return;
        }
        if (p->status == "Delivered" || p->status == "In Transit" || p->status == "Queued" || p->status == "Urgent Queued")
        {
            cout << "\n\t\t\t\t\t\tParcel already has an active request or is complete.\n";
            return;
        }

        int order = nextArrival++;
        if (urgent)
        {
            urgentHeap.insert(id, p->priority, order);
        }
        else
        {
            normalQueue.enqueue(id, order);
        }
        string old = p->status;
        recordStatus(p, urgent ? "Urgent Queued" : "Queued");
        undoStack.push(id, old, p->status, urgent ? 2 : 1, p->priority, order);
        operationsCount++;
        cout << "\n\t\t\t\t\t\t" << (urgent ? "Urgent" : "Normal") << " request added.\n";
    }

    void processNextDelivery()
    {
        if (urgentHeap.isEmpty() && normalQueue.isEmpty())
        {
            cout << "\n\t\t\t\t\t\tNo requests are waiting.\n";
            return;
        }

        int id, priority = 0, order = 0;

        if (!urgentHeap.isEmpty())
        {
            UrgentRequest* request = urgentHeap.extractMax();

            id = request->trackingID;
            priority = request->priority;
            order = request->arrivalOrder;

            delete request;
        }
        else
        {
            RequestNode* request = normalQueue.dequeue();

            id = request->trackingID;
            order = request->arrivalOrder;

            delete request;
        }

        Parcel* p = parcels.search(id);

        if (!p)
        {
            cout << "\t\t\t\t\t\tQueued parcel record missing.\n";
            return;
        }

        string old = p->status;

        recordStatus(p, "In Transit");
        undoStack.push(id, old, "In Transit", 3, priority, order);
        operationsCount++;

        cout << "\n\t\t\t\t\t\tDispatched parcel " << id << ": "
            << p->source << " -> " << p->destination << '\n';

        cityNetwork.shortestPath(p->source, p->destination);

        Heap remainingUrgent(urgentHeap.size());

        for (int i = 0; i < urgentHeap.size(); i++)
        {
            UrgentRequest* request = urgentHeap.getAt(i);

            remainingUrgent.insert(
                request->trackingID,
                request->priority,
                request->arrivalOrder
            );
        }

        cout << "\n\t\t\t\t\t\tRemaining Delivery Sequence:\n\n";

        bool first = true;
        cout << "\t\t\t\t\t\t";

        while (!remainingUrgent.isEmpty())
        {
            UrgentRequest* request = remainingUrgent.extractMax();

            if (!first)
                cout << " -> ";

            cout << request->trackingID;

            first = false;

            delete request;
        }

        RequestNode* current = normalQueue.getFront();

        while (current != nullptr)
        {
            if (!first)
                cout << " -> ";

            cout << current->trackingID;

            first = false;
            current = current->next;
        }

        if (first)
            cout << "No pending deliveries.";

        cout << "\n";
    }

    void markDelivered()
    {
        int id;
        cout << "\n\t\t\t\t\t\tTracking ID: ";
        cin >> id;

        Parcel* p = parcels.search(id);

        if (!p)
        {
            cout << "\t\t\t\t\t\tParcel not found.\n";
            return;
        }

        if (p->status != "In Transit")
        {
            cout << "\t\t\t\t\t\tOnly parcels in transit can be marked delivered.\n";
            return;
        }

        recordStatus(p, "Delivered");
        undoStack.push(id, "In Transit", "Delivered", 4, p->priority, 0);
        operationsCount++;

        cout << "\n\t\t\t\t\t\tParcel " << id << " marked as delivered.\n";

        Heap remainingUrgent(urgentHeap.size());

        for (int i = 0; i < urgentHeap.size(); i++)
        {
            UrgentRequest* request = urgentHeap.getAt(i);

            remainingUrgent.insert(
                request->trackingID,
                request->priority,
                request->arrivalOrder
            );
        }

        cout << "\n\t\t\t\t\t\tRemaining Delivery Sequence:\n";

        bool first = true;

        cout << "\t\t\t\t\t\t";

        while (!remainingUrgent.isEmpty())
        {
            UrgentRequest* request = remainingUrgent.extractMax();

            if (!first)
                cout << " -> ";

            cout << request->trackingID;

            first = false;
            delete request;
        }
        for (RequestNode* q = normalQueue.getFront(); q != nullptr; q = q->next)
        {
            if (!first)
                cout << " -> ";

            cout << q->trackingID;
            first = false;
        }

        if (first)
            cout << "No pending deliveries.";

        cout << "\n";
    }

    void undoLastOperation()
    {
        if (undoStack.isEmpty())
        {
            cout << "\n\t\t\t\t\t\tNothing to undo.\n";
            return;
        }

        UndoNode* action = undoStack.pop();

        int id = action->trackingID;
        Parcel* p = parcels.search(id);

        bool success = false;

        if (action->requestType == 5)
        {
            success = customers.remove(id);

            if (success)
            {
                cout << "\n\t\t\t\t\t\tCustomer registration undone.\n";
            }
        }
        else if (action->requestType == 4 && action->previousStatus == "Not Registered")
        {
            success = parcels.remove(id);

            if (success)
            {
                cout << "\n\t\t\t\t\t\tParcel registration undone.\n";
            }
        }
        else if (p != nullptr)
        {
            if (p->status != action->currentStatus)
            {
                success = false;
            }
            else
            {
                if (action->requestType == 1)
                {
                    success = normalQueue.remove(id);
                }
                else if (action->requestType == 2)
                {
                    success = urgentHeap.remove(id);
                }
                else if (action->requestType == 3)
                {
                    if (action->previousStatus == "Queued")
                    {
                        normalQueue.enqueueFront(id, action->arrivalOrder);
                        success = true;
                    }
                    else if (action->previousStatus == "Urgent Queued")
                    {
                        urgentHeap.insert(id, action->priority, action->arrivalOrder);
                        success = true;
                    }
                }
                else if (action->requestType == 4)
                {
                    success = true;
                }

                if (success)
                {
                    p->status = action->previousStatus;
                    deliveryHistory.insert(id, "Undo -> " + p->status);

                    cout << "\n\t\t\t\t\t\tLast operation undone for parcel " << id << ".\n";
                }
            }
        }

        if (success)
        {
            if (operationsCount > 0)
            {
                operationsCount--;
            }
        }
        else
        {
            cout << "\n\t\t\t\t\t\tUndo failed. The original operation was not changed.\n";

            undoStack.push(action->trackingID, action->previousStatus, action->currentStatus, action->requestType, action->priority, action->arrivalOrder);
        }

        delete action;
    }

    void displayPendingDeliveries()
    {
        cout << "\n\t\t\t\t\t\tURGENT REQUESTS (priority heap)\n";
        urgentHeap.display();
        cout << "\n\t\t\t\t\t\tNORMAL REQUESTS (FIFO queue)\n";
        normalQueue.display();
    }

    void displayParcelRecords()
    {
        if (parcels.isEmpty())
        {
            cout << "\n\t\t\t\t/t/tNo parcel records.\n";
            return;
        }
        for (int i = 0; i < parcels.getCapacity(); i++)
        {
            Parcel* p = parcels.getParcelAt(i);
            if (p)
            {
                cout << "\n\t\t\t\t\t  #" << p->trackingID << " | Customer " << p->customerID << " | "
                    << p->source << " -> " << p->destination << " | " << p->weight << " kg | Priority "
                    << p->priority << " | " << p->status;
            }
        }
        cout << '\n';
    }

    void compareTrees()
    {
        BST bst;
        AVL avl;

        int count = 0;
        int searchID = -1;

        for (int i = 0; i < parcels.getCapacity(); i++)
        {
            Parcel* p = parcels.getParcelAt(i);

            if (p != nullptr)
            {
                bst.insert(p->trackingID);
                avl.insert(p->trackingID);

                searchID = p->trackingID;
                count++;
            }
        }

        if (count == 0)
        {
            cout << "\n\t\t\t\t\t\tNo parcel IDs to compare.\n";
            return;
        }

        cout << "\n\t\t\t\t\t\tNumber of parcels: " << count << '\n';

        cout << "\t\t\t\t\t\tBST inorder: ";
        bst.inorder();

        cout << "\t\t\t\t\t\tAVL inorder: ";
        avl.inorder();

        cout << "\t\t\t\t\t\tBST height: " << bst.height();
        cout << " | AVL height: " << avl.height() << '\n';

        cout << "\t\t\t\t\t\tSearch ID: " << searchID << '\n';

        cout << "\t\t\t\t\t\tBST search steps: " << bst.searchSteps(searchID) << '\n';

        cout << "\t\t\t\t\t\tAVL search steps: " << avl.searchSteps(searchID) << '\n';
    }

    void displayStatistics()
    {

        int delivered = 0, transit = 0, registered = 0, queued = 0;
        for (int i = 0; i < parcels.getCapacity(); i++)
        {
            Parcel* p = parcels.getParcelAt(i);
            if (!p)
            {
                continue;
            }
            if (p->status == "Delivered")
            {
                delivered++;
            }
            else if (p->status == "In Transit")
            {
                transit++;
            }
            else if (p->status == "Registered")
            {
                registered++;
            }
            else if (p->status == "Queued" || p->status == "Urgent Queued")
            {
                queued++;
            }
        }
        cout << "\n\t\t\t\t\t\tCUSTOMERS: " << customers.size() << "\n\t\t\t\t\t\tPARCELS: " << parcels.size()
            << "\n\t\t\t\t\t\tRegistered: " << registered << " | Queued: " << queued
            << " | In Transit: " << transit << " | Delivered: " << delivered
            << "\n\t\t\t\t\t\tUrgent requests: " << urgentHeap.size() << " | Normal requests: " << normalQueue.size()
            << "\n\t\t\t\t\t\tLocations: " << cityNetwork.size() << " | History records: " << deliveryHistory.size()
            << "\n\t\t\t\t\t\tUndo records: " << undoStack.size() << " | Operations: " << operationsCount << '\n';
    }

    void addLocation()
    {
        string name;

        cout << "\n\t\t\t\t\t\tNew location name: ";
        getline(cin >> ws, name);

        if (name.empty())
        {
            cout << "\n\t\t\t\t\t\tLocation name cannot be empty.\n";
            return;
        }

        if (cityNetwork.findLocation(name) != -1)
        {
            cout << "\n\t\t\t\t\t\tLocation already exists.\n";
            return;
        }

        int index = cityNetwork.addLocation(name);

        if (index >= 0)
        {
            cout << "\n\t\t\t\t\t\tLocation added: " << cityNetwork.getLocationName(index) << '\n';
        }
        else
        {
            cout << "\n\t\t\t\t\t\tCould not add location.\n";
        }
    }

    void addRoad()
    {
        string source, destination;
        int distance;

        cout << "\n\t\t\t\t\t\tRoad start (existing location): ";
        getline(cin >> ws, source);

        cout << "\t\t\t\t\t\tRoad end (existing location): ";
        getline(cin >> ws, destination);

        int src = cityNetwork.findLocation(source);
        int dest = cityNetwork.findLocation(destination);

        if (src == -1 || dest == -1)
        {
            cout << "\n\t\t\t\t\t\tOne or both locations do not exist.\n";
            return;
        }

        if (src == dest)
        {
            cout << "\n\t\t\t\t\t\tA road cannot connect a location to itself.\n";
            return;
        }

        cout << "\t\t\t\t\t\tDistance / cost (positive integer): ";
        cin >> distance;

        if (distance <= 0)
        {
            cout << "\n\t\t\t\t\t\tDistance must be positive.\n";
            return;
        }

        bool roadExists = cityNetwork.getRoadWeight(src, dest) > 0;

        if (cityNetwork.addRoad(source, destination, distance))
        {
            if (roadExists)
            {
                cout << "\n\t\t\t\t\t\tRoad distance updated successfully.\n";
            }
            else
            {
                cout << "\n\t\t\t\t\t\tRoad added successfully.\n";
            }
        }
        else
        {
            cout << "\n\t\t\t\t\t\tCould not add or update road.\n";
        }
    }
};

int main()
{
    RouteWise application;
    application.run();
    return 0;
}

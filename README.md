# RouteWise – Parcel Delivery System

# This Project is Created by:
    Muhammad Huzaifa (25F-0798)
    Muhammad Uzair (25F-0683)
    Muhammad Ammar (25F-0686)
    
## 1. Project Overview

RouteWise is a C++ console-based parcel delivery management system. It manages customer and parcel records, organizes normal and urgent delivery requests, tracks parcel status and delivery history, supports undoing recent operations, and provides route-planning features for a connected city network.

The project demonstrates the practical use of data structures and algorithms by combining them in one application.

## 2. Main Features

- Register and display customers.
- Register, search, and display parcel records.
- Add normal delivery requests and process them in first-in, first-out (FIFO) order.
- Add urgent delivery requests and prioritize them by priority; earlier requests are served first when priorities are equal.
- Process the next delivery and display its shortest route.
- Update parcel status, including marking parcels as delivered.
- Undo supported recent operations.
- View pending requests and parcel delivery history.
- Display the city network as an adjacency list and adjacency matrix.
- Add locations and roads to the city network.
- Perform Breadth-First Search (BFS) and Depth-First Search (DFS).
- Find the shortest route between two locations.
- Check whether one location is reachable from another.
- Generate a Minimum Spanning Tree (MST) using Prim's algorithm.
- Compare a Binary Search Tree (BST) with an AVL tree.
- Display system statistics.
- Save and load application data using `RouteWiseData.txt`.

## 3. Menu Structure

The main menu is organized into four sections. Select a section to open its single-column submenu. Select `0` in a submenu to return to the main menu. Select Exit from the main menu to save the data and close the application.

### 3.1 Customer & Parcel Management

1. Register Customer
2. Register Parcel
3. Search Parcel
4. Mark Parcel Delivered
5. Pending Deliveries
6. Parcel Records
7. Show Customers

### 3.2 Delivery Operations

1. Add Normal Request
2. Add Urgent Request
3. Process Delivery
4. Undo Operation

### 3.3 City Network & Routing

1. Display City Network
2. Breadth-First Search (BFS)
3. Depth-First Search (DFS)
4. Shortest Route
5. Minimum Spanning Tree (MST)
6. Add Location
7. Add Road
8. Check Reachability

### 3.4 Data & Analysis

1. Compare BST and AVL
2. System Statistics & History
3. Save Data

## 4. Data Structures Used

| Data Structure | Use in RouteWise |
|---|---|
| Singly Linked List | Stores customer records. |
| Hash Table (linear probing) | Stores parcel records using tracking IDs for lookup. |
| Linked Queue | Stores normal delivery requests in FIFO order. |
| Max Heap | Prioritizes urgent delivery requests by priority and arrival order. |
| Linked Stack | Stores supported operations so they can be undone. |
| Linked List with head and tail pointers | Stores parcel status and delivery history. |
| Graph (adjacency list and adjacency matrix) | Represents city locations and weighted roads. |
| Binary Search Tree (BST) | Provides an ordered tree structure for parcel tracking IDs and comparison. |
| AVL Tree | Provides a self-balancing tree structure for parcel tracking IDs and comparison. |

## 5. Build and Run Instructions

### Using Microsoft Visual Studio

1. Extract the project ZIP file.
2. Open `Data Structures Project/Data Structures Project.vcxproj` in Microsoft Visual Studio.
3. Select a configuration such as **Debug** and platform **x64**.
4. Build the solution using **Build > Build Solution** or press `Ctrl + Shift + B`.
5. Run the program using **Debug > Start Without Debugging** or press `Ctrl + F5`.

The project is configured as a Windows console application and uses the Visual C++ toolset.

### Data File

The application reads from and writes to `RouteWiseData.txt` using C++ file streams. Keep this file in the program's working directory when running the application. The supplied data file contains sample customers, locations, roads, parcels, delivery queues, and history records.

The application provides a Save Data option and also saves the data when the user exits through the main menu.

## 6. Suggested Demonstration Flow

1. Run the application and show the main menu sections.
2. Open Customer & Parcel Management and display the sample customers and parcel records.
3. Register a customer and then register a parcel for that customer.
4. Add a normal delivery request.
5. Add an urgent delivery request for another registered parcel.
6. Open Delivery Operations and process the next delivery. Explain why an urgent request is selected before a normal request when an urgent request is waiting.
7. Show the shortest route for the processed parcel.
8. Mark a parcel that is in transit as delivered.
9. Display pending deliveries and the delivery history.
10. Open City Network & Routing, display the network, and demonstrate BFS, DFS, shortest route, reachability, and MST.
11. Open Data & Analysis and compare the BST and AVL results.
12. Save the data and exit.

## 7. Time Complexity of Major Operations

Let:
- `n` represent the number of items in a customer, parcel, queue, heap, stack, history, or tree structure, as applicable.
- `V` represent the number of locations (vertices) in the graph.
- `E` represent the number of roads (edges) in the graph.

| Operation | Time Complexity | Notes |
|---|---:|---|
| Customer search / existence check | `O(n)` | Traverses the customer linked list. |
| Customer insertion | `O(n)` | Duplicate checking traverses the list; insertion itself is at the head. |
| Parcel hash-table search / insertion | Average `O(1)`, worst `O(n)` | Uses linear probing; resizing requires rehashing. |
| Normal queue enqueue / dequeue | `O(1)` | Uses front and rear pointers. |
| Normal queue removal by tracking ID | `O(n)` | Searches the linked queue. |
| Urgent heap insertion / extract highest priority | `O(log n)` | Uses heapify-up or heapify-down. |
| Urgent heap removal by tracking ID | `O(n)` | Locates the request linearly, then restores heap order. |
| Undo stack push / pop | `O(1)` | Operations are performed at the top of the linked stack. |
| Delivery history insertion | `O(1)` | Inserts at the tail using a tail pointer. |
| Delivery history display | `O(n)` | Visits each history node. |
| Graph location lookup | `O(V)` | Searches the stored location names. |
| Graph BFS / DFS / reachability | `O(V + E)` | Traverses the adjacency-list representation. |
| Shortest route (Dijkstra's algorithm) | `O(V² + E)` | Selects the next vertex using a linear scan. |
| Prim's minimum spanning tree | `O(VE)` worst case | Scans edges from included vertices when selecting each next edge. |
| Adjacency matrix display | `O(V²)` | Displays every matrix cell. |
| BST search / insertion | Average `O(log n)`, worst `O(n)` | Depends on tree height; an unbalanced tree can become skewed. |
| BST traversal / height calculation | `O(n)` | Visits the tree nodes. |
| AVL search / insertion | `O(log n)` | Rotations maintain a logarithmic tree height. |
| AVL inorder traversal | `O(n)` | Visits every node. |

## 8. Source Files

| File | Purpose |
|---|---|
| `main.cpp` | RouteWise application, menus, operations, data loading/saving, and integration. |
| `Customer.h` / `Customer.cpp` | Customer linked-list implementation. |
| `HashTable.h` / `HashTable.cpp` | Parcel records and hash-table implementation. |
| `Queue.h` / `Queue.cpp` | Normal delivery queue. |
| `Heap.h` / `Heap.cpp` | Urgent delivery max heap. |
| `Stack.h` / `Stack.cpp` | Undo stack. |
| `LinkedList.h` / `LinkedList.cpp` | Parcel delivery history list. |
| `Graph.h` / `Graph.cpp` | City network, graph traversal, shortest route, reachability, and MST algorithms. |
| `BST.h` / `BST.cpp` | Binary Search Tree implementation. |
| `AVL.h` / `AVL.cpp` | AVL tree implementation. |
| `RouteWiseData.txt` | Sample and persisted application data. |

## 9. Team Explanation Checklist

Each team member should be prepared to explain:

- How the assigned data structure is implemented.
- Why that data structure is suitable for its task in RouteWise.
- How insertion, deletion, searching, and traversal work in that structure.
- Which algorithms are used and their time complexities.
- How the assigned module interacts with the rest of the application.

---

**Project:** RouteWise – Parcel Delivery System  
**Language:** C++  
**Application Type:** Windows Console Application

## Screenshots

### Main Menu
![Main Menu](Screenshots/Main%20Menu.png)

### Customer and Parcel Menu
![Customer and Parcel Menu](Screenshots/Customer%20and%20Parcel%20Menu.png)

### City Network
![City Network](Screenshots/City%20Network%20Menu.png)

### Delivery Menu
![Delivery Menu](Screenshots/Delivery%20Menu.png)

### Data Analysis
![Data Analysis](Screenshots/Data%20Analysis%20Menu.png)

### Parcel Information
![Parcel Information](Screenshots/Parcel%20Information%20getter.png)

### Customer Information
![Customer Information](Screenshots/Customers%20Information%20getter.png)

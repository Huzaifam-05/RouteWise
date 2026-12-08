#include "Graph.h"
#include <climits>
#include <iomanip>

Node::Node(int d, int w)
{
    destination = d;
    weight = w;
    next = nullptr;
}

Vertex::Vertex()
{
    name = "";
    head = nullptr;
}

Graph::Graph(int size)
{
    capacity = size > 0 ? size : 5;
    vertexCount = 0;

    vertices = new Vertex[capacity];
    adjMatrix = new int* [capacity];

    for (int i = 0; i < capacity; i++)
    {
        adjMatrix[i] = new int[capacity];

        for (int j = 0; j < capacity; j++)
        {
            adjMatrix[i][j] = 0;
        }
    }
}

int Graph::size()
{
    return vertexCount;
}

string Graph::getLocationName(int index)
{
    if (index < 0 || index >= vertexCount)
    {
        return "";
    }

    return vertices[index].name;
}

int Graph::getRoadWeight(int source, int destination)
{
    if (source < 0 || source >= vertexCount || destination < 0 || destination >= vertexCount)
    {
        return 0;
    }

    return adjMatrix[source][destination];
}

int Graph::findLocation(string name)
{
    for (int i = 0; i < vertexCount; i++)
    {
        if (vertices[i].name == name)
        {
            return i;
        }
    }

    return -1;
}

void Graph::resize()
{
    int newCapacity = capacity * 2;
    Vertex* newVertices = new Vertex[newCapacity];
    int** newMatrix = new int* [newCapacity];

    for (int i = 0; i < newCapacity; i++)
    {
        newMatrix[i] = new int[newCapacity];

        for (int j = 0; j < newCapacity; j++)
        {
            newMatrix[i][j] = 0;
        }
    }

    for (int i = 0; i < vertexCount; i++)
    {
        newVertices[i].name = vertices[i].name;
        newVertices[i].head = vertices[i].head;

        for (int j = 0; j < vertexCount; j++)
        {
            newMatrix[i][j] = adjMatrix[i][j];
        }
    }

    for (int i = 0; i < capacity; i++)
    {
        delete[] adjMatrix[i];
    }

    delete[] adjMatrix;
    delete[] vertices;

    vertices = newVertices;
    adjMatrix = newMatrix;
    capacity = newCapacity;
}

int Graph::addLocation(string name)
{
    if (name.empty())
    {
        return -1;
    }

    int existing = findLocation(name);

    if (existing != -1)
    {
        return existing;
    }

    if (vertexCount == capacity)
    {
        resize();
    }

    vertices[vertexCount].name = name;
    vertices[vertexCount].head = nullptr;
    vertexCount++;

    return vertexCount - 1;
}

void Graph::addNeighbour(int source, int destination, int weight)
{
    Node* temp = vertices[source].head;

    while (temp != nullptr)
    {
        if (temp->destination == destination)
        {
            temp->weight = weight;
            return;
        }

        temp = temp->next;
    }

    Node* newNode = new Node(destination, weight);
    newNode->next = vertices[source].head;
    vertices[source].head = newNode;
}

bool Graph::addRoad(string source, string destination, int weight)
{
    int src = findLocation(source);
    int dest = findLocation(destination);

    if (src == -1 || dest == -1 || src == dest || weight <= 0)
    {
        return false;
    }

    adjMatrix[src][dest] = weight;
    adjMatrix[dest][src] = weight;

    addNeighbour(src, dest, weight);
    addNeighbour(dest, src, weight);

    return true;
}

void Graph::displayList()
{
    cout << endl << "Adjacency List:" << endl;

    for (int i = 0; i < vertexCount; i++)
    {
        cout << vertices[i].name << " -> ";
        Node* temp = vertices[i].head;

        while (temp != nullptr)
        {
            cout << vertices[temp->destination].name << "(" << temp->weight << ")";

            if (temp->next != nullptr)
            {
                cout << " -> ";
            }

            temp = temp->next;
        }

        cout << " -> NULL" << endl;
    }
}

void Graph::displayMatrix()
{
    cout << endl << "Adjacency Matrix:" << endl;

    cout << setw(15) << " ";

    for (int i = 0; i < vertexCount; i++)
    {
        cout << setw(15) << vertices[i].name;
    }

    cout << endl;

    for (int i = 0; i < vertexCount; i++)
    {
        cout << setw(15) << vertices[i].name;

        for (int j = 0; j < vertexCount; j++)
        {
            cout << setw(15) << adjMatrix[i][j];
        }

        cout << endl;
    }
}

void Graph::display()
{
    displayList();
    displayMatrix();
}

void Graph::BFS(string source)
{
    int start = findLocation(source);

    if (start == -1)
    {
        cout << "\n\n\t\t\t\t\tLocation not found" << endl;
        return;
    }

    bool* visited = new bool[vertexCount];
    int* queue = new int[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
    }

    int front = 0;
    int rear = -1;
    int count = 0;

    queue[++rear] = start;
    count++;
    visited[start] = true;

    cout << "\n\nBFS Traversal: ";

    while (count > 0)
    {
        int current = queue[front++];
        count--;

        cout << vertices[current].name << " -> ";

        Node* temp = vertices[current].head;

        while (temp != nullptr)
        {
            int nextVertex = temp->destination;

            if (!visited[nextVertex])
            {
                visited[nextVertex] = true;
                queue[++rear] = nextVertex;
                count++;
            }

            temp = temp->next;
        }
    }

    cout << " END"<<endl;

    delete[] queue;
    delete[] visited;
}

void Graph::DFS(string source)
{
    int start = findLocation(source);

    if (start == -1)
    {
        cout << "\n\n\t\t\t\t\tLocation not found" << endl;
        return;
    }

    bool* visited = new bool[vertexCount];
    int* stack = new int[vertexCount];
    Node** nextEdge = new Node*[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
        nextEdge[i] = vertices[i].head;
    }

    int top = -1;

    stack[++top] = start;
    visited[start] = true;

    cout << "\n\nDFS Traversal: " << vertices[start].name << " -> ";

    while (top != -1)
    {
        int current = stack[top];
        Node* edge = nextEdge[current];

        if (edge == nullptr)
        {
            // All neighbours explored, so backtrack
            top--;
            continue;
        }

        nextEdge[current] = edge->next;

        if (!visited[edge->destination])
        {
            visited[edge->destination] = true;
            stack[++top] = edge->destination;
            cout << vertices[edge->destination].name << " -> ";
        }
    }

    cout << " END"<<endl;

    delete[] nextEdge;
    delete[] stack;
    delete[] visited;
}

bool Graph::isReachable(string source, string destination)
{
    int start = findLocation(source);
    int target = findLocation(destination);

    if (start == -1 || target == -1)
    {
        return false;
    }

    bool* visited = new bool[vertexCount];
    int* queue = new int[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
    }

    int front = 0;
    int rear = -1;
    int count = 0;

    queue[++rear] = start;
    count++;
    visited[start] = true;

    while (count > 0)
    {
        int current = queue[front++];
        count--;

        if (current == target)
        {
            delete[] queue;
            delete[] visited;
            return true;
        }

        Node* temp = vertices[current].head;

        while (temp != nullptr)
        {
            int nextVertex = temp->destination;

            if (!visited[nextVertex])
            {
                visited[nextVertex] = true;
                queue[++rear] = nextVertex;
                count++;
            }

            temp = temp->next;
        }
    }

    delete[] queue;
    delete[] visited;

    return false;
}

void Graph::shortestPath(string source, string destination)
{
    int start = findLocation(source);
    int target = findLocation(destination);

    if (start == -1 || target == -1)
    {
        cout << "\n\t\t\t\t\t\tLocation not found" << endl;
        return;
    }

    const int INF = INT_MAX;
    int* distance = new int[vertexCount];
    bool* visited = new bool[vertexCount];
    int* parent = new int[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        distance[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    distance[start] = 0;

    for (int i = 0; i < vertexCount; i++)
    {
        int current = -1;

        for (int j = 0; j < vertexCount; j++)
        {
            if (!visited[j] &&
                (current == -1 || distance[j] < distance[current]))
            {
                current = j;
            }
        }

        if (current == -1 || distance[current] == INF)
        {
            break;
        }

        visited[current] = true;

        if (current == target)
        {
            break;
        }

        Node* temp = vertices[current].head;

        while (temp != nullptr)
        {
            int nextVertex = temp->destination;

            if (!visited[nextVertex] && distance[current] <= distance[nextVertex] - temp->weight)
            {
                int newDistance = distance[current] + temp->weight;

                if (newDistance < distance[nextVertex])
                {
                    distance[nextVertex] = newDistance;
                    parent[nextVertex] = current;
                }
            }

            temp = temp->next;
        }
    }

    if (distance[target] == INF)
    {
        cout << "\n\t\t\t\t\tNo route found" << endl;
    }
    else
    {
        int* path = new int[vertexCount];
        int pathCount = 0;

        int current = target;

        while (current != -1 && pathCount < vertexCount)
        {
            path[pathCount] = current;
            pathCount++;
            current = parent[current];
        }

        cout << "\n\t\t\t\t\t\tShortest Route: ";

        for (int i = pathCount - 1; i >= 0; i--)
        {
            cout << vertices[path[i]].name;

            if (i > 0)
            {
                cout << " -> ";
            }
        }

        cout << endl;
        cout << "\n\t\t\t\t\t\tTotal Distance: " << distance[target] << endl;

        delete[] path;
    }

    delete[] distance;
    delete[] visited;
    delete[] parent;
}

void Graph::PrimMST()
{
    if (vertexCount == 0)
    {
        cout << "\n\n\t\t\t\t\t\tNetwork is empty" << endl;
        return;
    }

    bool* included = new bool[vertexCount];
    int* parent = new int[vertexCount];
    int* edgeWeight = new int[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        included[i] = false;
        parent[i] = -1;
        edgeWeight[i] = 0;
    }

    included[0] = true;

    int totalCost = 0;
    int selectedEdges = 0;

    for (int step = 0; step < vertexCount - 1; step++)
    {
        int minimumWeight = INT_MAX;
        int from = -1;
        int to = -1;

        for (int i = 0; i < vertexCount; i++)
        {
            if (!included[i])
            {
                continue;
            }

            Node* temp = vertices[i].head;

            while (temp != nullptr)
            {
                int neighbour = temp->destination;

                if (!included[neighbour] && temp->weight < minimumWeight)
                {
                    minimumWeight = temp->weight;
                    from = i;
                    to = neighbour;
                }

                temp = temp->next;
            }
        }

        if (to == -1)
        {
            break;
        }

        included[to] = true;
        parent[to] = from;
        edgeWeight[to] = minimumWeight;
        totalCost += minimumWeight;
        selectedEdges++;
    }

    if (selectedEdges != vertexCount - 1)
    {
        cout << "\n\t\t\t\t\t\tCannot generate MST: network is disconnected" << endl;
    }
    else
    {
        cout << "\n\n\t\t\t\t\t\tMinimum Spanning Tree:" << endl;

        for (int i = 0; i < vertexCount; i++)
        {
            if (parent[i] != -1)
            {
                cout << "\t\t\t\t\t\t"<<vertices[parent[i]].name << " - " << vertices[i].name << " : " << edgeWeight[i] << endl;
            }
        }

        cout << "\n\t\t\t\t\t\tTotal Network Cost: " << totalCost << endl;
    }

    delete[] included;
    delete[] parent;
    delete[] edgeWeight;
}

Graph::~Graph()
{
    for (int i = 0; i < vertexCount; i++)
    {
        Node* temp = vertices[i].head;

        while (temp != nullptr)
        {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    for (int i = 0; i < capacity; i++)
    {
        delete[] adjMatrix[i];
    }

    delete[] adjMatrix;
    delete[] vertices;
}
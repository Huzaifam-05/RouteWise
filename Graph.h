#pragma once

#include <iostream>
#include <string>
using namespace std;

struct Node
{
    int destination;
    int weight;
    Node* next;

    Node(int d, int w);
};

struct Vertex
{
    string name;
    Node* head;

    Vertex();
};

class Graph
{
private:
    Vertex* vertices;
    int** adjMatrix;
    int vertexCount;
    int capacity;

public:
    Graph(int size = 5);
    int findLocation(string name);
    void resize();
    void addNeighbour(int source, int destination, int weight);

    int size();
    string getLocationName(int index);
    int getRoadWeight(int source, int destination);
    int addLocation(string name);
    bool addRoad(string source, string destination, int weight);

    void displayList();
    void displayMatrix();
    void display();

    void BFS(string source);
    void DFS(string source);
    bool isReachable(string source, string destination);

    void shortestPath(string source, string destination);
    void PrimMST();

    ~Graph();
};

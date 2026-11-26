#pragma once

#include <iostream>
using namespace std;

struct AVLNode
{
    int trackingID;
    int nodeHeight;
    AVLNode* left;
    AVLNode* right;

    AVLNode(int id);
};

class AVL
{
    AVLNode* root;

public:
    AVL();
    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    int MAX(int a, int b);

    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insert(AVLNode* node, int trackingID);
    bool search(AVLNode* node, int trackingID);
    void inorder(AVLNode* node);
    void clear(AVLNode* node);

    void insert(int trackingID);
    bool search(int trackingID);
    void inorder();
    int height();
    int searchSteps(int trackingID);
    bool isEmpty();

    ~AVL();
};
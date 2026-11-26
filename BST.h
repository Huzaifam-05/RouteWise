#pragma once

#include <iostream>
using namespace std;

struct BSTNode
{
    int trackingID;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int id);
};

class BST
{
    BSTNode* root;

public:
    BST();
    BSTNode* insert(BSTNode* node, int trackingID);
    void insert(int trackingID);
    void clear(BSTNode* node);
    bool search(BSTNode* node, int trackingID);
    bool search(int trackingID);
    int height(BSTNode* node);
    void inorder(BSTNode* node);
    void inorder();
    void preorder(BSTNode* node);
    void preorder();
    void postorder(BSTNode* node);
    void postorder();
    int height();
    int searchSteps(int trackingID);
    bool isEmpty();

    ~BST();
};
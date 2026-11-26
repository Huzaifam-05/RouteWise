#include "BST.h"

BSTNode::BSTNode(int id)
{
    trackingID = id;
    left = right = nullptr;
}

BST::BST()
{
    root = nullptr;
}

BSTNode* BST::insert(BSTNode* node, int trackingID)
{
    if (node == nullptr)
    {
        return new BSTNode(trackingID);
    }

    if (trackingID < node->trackingID)
    {
        node->left = insert(node->left, trackingID);
    }
    else if (trackingID > node->trackingID)
    {
        node->right = insert(node->right, trackingID);
    }

    return node;
}

void BST::insert(int trackingID)
{
    root = insert(root, trackingID);
}

bool BST::search(BSTNode* node, int trackingID)
{
    if (node == nullptr)
    {
        return false;
    }

    if (node->trackingID == trackingID)
    {
        return true;
    }

    if (trackingID < node->trackingID)
    {
        return search(node->left, trackingID);
    }
    else
    {
        return search(node->right, trackingID);
    }
}

bool BST::search(int trackingID)
{
    return search(root, trackingID);
}

void BST::inorder(BSTNode* node)
{
    if (node != nullptr)
    {
        inorder(node->left);
        cout << node->trackingID << " ";
        inorder(node->right);
    }
}

void BST::inorder()
{
    inorder(root);
    cout << endl;
}

void BST::preorder(BSTNode* node)
{
    if (node != nullptr)
    {
        cout << node->trackingID << " ";
        preorder(node->left);
        preorder(node->right);
    }
}

void BST::preorder()
{
    preorder(root);
    cout << endl;
}

void BST::postorder(BSTNode* node)
{
    if (node != nullptr)
    {
        postorder(node->left);
        postorder(node->right);
        cout << node->trackingID << " ";
    }
}

void BST::postorder()
{
    postorder(root);
    cout << endl;
}

int BST::height(BSTNode* node)
{
    if (node == nullptr)
    {
        return 0;
    }

    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    if (leftHeight > rightHeight)
    {
        return leftHeight + 1;
    }
    else
    {
        return rightHeight + 1;
    }
}

int BST::height()
{
    return height(root);
}

int BST::searchSteps(int trackingID)
{
    int steps = 0;
    BSTNode* current = root;

    while (current != nullptr)
    {
        steps++;

        if (current->trackingID == trackingID)
        {
            return steps;
        }

        if (trackingID < current->trackingID)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    return steps;
}

bool BST::isEmpty()
{
    return root == nullptr;
}

void BST::clear(BSTNode* node)
{
    if (node != nullptr)
    {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

BST::~BST()
{
    clear(root);
    root = nullptr;
}
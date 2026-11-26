#include "AVL.h"

AVLNode::AVLNode(int id)
{
    trackingID = id;
    nodeHeight = 1;
    left = right = nullptr;
}

AVL::AVL()
{
    root = nullptr;
}

int AVL::getHeight(AVLNode* node)
{
    if (node == nullptr)
    {
        return 0;
    }

    return node->nodeHeight;
}

int AVL::MAX(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    else
    {
        return b;
    }
}

int AVL::getBalance(AVLNode* node)
{
    if (node == nullptr)
    {
        return 0;
    }

    return getHeight(node->left) - getHeight(node->right);
}

AVLNode* AVL::rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* temp = x->right;

    x->right = y;
    y->left = temp;

    y->nodeHeight = 1 + max(getHeight(y->left), getHeight(y->right));
    x->nodeHeight = 1 + max(getHeight(x->left), getHeight(x->right));

    return x;
}

AVLNode* AVL::rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* temp = y->left;

    y->left = x;
    x->right = temp;

    x->nodeHeight = 1 + max(getHeight(x->left), getHeight(x->right));
    y->nodeHeight = 1 + max(getHeight(y->left), getHeight(y->right));

    return y;
}

AVLNode* AVL::insert(AVLNode* node, int trackingID)
{
    if (node == nullptr)
    {
        return new AVLNode(trackingID);
    }

    if (trackingID < node->trackingID)
    {
        node->left = insert(node->left, trackingID);
    }
    else if (trackingID > node->trackingID)
    {
        node->right = insert(node->right, trackingID);
    }
    else
    {
        return node;
    }

    node->nodeHeight = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && trackingID < node->left->trackingID)
    {
        return rotateRight(node);
    }

    if (balance < -1 && trackingID > node->right->trackingID)
    {
        return rotateLeft(node);
    }

    if (balance > 1 && trackingID > node->left->trackingID)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && trackingID < node->right->trackingID)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVL::insert(int trackingID)
{
    root = insert(root, trackingID);
}

bool AVL::search(AVLNode* node, int trackingID)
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

bool AVL::search(int trackingID)
{
    return search(root, trackingID);
}

void AVL::inorder(AVLNode* node)
{
    if (node != nullptr)
    {
        inorder(node->left);
        cout << node->trackingID << " ";
        inorder(node->right);
    }
}

void AVL::inorder()
{
    inorder(root);
    cout << endl;
}

int AVL::height()
{
    return getHeight(root);
}

int AVL::searchSteps(int trackingID)
{
    int steps = 0;
    AVLNode* current = root;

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

bool AVL::isEmpty()
{
    return root == nullptr;
}

void AVL::clear(AVLNode* node)
{
    if (node != nullptr)
    {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

AVL::~AVL()
{
    clear(root);
    root = nullptr;
}
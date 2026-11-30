// DroneTree.cpp
// ESE 224 Fall 2026 Final Project (Part II) starter code
// Team members: Sophia Rahman and Nafisa Patwary
//
// Write every operation recursively using the private helpers (Section 6).
// The tree does NOT own the units: delete tree nodes only, never node->unit.

#include "DroneTree.h"
#include <iostream>
using namespace std;

DroneTree::DroneTree() : root(nullptr), count(0) {}

DroneTree::~DroneTree() { destroy(root); }

void DroneTree::destroy(TreeNode* node)
{
    //deletes every node in post-order
    if(node == nullptr){
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool DroneTree::insert(DeliveryUnit* u)
{
    if (insertHelper(root, u)) { count++; return true; }
    return false;
}

bool DroneTree::insertHelper(TreeNode*& node, DeliveryUnit* u)
{
    //inserts u into the subtree rooted at node.
    //found an empty spot, so new node is created here
    if (node == nullptr)
    {
        node = new TreeNode;
        node->unit = u;
        node->left = nullptr;
        node->right = nullptr;
        return true;
    }

    int id = u->getID();
    int nodeID = node->unit->getID();
    //duplicate ID: do not insert
    if (id == nodeID)
    {
        return false;
    }
    //smaller ID: continue in the left subtree
    if (id < nodeID)
    {
        return insertHelper(node->left, u);
    }
    //larger ID: continue in the right subtree
    return insertHelper(node->right, u);
}

DeliveryUnit* DroneTree::search(int id, int& comparisons) const
{
    comparisons = 0;
    return searchHelper(root, id, comparisons);
}

DeliveryUnit* DroneTree::searchHelper(TreeNode* node, int id, int& comparisons) const
{
    //searches the subtree rooted at node for the given ID and counts one comparison for every node examined
     if (node == nullptr)
    {
        return nullptr;
    }

    comparisons++; 
    int nodeID = node->unit->getID();
    //found the unit
    if (id == nodeID)
    {
        return node->unit;
    }
    //smaller ID: continue in the left subtree
    if (id < nodeID)
    {
        return searchHelper(node->left, id, comparisons);
    }
    //larger ID: continue in the right subtree
    return searchHelper(node->right, id, comparisons);
}

bool DroneTree::remove(int id)
{
    if (removeHelper(root, id)) { count--; return true; }
    return false;
}

bool DroneTree::removeHelper(TreeNode*& node, int id)
{
    //removes the node with the given ID from the subtree rooted at node.
    if (node == nullptr)
    {
        return false;
    }

    int nodeID = node->unit->getID();

    if (id < nodeID)
    {
        return removeHelper(node->left, id);
    }
    if (id > nodeID)
    {
        return removeHelper(node->right, id);
    }
    //only right child
    if (node->left == nullptr)
    {
        TreeNode* temp = node;
        node = node->right;
        delete temp;
        return true;
    }
    //only left child
    if (node->right == nullptr)
    {
        TreeNode* temp = node;
        node = node->left;
        delete temp;
        return true;
    }
    //two children -> in-order successor
    TreeNode* successor = node->right;
    while (successor->left != nullptr)
    {
        successor = successor->left;
    }
    node->unit = successor->unit;
    return removeHelper(node->right, successor->unit->getID());
}

void DroneTree::inOrder() const { inOrderHelper(root); cout << endl; }
void DroneTree::preOrder() const { preOrderHelper(root); cout << endl; }
void DroneTree::postOrder() const { postOrderHelper(root); cout << endl; }

void DroneTree::inOrderHelper(TreeNode* node) const {
    if (node == nullptr)
    {
        return;
    }

    inOrderHelper(node->left);             //left
    cout << node->unit->getID() << " ";    //node
    inOrderHelper(node->right);            //right
}
void DroneTree::preOrderHelper(TreeNode* node) const {
    if (node == nullptr)
    {
        return;
    }

    cout << node->unit->getID() << " ";    //node
    preOrderHelper(node->left);             //left
    preOrderHelper(node->right);            //right
}
void DroneTree::postOrderHelper(TreeNode* node) const {
    if (node == nullptr)
    {
        return;
    }

    postOrderHelper(node->left);             //left
    postOrderHelper(node->right);            //right
    cout << node->unit->getID() << " ";    //node
}

int DroneTree::height() const { return heightHelper(root); }

int DroneTree::heightHelper(TreeNode* node) const
{
    //returns the height of the subtree rooted at node: an empty tree is 0 and a single node is 1
    if (node == nullptr)
    {
        return 0;
    }

    int leftHeight = heightHelper(node->left);
    int rightHeight = heightHelper(node->right);

    if (leftHeight > rightHeight)
    {
        return 1 + leftHeight;
    }
    return 1 + rightHeight;

    return 0;
}

int DroneTree::size() const { return count; }

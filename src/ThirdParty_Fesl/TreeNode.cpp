#include "Fesl/TreeNode.h"

static __forceinline void RotateLeft(FeslTreeNode* node, FeslTreeNode*& root)
{
    FeslTreeNode* child = node->right;
    node->right = child->left;
    if (child->left)
        child->left->parent = node;
    child->parent = node->parent;
    if (node == root)
        root = child;
    else if (node == node->parent->left)
        node->parent->left = child;
    else
        node->parent->right = child;
    child->left = node;
    node->parent = child;
}
static __forceinline void RotateRight(FeslTreeNode* node, FeslTreeNode*& root)
{
    FeslTreeNode* child = node->left;
    node->left = child->right;
    if (child->right)
        child->right->parent = node;
    child->parent = node->parent;
    if (node == root)
        root = child;
    else if (node == node->parent->right)
        node->parent->right = child;
    else
        node->parent->left = child;
    child->right = node;
    node->parent = child;
}

// FUNCTION: 0x004210E0
FeslTreeNode* FUN_004210E0(FeslTreeNode* node)
{
    FeslTreeNode* p = node->left;
    FeslTreeNode* q;
    if (p != 0) {
        while (p->right)
            p = p->right;
        return p;
    } else {
        p = node->parent;
        if (node == p->left) {
            do {
                node = p;
                p = node->parent;
            } while (node == p->left);
        }
        if (node->left == p)
            p = node;
    }
    return p;
}

// FUNCTION: 0x00421120
FeslTreeNode* FUN_00421120(FeslTreeNode* node)
{
    FeslTreeNode* parent = node->parent;
    if (parent->parent == node && node->color == 0)
        return node->left;

    FeslTreeNode* r = node->right;
    if (r != 0) {
        while (r->left != 0)
            r = r->left;
        return r;
    }
    FeslTreeNode* p;
    p = node->parent;
    if (node == p->right) {
        do {
            node = p;
            p = p->parent;
        } while (node == p->right);
    }
    return p;
}

// FUNCTION: 0x00421160
FeslTreeNode* FUN_00421160(FeslTreeNode* node, FeslTreeNode* root)
{
    FeslTreeNode* child = node->left;
    node->left = child->right;
    if (child->right)
        child->right->parent = node;
    child->parent = node->parent;
    if (node == root)
        root = child;
    else if (node == node->parent->right)
        node->parent->right = child;
    else
        node->parent->left = child;
    child->right = node;
    node->parent = child;
    return root;
}

// FUNCTION: 0x004211B0
FeslTreeNode* FUN_004211B0(FeslTreeNode* node, FeslTreeNode* other)
{
    FeslTreeNode* right = node->right;
    node->right = right->left;
    if (right->left != 0)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == other) {
        right->left = node;
        node->parent = right;
        return right;
    }
    FeslTreeNode* parent = node->parent;
    if (node == parent->left) {
        parent->left = right;
        right->left = node;
        node->parent = right;
        return other;
    }
    parent->right = right;
    right->left = node;
    node->parent = right;
    return other;
}

// FUNCTION: 0x00421200
void FUN_00421200(FeslTreeNode* node, FeslTreeNode* parent, FeslTreeNode* head, int left)
{
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    node->color = 0;
    if (!left) {
        parent->right = node;
        if (parent == head) {
            head->parent = node;
            head->left = node;
        } else if (parent == head->right)
            head->right = node;
    } else {
        parent->left = node;
        if (parent == head->left)
            head->left = node;
    }
    while (node != head->parent && node->parent->color == 0) {
        FeslTreeNode* p = node->parent;
        FeslTreeNode* grand = p->parent;
        if (p == grand->right) {
            FeslTreeNode* uncle = grand->left;
            if (uncle && uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            } else {
                if (node == p->left) {
                    FeslTreeNode* root = head->parent;
                    node = node->parent;
                    RotateRight(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode* root = head->parent;
                RotateLeft(grand, root);
                head->parent = root;
            }
        } else {
            FeslTreeNode* uncle = grand->right;
            if (uncle && uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            } else {
                if (node == p->right) {
                    FeslTreeNode* root = head->parent;
                    node = node->parent;
                    RotateLeft(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode* root = head->parent;
                RotateRight(grand, root);
                head->parent = root;
            }
        }
    }
    head->parent->color = 1;
}

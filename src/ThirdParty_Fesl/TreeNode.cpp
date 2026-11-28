#include "Fesl/TreeNode.h"

static __forceinline void RotateLeft(FeslTreeNode *node, FeslTreeNode *&root)
{
    FeslTreeNode *child = node->right;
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
static __forceinline void RotateRight(FeslTreeNode *node, FeslTreeNode *&root)
{
    FeslTreeNode *child = node->left;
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
FeslTreeNode *FUN_004210E0(FeslTreeNode *node)
{
    FeslTreeNode *p = node->left;
    FeslTreeNode *q;
    if (p != 0)
    {
        while (p->right)
            p = p->right;
        return p;
    }
    else
    {
        p = node->parent;
        if (node == p->left)
        {
            do
            {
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
FeslTreeNode *FUN_00421120(FeslTreeNode *node)
{
    FeslTreeNode *parent = node->parent;
    if (parent->parent == node && node->color == 0)
        return node->left;

    FeslTreeNode *r = node->right;
    if (r != 0)
    {
        while (r->left != 0)
            r = r->left;
        return r;
    }
    FeslTreeNode *p;
    p = node->parent;
    if (node == p->right)
    {
        do
        {
            node = p;
            p = p->parent;
        } while (node == p->right);
    }
    return p;
}

// FUNCTION: 0x00421160
FeslTreeNode *FUN_00421160(FeslTreeNode *node, FeslTreeNode *root)
{
    FeslTreeNode *child = node->left;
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
FeslTreeNode *FUN_004211B0(FeslTreeNode *node, FeslTreeNode *other)
{
    FeslTreeNode *right = node->right;
    node->right = right->left;
    if (right->left != 0)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == other)
    {
        right->left = node;
        node->parent = right;
        return right;
    }
    FeslTreeNode *parent = node->parent;
    if (node == parent->left)
    {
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
void FUN_00421200(FeslTreeNode *node, FeslTreeNode *parent, FeslTreeNode *head, int left)
{
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    node->color = 0;
    if (!left)
    {
        parent->right = node;
        if (parent == head)
        {
            head->parent = node;
            head->left = node;
        }
        else if (parent == head->right)
            head->right = node;
    }
    else
    {
        parent->left = node;
        if (parent == head->left)
            head->left = node;
    }
    while (node != head->parent && node->parent->color == 0)
    {
        FeslTreeNode *p = node->parent;
        FeslTreeNode *grand = p->parent;
        if (p == grand->right)
        {
            FeslTreeNode *uncle = grand->left;
            if (uncle && uncle->color == 0)
            {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            }
            else
            {
                if (node == p->left)
                {
                    FeslTreeNode *root = head->parent;
                    node = node->parent;
                    RotateRight(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode *root = head->parent;
                RotateLeft(grand, root);
                head->parent = root;
            }
        }
        else
        {
            FeslTreeNode *uncle = grand->right;
            if (uncle && uncle->color == 0)
            {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            }
            else
            {
                if (node == p->right)
                {
                    FeslTreeNode *root = head->parent;
                    node = node->parent;
                    RotateLeft(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode *root = head->parent;
                RotateRight(grand, root);
                head->parent = root;
            }
        }
    }
    head->parent->color = 1;
}

// FUNCTION: 0x00425630
void FUN_00425630(FeslTreeNode *node, FeslTreeNode *tree)
{
    FeslTreeNode *&root = tree->parent;
    FeslTreeNode *&rightmost = tree->right;
    FeslTreeNode *&leftmost = tree->left;
    FeslTreeNode *removed = node;
    FeslTreeNode *child = 0;
    FeslTreeNode *parent = 0;

    if (!removed->right)
    {
        child = removed->left;
    }
    else if (!removed->left)
    {
        child = removed->right;
    }
    else
    {
        removed = removed->left;
        while (removed->right)
            removed = removed->right;
        child = removed->left;
    }

    if (removed == node)
    {
        parent = removed->parent;
        if (child)
            child->parent = parent;
        if (node == root)
            root = child;
        else if (node == node->parent->right)
            node->parent->right = child;
        else
            node->parent->left = child;

        if (node == rightmost)
        {
            if (node->left)
            {
                FeslTreeNode *extreme = child;
                while (extreme->right)
                    extreme = extreme->right;
                rightmost = extreme;
            }
            else
            {
                rightmost = node->parent;
            }
        }
        if (node == leftmost)
        {
            if (node->right)
            {
                FeslTreeNode *extreme = child;
                while (extreme->left)
                    extreme = extreme->left;
                leftmost = extreme;
            }
            else
            {
                leftmost = node->parent;
            }
        }
    }
    else
    {
        reinterpret_cast<FeslTreeNode *volatile &>(node->right)->parent = removed;
        removed->right = node->right;
        if (removed == node->left)
        {
            parent = removed;
        }
        else
        {
            parent = removed->parent;
            if (child)
                child->parent = parent;
            parent->right = child;
            removed->left = node->left;
            node->left->parent = removed;
        }
        if (node == root)
            root = removed;
        else if (node == node->parent->right)
            node->parent->right = removed;
        else
            node->parent->left = removed;
        removed->parent = node->parent;
        unsigned char color = removed->color;
        removed->color = node->color;
        node->color = color;
    }

    if (node->color == 1)
    {
        if (child != root)
        {
            do
            {
                if (child && child->color != 1)
                    break;
                if (child == parent->right)
                {
                    FeslTreeNode *sibling = parent->left;
                    if (sibling->color == 0)
                    {
                        sibling->color = 1;
                        sibling = parent->left;
                        parent->color = 0;
                        FeslTreeNode *currentRoot = root;
                        parent->left = sibling->right;
                        if (sibling->right)
                            sibling->right->parent = parent;
                        sibling->parent = parent->parent;
                        if (parent == currentRoot)
                            currentRoot = sibling;
                        else if (parent == parent->parent->right)
                            parent->parent->right = sibling;
                        else
                            parent->parent->left = sibling;
                        sibling->right = parent;
                        parent->parent = sibling;
                        root = currentRoot;
                        sibling = parent->left;
                    }
                    if ((!sibling->right || sibling->right->color == 1) &&
                        (!sibling->left || sibling->left->color == 1))
                    {
                        sibling->color = 0;
                        child = parent;
                        parent = parent->parent;
                    }
                    else
                    {
                        if (!sibling->left || sibling->left->color == 1)
                        {
                            sibling->right->color = 1;
                            sibling->color = 0;
                            root = FUN_004211B0(sibling, root);
                            sibling = parent->left;
                        }
                        sibling->color = parent->color;
                        parent->color = 1;
                        if (sibling->left)
                            sibling->left->color = 1;
                        root = FUN_00421160(parent, root);
                        break;
                    }
                }
                else
                {
                    FeslTreeNode *sibling = parent->right;
                    if (sibling->color == 0)
                    {
                        sibling->color = 1;
                        sibling = parent->right;
                        parent->color = 0;
                        FeslTreeNode *currentRoot = root;
                        parent->right = sibling->left;
                        if (sibling->left)
                            sibling->left->parent = parent;
                        sibling->parent = parent->parent;
                        if (parent == currentRoot)
                            currentRoot = sibling;
                        else if (parent == parent->parent->left)
                            parent->parent->left = sibling;
                        else
                            parent->parent->right = sibling;
                        sibling->left = parent;
                        parent->parent = sibling;
                        root = currentRoot;
                        sibling = parent->right;
                    }
                    if ((!sibling->left || sibling->left->color == 1) &&
                        (!sibling->right || sibling->right->color == 1))
                    {
                        sibling->color = 0;
                        child = parent;
                        parent = parent->parent;
                    }
                    else
                    {
                        if (!sibling->right || sibling->right->color == 1)
                        {
                            sibling->left->color = 1;
                            sibling->color = 0;
                            root = FUN_00421160(sibling, root);
                            sibling = parent->right;
                        }
                        sibling->color = parent->color;
                        parent->color = 1;
                        if (sibling->right)
                            sibling->right->color = 1;
                        root = FUN_004211B0(parent, root);
                        break;
                    }
                }
            } while (child != root);
        }
        if (child)
            child->color = 1;
    }
}

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TreeNode.h"

static __forceinline void RotateRight(FeslTreeNode *node, FeslTreeNode *&root)
{
    FeslTreeNode *child = node->mpNodeLeft;
    node->mpNodeLeft = child->mpNodeRight;
    if (child->mpNodeRight)
        child->mpNodeRight->mpNodeParent = node;
    child->mpNodeParent = node->mpNodeParent;
    if (node == root)
        root = child;
    else if (node == node->mpNodeParent->mpNodeRight)
        node->mpNodeParent->mpNodeRight = child;
    else
        node->mpNodeParent->mpNodeLeft = child;
    child->mpNodeRight = node;
    node->mpNodeParent = child;
}
static __forceinline void RotateLeft(FeslTreeNode *node, FeslTreeNode *&root)
{
    FeslTreeNode *child = node->mpNodeRight;
    node->mpNodeRight = child->mpNodeLeft;
    if (child->mpNodeLeft)
        child->mpNodeLeft->mpNodeParent = node;
    child->mpNodeParent = node->mpNodeParent;
    if (node == root)
        root = child;
    else if (node == node->mpNodeParent->mpNodeLeft)
        node->mpNodeParent->mpNodeLeft = child;
    else
        node->mpNodeParent->mpNodeRight = child;
    child->mpNodeLeft = node;
    node->mpNodeParent = child;
}

// FUNCTION: 0x004210E0
FeslTreeNode *FUN_004210E0(FeslTreeNode *node)
{
    return eastl::RBTreeIncrement(node);
}

// FUNCTION: 0x00421120
eastl::rbtree_node_base *eastl::RBTreeDecrement(const eastl::rbtree_node_base *pNode)
{
    FeslTreeNode *node = const_cast<FeslTreeNode *>(pNode);
    FeslTreeNode *parent = node->mpNodeParent;
    if (parent->mpNodeParent == node && node->mColor == 0)
        return node->mpNodeRight;

    FeslTreeNode *r = node->mpNodeLeft;
    if (r != 0)
    {
        while (r->mpNodeRight != 0)
            r = r->mpNodeRight;
        return r;
    }
    FeslTreeNode *p;
    p = node->mpNodeParent;
    if (node == p->mpNodeLeft)
    {
        do
        {
            node = p;
            p = p->mpNodeParent;
        } while (node == p->mpNodeLeft);
    }
    return p;
}

// FUNCTION: 0x00421160
FeslTreeNode *FUN_00421160(FeslTreeNode *node, FeslTreeNode *root)
{
    FeslTreeNode *child = node->mpNodeRight;
    node->mpNodeRight = child->mpNodeLeft;
    if (child->mpNodeLeft)
        child->mpNodeLeft->mpNodeParent = node;
    child->mpNodeParent = node->mpNodeParent;
    if (node == root)
        root = child;
    else if (node == node->mpNodeParent->mpNodeLeft)
        node->mpNodeParent->mpNodeLeft = child;
    else
        node->mpNodeParent->mpNodeRight = child;
    child->mpNodeLeft = node;
    node->mpNodeParent = child;
    return root;
}

// FUNCTION: 0x004211B0
FeslTreeNode *FUN_004211B0(FeslTreeNode *node, FeslTreeNode *other)
{
    FeslTreeNode *left = node->mpNodeLeft;
    node->mpNodeLeft = left->mpNodeRight;
    if (left->mpNodeRight != 0)
        left->mpNodeRight->mpNodeParent = node;
    left->mpNodeParent = node->mpNodeParent;
    if (node == other)
    {
        left->mpNodeRight = node;
        node->mpNodeParent = left;
        return left;
    }
    FeslTreeNode *parent = node->mpNodeParent;
    if (node == parent->mpNodeRight)
    {
        parent->mpNodeRight = left;
        left->mpNodeRight = node;
        node->mpNodeParent = left;
        return other;
    }
    parent->mpNodeLeft = left;
    left->mpNodeRight = node;
    node->mpNodeParent = left;
    return other;
}

// FUNCTION: 0x00421200
void eastl::RBTreeInsert(eastl::rbtree_node_base *node, eastl::rbtree_node_base *parent, eastl::rbtree_node_base *head,
                         eastl::RBTreeSide side)
{
    node->mpNodeParent = parent;
    node->mpNodeRight = 0;
    node->mpNodeLeft = 0;
    node->mColor = 0;
    if (!side)
    {
        parent->mpNodeLeft = node;
        if (parent == head)
        {
            head->mpNodeParent = node;
            head->mpNodeRight = node;
        }
        else if (parent == head->mpNodeLeft)
            head->mpNodeLeft = node;
    }
    else
    {
        parent->mpNodeRight = node;
        if (parent == head->mpNodeRight)
            head->mpNodeRight = node;
    }
    while (node != head->mpNodeParent && node->mpNodeParent->mColor == 0)
    {
        FeslTreeNode *p = node->mpNodeParent;
        FeslTreeNode *grand = p->mpNodeParent;
        if (p == grand->mpNodeLeft)
        {
            FeslTreeNode *uncle = grand->mpNodeRight;
            if (uncle && uncle->mColor == 0)
            {
                p->mColor = 1;
                uncle->mColor = 1;
                grand->mColor = 0;
                node = grand;
            }
            else
            {
                if (node == p->mpNodeRight)
                {
                    FeslTreeNode *root = head->mpNodeParent;
                    node = node->mpNodeParent;
                    RotateLeft(node, root);
                    head->mpNodeParent = root;
                }
                node->mpNodeParent->mColor = 1;
                grand->mColor = 0;
                FeslTreeNode *root = head->mpNodeParent;
                RotateRight(grand, root);
                head->mpNodeParent = root;
            }
        }
        else
        {
            FeslTreeNode *uncle = grand->mpNodeLeft;
            if (uncle && uncle->mColor == 0)
            {
                p->mColor = 1;
                uncle->mColor = 1;
                grand->mColor = 0;
                node = grand;
            }
            else
            {
                if (node == p->mpNodeLeft)
                {
                    FeslTreeNode *root = head->mpNodeParent;
                    node = node->mpNodeParent;
                    RotateRight(node, root);
                    head->mpNodeParent = root;
                }
                node->mpNodeParent->mColor = 1;
                grand->mColor = 0;
                FeslTreeNode *root = head->mpNodeParent;
                RotateLeft(grand, root);
                head->mpNodeParent = root;
            }
        }
    }
    head->mpNodeParent->mColor = 1;
}

// FUNCTION: 0x00425630
void eastl::RBTreeErase(FeslTreeNode *node, FeslTreeNode *tree)
{
    FeslTreeNode *&root = tree->mpNodeParent;
    FeslTreeNode *&leftmost = tree->mpNodeLeft;
    FeslTreeNode *&rightmost = tree->mpNodeRight;
    FeslTreeNode *removed = node;
    FeslTreeNode *child = 0;
    FeslTreeNode *parent = 0;

    if (!removed->mpNodeLeft)
    {
        child = removed->mpNodeRight;
    }
    else if (!removed->mpNodeRight)
    {
        child = removed->mpNodeLeft;
    }
    else
    {
        removed = removed->mpNodeRight;
        while (removed->mpNodeLeft)
            removed = removed->mpNodeLeft;
        child = removed->mpNodeRight;
    }

    if (removed == node)
    {
        parent = removed->mpNodeParent;
        if (child)
            child->mpNodeParent = parent;
        if (node == root)
            root = child;
        else if (node == node->mpNodeParent->mpNodeLeft)
            node->mpNodeParent->mpNodeLeft = child;
        else
            node->mpNodeParent->mpNodeRight = child;

        if (node == leftmost)
        {
            if (node->mpNodeRight)
            {
                FeslTreeNode *extreme = child;
                while (extreme->mpNodeLeft)
                    extreme = extreme->mpNodeLeft;
                leftmost = extreme;
            }
            else
            {
                leftmost = node->mpNodeParent;
            }
        }
        if (node == rightmost)
        {
            if (node->mpNodeLeft)
            {
                FeslTreeNode *extreme = child;
                while (extreme->mpNodeRight)
                    extreme = extreme->mpNodeRight;
                rightmost = extreme;
            }
            else
            {
                rightmost = node->mpNodeParent;
            }
        }
    }
    else
    {
        FeslTreeNode *volatile &left = node->mpNodeLeft;
        left->mpNodeParent = removed;
        removed->mpNodeLeft = node->mpNodeLeft;
        if (removed == node->mpNodeRight)
        {
            parent = removed;
        }
        else
        {
            parent = removed->mpNodeParent;
            if (child)
                child->mpNodeParent = parent;
            parent->mpNodeLeft = child;
            removed->mpNodeRight = node->mpNodeRight;
            node->mpNodeRight->mpNodeParent = removed;
        }
        if (node == root)
            root = removed;
        else if (node == node->mpNodeParent->mpNodeLeft)
            node->mpNodeParent->mpNodeLeft = removed;
        else
            node->mpNodeParent->mpNodeRight = removed;
        removed->mpNodeParent = node->mpNodeParent;
        unsigned char color = removed->mColor;
        removed->mColor = node->mColor;
        node->mColor = color;
    }

    if (node->mColor == 1)
    {
        if (child != root)
        {
            do
            {
                if (child && child->mColor != 1)
                    break;
                if (child == parent->mpNodeLeft)
                {
                    FeslTreeNode *sibling = parent->mpNodeRight;
                    if (sibling->mColor == 0)
                    {
                        sibling->mColor = 1;
                        sibling = parent->mpNodeRight;
                        parent->mColor = 0;
                        FeslTreeNode *currentRoot = root;
                        parent->mpNodeRight = sibling->mpNodeLeft;
                        if (sibling->mpNodeLeft)
                            sibling->mpNodeLeft->mpNodeParent = parent;
                        sibling->mpNodeParent = parent->mpNodeParent;
                        if (parent == currentRoot)
                            currentRoot = sibling;
                        else if (parent == parent->mpNodeParent->mpNodeLeft)
                            parent->mpNodeParent->mpNodeLeft = sibling;
                        else
                            parent->mpNodeParent->mpNodeRight = sibling;
                        sibling->mpNodeLeft = parent;
                        parent->mpNodeParent = sibling;
                        root = currentRoot;
                        sibling = parent->mpNodeRight;
                    }
                    if ((!sibling->mpNodeLeft || sibling->mpNodeLeft->mColor == 1) &&
                        (!sibling->mpNodeRight || sibling->mpNodeRight->mColor == 1))
                    {
                        sibling->mColor = 0;
                        child = parent;
                        parent = parent->mpNodeParent;
                    }
                    else
                    {
                        if (!sibling->mpNodeRight || sibling->mpNodeRight->mColor == 1)
                        {
                            sibling->mpNodeLeft->mColor = 1;
                            sibling->mColor = 0;
                            root = FUN_004211B0(sibling, root);
                            sibling = parent->mpNodeRight;
                        }
                        sibling->mColor = parent->mColor;
                        parent->mColor = 1;
                        if (sibling->mpNodeRight)
                            sibling->mpNodeRight->mColor = 1;
                        root = FUN_00421160(parent, root);
                        break;
                    }
                }
                else
                {
                    FeslTreeNode *sibling = parent->mpNodeLeft;
                    if (sibling->mColor == 0)
                    {
                        sibling->mColor = 1;
                        sibling = parent->mpNodeLeft;
                        parent->mColor = 0;
                        FeslTreeNode *currentRoot = root;
                        parent->mpNodeLeft = sibling->mpNodeRight;
                        if (sibling->mpNodeRight)
                            sibling->mpNodeRight->mpNodeParent = parent;
                        sibling->mpNodeParent = parent->mpNodeParent;
                        if (parent == currentRoot)
                            currentRoot = sibling;
                        else if (parent == parent->mpNodeParent->mpNodeRight)
                            parent->mpNodeParent->mpNodeRight = sibling;
                        else
                            parent->mpNodeParent->mpNodeLeft = sibling;
                        sibling->mpNodeRight = parent;
                        parent->mpNodeParent = sibling;
                        root = currentRoot;
                        sibling = parent->mpNodeLeft;
                    }
                    if ((!sibling->mpNodeRight || sibling->mpNodeRight->mColor == 1) &&
                        (!sibling->mpNodeLeft || sibling->mpNodeLeft->mColor == 1))
                    {
                        sibling->mColor = 0;
                        child = parent;
                        parent = parent->mpNodeParent;
                    }
                    else
                    {
                        if (!sibling->mpNodeLeft || sibling->mpNodeLeft->mColor == 1)
                        {
                            sibling->mpNodeRight->mColor = 1;
                            sibling->mColor = 0;
                            root = FUN_00421160(sibling, root);
                            sibling = parent->mpNodeLeft;
                        }
                        sibling->mColor = parent->mColor;
                        parent->mColor = 1;
                        if (sibling->mpNodeLeft)
                            sibling->mpNodeLeft->mColor = 1;
                        root = FUN_004211B0(parent, root);
                        break;
                    }
                }
            } while (child != root);
        }
        if (child)
            child->mColor = 1;
    }
}

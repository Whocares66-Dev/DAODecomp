#pragma once

#include <EASTL/internal/red_black_tree.h>

// The FESL tree helpers operate on EASTL's right, left, parent and color fields.
typedef eastl::rbtree_node_base FeslTreeNode;

__forceinline eastl::rbtree_node_base *eastl::RBTreeIncrement(const rbtree_node_base *position)
{
    rbtree_node_base *node = const_cast<rbtree_node_base *>(position);
    if (node->mpNodeRight)
    {
        node = node->mpNodeRight;
        while (node->mpNodeLeft)
            node = node->mpNodeLeft;
    }
    else
    {
        rbtree_node_base *parent = node->mpNodeParent;
        while (node == parent->mpNodeRight)
        {
            node = parent;
            parent = parent->mpNodeParent;
        }
        if (node->mpNodeRight != parent)
            node = parent;
    }
    return node;
}

FeslTreeNode *FUN_004210E0(FeslTreeNode *node); // 0x004210E0
inline FeslTreeNode *FUN_00421120(FeslTreeNode *node)
{
    return eastl::RBTreeDecrement(node);
} // 0x00421120
FeslTreeNode *FUN_00421160(FeslTreeNode *node,
                           FeslTreeNode *root); // 0x00421160
FeslTreeNode *FUN_004211B0(FeslTreeNode *node,
                           FeslTreeNode *root); // 0x004211B0
inline void FUN_00421200(FeslTreeNode *node, FeslTreeNode *parent, FeslTreeNode *head, int side)
{
    eastl::RBTreeInsert(node, parent, head, static_cast<eastl::RBTreeSide>(side));
} // 0x00421200
inline void FUN_00425630(FeslTreeNode *node, FeslTreeNode *head)
{
    eastl::RBTreeErase(node, head);
} // 0x00425630

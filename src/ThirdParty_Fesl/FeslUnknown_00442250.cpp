// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00442250.h"

namespace Fesl
{

// FUNCTION: 0x00442250
FeslUnknown_00442250::Iterator FeslUnknown_00442250::FUN_00442250(const FeslUnknown_004424B0 &key)
{
    const FeslUnknown_004424B0 *needle = &key;
    FeslTreeNode *end = &sentinel;
    FeslTreeNode *node = sentinel.mpNodeParent;
    FeslTreeNode *found = &sentinel;
    while (node)
    {
        if (!(static_cast<Node *>(node)->value < *needle))
        {
            found = node;
            node = node->mpNodeLeft;
        }
        else
        {
            node = node->mpNodeRight;
        }
    }
    if (found != end && !(*needle < static_cast<Node *>(found)->value))
        return Iterator(found);
    return Iterator(end);
}

// FUNCTION: 0x00442400
FeslUnknown_00442250::InsertResult FeslUnknown_00442250::FUN_00442400(const FeslUnknown_004424B0 &key, int unused)
{
    FeslTreeNode *node = sentinel.mpNodeParent;
    FeslTreeNode *parent = &sentinel;
    bool less = true;
    while (node)
    {
        less = key < static_cast<Node *>(node)->value;
        parent = node;
        node = less ? node->mpNodeLeft : node->mpNodeRight;
    }
    node = parent;
    if (less)
    {
        if (parent != sentinel.mpNodeLeft)
        {
            parent = FUN_00421120(parent);
        }
        else
        {
            Iterator inserted = FUN_00442370(node, key, false);
            return InsertResult(inserted.node, true);
        }
    }
    if (static_cast<Node *>(parent)->value < key)
    {
        Iterator inserted = FUN_00442370(node, key, false);
        return InsertResult(inserted.node, true);
    }
    return InsertResult(parent, false);
}

// FUNCTION: 0x004433C0
FeslUnknown_00442250 &FeslUnknown_00442250::operator=(const FeslUnknown_00442250 &other)
{
    if (this != &other)
    {
        FUN_00442330(sentinel.mpNodeParent);
        sentinel.mpNodeRight = &sentinel;
        sentinel.mpNodeLeft = &sentinel;
        sentinel.mpNodeParent = 0;
        sentinel.mColor = 0;
        count = 0;
        if (other.sentinel.mpNodeParent)
        {
            FeslTreeNode *root = FUN_00442EE0(other.sentinel.mpNodeParent, &sentinel);
            sentinel.mpNodeParent = root;
            FeslTreeNode *node = sentinel.mpNodeParent;
            while (node->mpNodeRight)
                node = node->mpNodeRight;
            sentinel.mpNodeRight = node;
            node = sentinel.mpNodeParent;
            while (node->mpNodeLeft)
                node = node->mpNodeLeft;
            sentinel.mpNodeLeft = node;
            count = other.count;
        }
    }
    return *this;
}

} // namespace Fesl

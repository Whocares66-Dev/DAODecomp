// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00442250.h"
#include <string.h>

static __forceinline FeslTreeNode *MinNode(FeslTreeNode *p)
{
    while (p->mpNodeRight)
        p = p->mpNodeRight;
    return p;
}

static __forceinline FeslTreeNode *MaxNode(FeslTreeNode *p)
{
    while (p->mpNodeLeft)
        p = p->mpNodeLeft;
    return p;
}

// From src/ThirdParty_Fesl/0x004434C0_FUN_004434C0.cpp
// Copies the tree and its associated allocator state.
// FUNCTION: 0x004434C0
Fesl::UserKeySet::UserKeySet(const UserKeySet &other) : sentinel(), count(0), allocator(other.allocator)
{
    sentinel.mpNodeRight = &sentinel;
    sentinel.mpNodeLeft = &sentinel;
    sentinel.mpNodeParent = 0;
    sentinel.mColor = 0;
    count = 0;
    if (other.sentinel.mpNodeParent)
    {
        FeslTreeNode *root = FUN_00442EE0(other.sentinel.mpNodeParent, &sentinel);
        sentinel.mpNodeParent = root;
        sentinel.mpNodeRight = MinNode(sentinel.mpNodeParent);
        sentinel.mpNodeLeft = MaxNode(sentinel.mpNodeParent);
        count = other.count;
    }
}

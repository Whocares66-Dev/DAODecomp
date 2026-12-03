// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ContainerAllocator.h"
#include "Fesl/TreeNode.h"

struct FeslIdPair
{
    unsigned a, b;
};
struct FeslHashNode : FeslTreeNode
{
    unsigned key;
    unsigned value;
};
struct Tree
{
    int pad0;
    FeslTreeNode head;
    int count;
    FeslHashNode *freeNodes;
    Fesl::ContainerAllocator allocator;
    int padAllocator[2];
    unsigned size;
};

// From src/ThirdParty_Fesl/0x00439520_FUN_00439520.cpp
// Inserts a node into the tree, taking storage from its free list when
// available.
// FUNCTION: 0x00439520
void __fastcall FUN_00439520(Tree *self, void *, FeslHashNode **out, FeslHashNode *parent, unsigned *value, char flag)
{
    int side = !flag && parent != static_cast<FeslHashNode *>(&self->head) && value[0] >= parent->key;
    FeslHashNode *node = self->freeNodes;
    if (node)
        self->freeNodes = static_cast<FeslHashNode *>(node->mpNodeRight);
    else
        node = static_cast<FeslHashNode *>(self->allocator.Allocate(self->size, 0));
    if (&node->key)
        *reinterpret_cast<FeslIdPair *>(&node->key) = *reinterpret_cast<FeslIdPair *>(value);
    FUN_00421200(node, parent, &self->head, side);
    FeslHashNode **dest = (FeslHashNode * *volatile &)out;
    ++self->count;
    *dest = node;
}

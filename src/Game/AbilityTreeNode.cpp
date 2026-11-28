#include "AbilityTreeNode.h"

// From src/Core/0x0062CDF0_AbilityTreeNode_FreeChildren.cpp
// FUNCTION: 0x0062CDF0
void AbilityTreeNode::FreeChildren(char keepBuffer)
{
    std::vector<ECBase::ECDynArray<void *> *> &nodes =
        *reinterpret_cast<std::vector<ECBase::ECDynArray<void *> *> *>(children);
    unsigned int count = (unsigned int)nodes.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ECBase::ECDynArray<void *> *v = nodes[i];
        delete v;
    }
    if (keepBuffer != 0)
    {
        nodes.clear();
        std::vector<ECBase::ECDynArray<void *> *>().swap(nodes);
    }
    else
    {
        nodes.resize(0, 0);
    }
}

// FUNCTION: 0x0062D000
void AbilityTreeNode::DestroyChildren()
{
    ECBase::ECDynArray<AbilityTreeNode *> &nodes = *reinterpret_cast<ECBase::ECDynArray<AbilityTreeNode *> *>(children);
    const int count = nodes.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        nodes[i]->DestroyChildren();
    }
    FreeChildren(0);
}

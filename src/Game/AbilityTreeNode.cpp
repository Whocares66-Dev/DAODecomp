#include "AbilityTreeNode.h"

// FUNCTION: 0x0062D000
void AbilityTreeNode::DestroyChildren()
{
    ECBase::ECDynArray<AbilityTreeNode*>& nodes =
        *reinterpret_cast<ECBase::ECDynArray<AbilityTreeNode*>*>(children);
    const int count = nodes.InlineSize();
    for (int i = 0; i < count; ++i) {
        nodes[i]->DestroyChildren();
    }
    FreeChildren(0);
}

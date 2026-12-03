#pragma once
// Drafted by tools/gen_headers.py for AbilityTreeNode: verify and fix; every
// line is from what matched files prove.
#include "ECBase/ECDynArray.h"
#include <stddef.h>
class Ability;

class AbilityTreeNode
{
  public:
    // The three ability roots (AbilityChains::s_skillRoot and its siblings): the exe's
    // initializers (0x00AD0780) build the empty array and clear data.
    AbilityTreeNode() : children(0), data(0)
    {
    }
    explicit AbilityTreeNode(Ability *ability) : children(0), data(ability)
    {
    }
    void DestroyChildren();             // 0x0062D000
    void FreeChildren(char keepBuffer); // 0x0062CDF0

    ECBase::ECDynArray<AbilityTreeNode *> children; // +0x0
    Ability *data;                                  // +0x10
};
typedef char AbilityTreeNode_off_children[offsetof(AbilityTreeNode, children) == 0x0 ? 1 : -1];
typedef char AbilityTreeNode_off_data[offsetof(AbilityTreeNode, data) == 0x10 ? 1 : -1];

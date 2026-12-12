#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "SmartData/Attribute.h"

class Ability;
class AbilityGUIInfo;
class CCCreatureStats;

typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
    AbilityChainList;

class AbilityTreeNode
{
  public:
    // The three roots and every child use the same 0x14-byte node.
    AbilityTreeNode() : children(0), data(0)
    {
    }
    explicit AbilityTreeNode(Ability *ability) : children(0), data(ability)
    {
    }
    AbilityTreeNode *CreateNode(Ability *ability); // 0x0062DAB0
    void AddNodeRecursive(ECBase::ECList<Ability *> *list,
                          int depth);                                                                   // 0x0062DB40
    void Walk(CCCreatureStats *stats, AbilityChainList *chain, int *out, int depth, unsigned int mask); // 0x0062DCD0
    void DestroyChildren();                                                                             // 0x0062D000
    void FreeChildren(char keepBuffer);                                                                 // 0x0062CDF0

    ECBase::ECDynArray<AbilityTreeNode *> children; // +0x0
    Ability *data;                                  // +0x10
};

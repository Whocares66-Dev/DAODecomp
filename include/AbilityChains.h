#pragma once
#include "QueuedAbility.h"
#include "AbilityTreeNode.h"

// Owns the three roots and builds the skill, spell and talent chains.
class AbilityChains
{
  public:
    static ECBase::ECDynArray<QueuedAbility> CollectEntriesNotIn(
        ECBase::ECDynArray<QueuedAbility> *list,
        ECBase::ECDynArray<QueuedAbility> *previous);             // 0x0062E2C0
    static void Clear();                                          // 0x0062DA80
    static void Build();                                          // 0x0062E050
    static void Find(CCCreatureStats *stats, int kind, int mask); // 0x0062E9C0

  private:
    static AbilityTreeNode s_skillRoot;
    static AbilityTreeNode s_spellRoot;
    static AbilityTreeNode s_talentRoot;
    static unsigned char s_built;
};

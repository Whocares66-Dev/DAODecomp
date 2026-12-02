#pragma once
#include "Elem8.h"

#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "SmartData/Attribute.h"
#include <stddef.h>

class Ability;
class AbilityGUIInfo;
class AbilityInstance;
class AbilityTreeNode;
class CCCreatureStats;
class ResRef;

typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *> > AbilityChainList;

class AbilityChains
{
  public:
    static Elem8 s_outOfRangeEntry; // 0x00BFF9E4
    static ECBase::ECDynArray<Elem8> CollectEntriesNotIn(ECBase::ECDynArray<Elem8> *list,
                                                         ECBase::ECDynArray<Elem8> *previous); // 0x0062E2C0
    AbilityInstance *CreateAbilityInstance(unsigned int abilityId, int hint, const ECBase::ECString &itemTag,
                                           ResRef *resRef); // 0x0062D960
    AbilityChains *CreateNode(Ability *ability);            // 0x0062DAB0
    void AddNodeRecursive(ECBase::ECList<Ability *> *list,
                          int depth);                                                                   // 0x0062DB40
    void Walk(CCCreatureStats *stats, AbilityChainList *chain, int *out, int depth, unsigned int mask); // 0x0062DCD0
    static void Clear();                                                                                // 0x0062DA80
    static void Build();                                                                                // 0x0062E050
    static void Find(CCCreatureStats *stats, int kind, int mask);                                       // 0x0062E9C0

    ECBase::ECDynArray<AbilityChains *> children; // +0x0
    Ability *data;                                // +0x10

  private:
    __forceinline explicit AbilityChains(Ability *const &ability);

    static AbilityTreeNode s_skillRoot;
    static AbilityTreeNode s_spellRoot;
    static AbilityTreeNode s_talentRoot;
    static unsigned char s_built;
};

typedef char AbilityChains_off_children[offsetof(AbilityChains, children) == 0x0 ? 1 : -1];
typedef char AbilityChains_off_data[offsetof(AbilityChains, data) == 0x10 ? 1 : -1];
typedef char AbilityChains_size[sizeof(AbilityChains) == 0x14 ? 1 : -1];

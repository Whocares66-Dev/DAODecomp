#pragma once
// Drafted by tools/gen_headers.py for AbilityChains: verify and fix; every line is from what matched files prove.
#include "ECBase/ECList.h"
#include <stddef.h>
class AbilityNode; class CCCreatureStats; class GuiAbilityRecord; class PairArray; class Stub;

class AbilityChains {
public:
    void AddNodeRecursive(ECBase::ECList<AbilityNode*>* list, int depth);  // 0x0062DB40
    static void Build();  // 0x0062E050
    static PairArray CollectEntriesNotIn(PairArray* l, PairArray* oth);  // 0x0062E2C0
    AbilityNode* CreateNode(AbilityNode* parent);  // 0x0062DAB0
    static void Find(CCCreatureStats* stats, int kind, int b);  // 0x0062E9C0
    void Walk(CCCreatureStats* stats, Stub* chain, int* out, int depth, unsigned mask);  // 0x0062DCD0

    char children[16];  // +0x0
    GuiAbilityRecord* data;  // +0x10
};
typedef char AbilityChains_off_children[offsetof(AbilityChains, children) == 0x0 ? 1 : -1];
typedef char AbilityChains_off_data[offsetof(AbilityChains, data) == 0x10 ? 1 : -1];

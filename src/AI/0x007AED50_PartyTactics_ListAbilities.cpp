#include "CRules.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x007AED50 PartyTactics::ListAbilities.

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned count() const { return this->first == 0 ? 0 : this->last-this->first; }
    __forceinline T& at(unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return this->first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < count()) return at(i);
        return s_default;
    }
};
}







extern CRules* g_rules;

class CCCreatureStats;
namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreatureStats {
public:
    ECBase::ECDynArray<unsigned int>* GetAbilityVector(int abilityType);
};

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute stats;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class PartyTactics {
public:
    static unsigned int TargetTypeToAbilityTargetBit(unsigned int targetType);
    static bool __cdecl ListAbilities(unsigned int creature, int target, int conditionBase, void* out);
};

// callee body, matched at 0x007AC000 elsewhere
unsigned int PartyTactics::TargetTypeToAbilityTargetBit(unsigned int targetType)
{
    unsigned int result = 2;
    if (targetType == 1) {
        return 1;
    }
    if (targetType == 3) {
        result = 4;
    }
    return result;
}


// FUNCTION: 0x007AED50
bool __cdecl PartyTactics::ListAbilities(unsigned int creature, int target, int conditionBase, void* out)
{
    bool result = false;
    CCCreature* creatureObj = g_clientExoApp->GetCreatureById(creature);
    if (creatureObj != 0) {
        CCCreatureStats* stats = creatureObj->stats.Get();
        C2DASource* t1 = g_rules->gdaStore->FindTable(1);
        C2DASource* t2 = g_rules->gdaStore->FindTable(0x8b);
        if (stats != 0 && t1 != 0 && t2 != 0) {
            unsigned int targetBit = PartyTactics::TargetTypeToAbilityTargetBit(target);
            int cond = 0;
            if (conditionBase != 0) {
                t2->GetIntByRowId(conditionBase, 0x8a2e61df, &cond);
            }
            for (unsigned int idx = 1; idx <= 3; ++idx) {
                ECBase::ECDynArray<unsigned int>* vec = stats->GetAbilityVector(idx);
                unsigned int k = 0;
                if (k < vec->size()) {
                    do {
                        unsigned int rowId = (*vec)[k];
                        int i18, ic, i8, i14;
                        bool b1 = t1->GetIntByRowId(rowId, 0xacefc4c2, &i18);
                        b1 &= t1->GetIntByRowId(rowId, 0xf642429, &ic);
                        b1 &= t1->GetIntByRowId(rowId, 0x2eb7565c, &i8);
                        b1 &= t1->GetIntByRowId(rowId, 0x50a30845, &i14);
                        bool hit = false;
                        bool all = b1;
                        if (all && i18 == 4 && i14 != 0) {
                            bool f = (targetBit & 7) != 0;
                            if (cond == 0) {
                                hit = f || ic == 1;
                            } else {
                                hit = f && i8 != 0;
                            }
                        }
                        if (hit) {
                            result = true;
                            if (out == 0) {
                                return true;
                            }
                            unsigned int tmp = rowId;
                            ((std::vector<unsigned int>*)out)->push_back(tmp);
                        }
                        k = k + 1;
                    } while (k < (unsigned int)vec->size());
                }
            }
        }
    }
    return result;
}



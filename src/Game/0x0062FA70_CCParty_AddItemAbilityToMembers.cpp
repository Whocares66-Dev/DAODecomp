extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class CCItem;

namespace SmartData {
    template<class T> class Attribute {
    public:
        T Get();
    };
}

namespace ECBase {
    template<class T> class ECDynArray {
    public:
        int unk0;
        T* first;
        T* last;
        T* end;
        static T s_default;

        __forceinline unsigned int Count() const {
            T* begin = first;
            if (!begin) {
                _ReadWriteBarrier();
                return 0;
            }
            return static_cast<unsigned int>(last - begin);
        }

        __forceinline unsigned int CountFrom(T* begin) const {
            if (!begin) {
                _ReadWriteBarrier();
                return 0;
            }
            return static_cast<unsigned int>(last - begin);
        }
    };
}

template<> class SmartData::Attribute<ECBase::ECDynArray<unsigned int> > {
    int pad0[3];
    ECBase::ECDynArray<unsigned int> value;
public:
    __declspec(noinline) ECBase::ECDynArray<unsigned int>& Get();
};

__declspec(noinline) ECBase::ECDynArray<unsigned int>&
SmartData::Attribute<ECBase::ECDynArray<unsigned int> >::Get() {
    return value;
}

class CCCreatureStats {
public:
    bool HasAbilitySource(int ability, const ECBase::ECString& tag, int itemId);
};

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<CCCreatureStats*> stats;
    void AddAbility(int abilityId, CCItem* sourceObject);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    char pad0[0x244];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > poolMembers;
    unsigned int GetHero();
    void AddItemAbilityToMembers(CCItem* item);
};

class CCItem {
public:
    char pad0[0xb8];
    ECBase::ECString tagText;
    char padD4[0x660 - 0xd4];
    SmartData::Attribute<int> ability;
};

// FUNCTION: 0x0062FA70
void CCParty::AddItemAbilityToMembers(CCItem* item)
{
    int ability = item->ability.Get();
    if (ability != 200000) {
        unsigned int hero = GetHero();
        CCCreature* heroCreature = g_clientExoApp->GetCreatureById(hero);
        if (heroCreature != 0) {
            CCCreatureStats* stats = heroCreature->stats.Get();
            bool has = stats->HasAbilitySource(ability, item->tagText, -1);
            if (has == 0) {
                unsigned int i = 0;
                ECBase::ECDynArray<unsigned int>& pool = poolMembers.Get();
                for (;; ++i) {
                    unsigned int* first = pool.first;
                    if (i >= pool.Count()) {
                        break;
                    }
                    unsigned int* entry;
                    if (!first || i >= poolMembers.Get().CountFrom(first)) {
                        entry = &ECBase::ECDynArray<unsigned int>::s_default;
                    } else {
                        entry = poolMembers.Get().first + i;
                    }
                    unsigned int id = *entry;
                    CCCreature* member = g_clientExoApp->GetCreatureById(id);
                    if (member != 0) {
                        member->AddAbility(ability, item);
                    }
                }
            }
        }
    }
}




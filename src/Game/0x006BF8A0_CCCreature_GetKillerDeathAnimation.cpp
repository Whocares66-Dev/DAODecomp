#include <intrin.h>
// Candidate for 0x006BF8A0 CCCreature::GetKillerDeathAnimation. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

class CGameEffect {
public:
    int pad0[0x40 / 4];
    unsigned int unk40;
};
class CCCreature;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

struct EffectMatcher {
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    Fn fn;
    int type;
    unsigned char flag;
    int pad[1];

    
    ~EffectMatcher() { _ReadWriteBarrier(); }
    static bool __stdcall TypeIs(CGameEffect* effect, int type);
};

class EffectMatcherVector {
public:
    int unk0[4];
    EffectMatcherVector(unsigned int count);
    ~EffectMatcherVector() { ((std::vector<void*>*)this)->_Tidy(); }
    __forceinline EffectMatcherVector(EffectMatcher::Fn fn, int type, bool flag)
    {
        this->EffectMatcherVector::EffectMatcherVector(0);
        EffectMatcher m;
        m.fn = fn;
        m.type = type;
        m.flag = flag;
        PushBack(&m);
    }
    void PushBack(EffectMatcher* m);
};

class EffectsHolder {
public:
    int pad0;
    void CollectEffects(std::vector<CGameEffect*>* out, EffectMatcherVector* matchers, bool includeAll);
};

namespace NameRegistry { class Entry40; }
class CCCombatData {
public:
    static int s_weaponSetDW;
    static int s_weaponSetTW;
    static int s_weaponSetOW;
    static int s_weaponSetWS;
    NameRegistry::Entry40 GetVectorCopy_0x1C();
};

namespace NameRegistry {
class Entry40 {
public:
    int value; char pad[0x38];
    ~Entry40();
};
}

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;                 // 0x70
    char pad1[0xC60 - 0x74];
    CCCombatData* combatData;              // 0xC60
    int GetKillerDeathAnimation();
};

// FUNCTION: 0x006BF8A0
int CCCreature::GetKillerDeathAnimation()
{
    int result = 0;
    std::vector<CGameEffect*> list(0);
    {
        EffectMatcherVector matchers(EffectMatcher::TypeIs, 7, false);
        effects.CollectEffects(&list, &matchers, true);
    }
    if (list.first != 0)
    {
        int n = (int)(list.last - list.first);
        if (n != 0)
        {
            CGameEffect** p = ((unsigned int)n > 0) ? list.first : &ECBase::ECDynArray<CGameEffect*>::s_default;
            unsigned id = (*p)->unk40;
            CClientExoApp* app = g_clientExoApp;
            CCCreature* creature = app->GetCreatureById(id);
            if (creature != 0)
            {
                NameRegistry::Entry40 buf = creature->combatData->GetVectorCopy_0x1C();
                int w = buf.value;
                if (w == CCCombatData::s_weaponSetWS || w == CCCombatData::s_weaponSetOW)
                {
                    result = 0x16c;
                }
                else if (w == CCCombatData::s_weaponSetTW)
                {
                    result = 0x16d;
                }
                else if (w == CCCombatData::s_weaponSetDW)
                {
                    result = 0x16e;
                }

            }
        }
    }
    return result;
}

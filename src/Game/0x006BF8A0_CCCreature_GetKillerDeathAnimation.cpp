#include "EffectVectorStorage.h"
#include "ECBase/ECDynArray.h"
class CGameEffect;
template <> std::vector<CGameEffect *>::vector(size_type);
template <> __declspec(nothrow) void std::vector<CGameEffect *>::_Tidy();
#include <intrin.h>
#include "EffectMatcherVector.h"
#include "EffectsHolder.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x006BF8A0 CCCreature::GetKillerDeathAnimation. Check: python
// tools/daocheck.py <this file>

class CCCreature;

struct ScopedEffects
{
    int storage[sizeof(EffectVectorStorage<CGameEffect *>) / sizeof(int)];
    EffectVectorStorage<CGameEffect *> *get()
    {
        return (EffectVectorStorage<CGameEffect *> *)storage;
    }
    ScopedEffects(unsigned int n)
    {
        get()->EffectVectorStorage<CGameEffect *>::EffectVectorStorage(n);
    }
    ~ScopedEffects()
    {
        get()->_Tidy();
    }
};

struct ScopedMatcher : EffectMatchRule
{
    int padding;
    ~ScopedMatcher()
    {
        _ReadWriteBarrier();
    }
};

struct ScopedMatchers
{
    int storage[sizeof(EffectMatcherVector) / sizeof(int)];
    EffectMatcherVector *get()
    {
        return (EffectMatcherVector *)storage;
    }
    __forceinline ScopedMatchers(unsigned int n)
    {
        get()->EffectMatcherVector::EffectMatcherVector(n);
    }
    __forceinline ScopedMatchers(void *fn, int type, bool flag)
    {
        this->ScopedMatchers::ScopedMatchers(0);
        ScopedMatcher m;
        m.fn = fn;
        m.value = type;
        m.flag = flag;
        get()->PushBack(&m);
    }
    ~ScopedMatchers()
    {
        get()->_Tidy();
    }
};

namespace NameRegistry
{
class Entry40;
}
class CCCombatData
{
  public:
    static int s_weaponSetDW;
    static int s_weaponSetTW;
    static int s_weaponSetOW;
    static int s_weaponSetWS;
    NameRegistry::Entry40 GetVectorCopy_0x1C();
};

namespace NameRegistry
{
class Entry40
{
  public:
    int value;
    char pad[0x38];
    ~Entry40();
};
} // namespace NameRegistry

class CClientExoApp
{
  public:
    CCCreature *GetCreatureById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CCCreature
{
  public:
    int pad0[0x70 / 4];
    EffectsHolder effects; // 0x70
    char pad1[0xC60 - 0x70 - sizeof(EffectsHolder)];
    CCCombatData *combatData; // 0xC60
    int GetKillerDeathAnimation();
};

// FUNCTION: 0x006BF8A0
int CCCreature::GetKillerDeathAnimation()
{
    int result = 0;
    ScopedEffects storage(0);
    EffectVectorStorage<CGameEffect *> &list = *storage.get();
    {
        ScopedMatchers matchers((void *)&EffectMatcher::TypeIs, 7, false);
        effects.CollectEffects(&list, matchers.get(), true);
    }
    if (list._Myfirst != 0)
    {
        int n = (int)(list._Mylast - list._Myfirst);
        if (n != 0)
        {
            CGameEffect **p = ((unsigned int)n > 0) ? list._Myfirst : &ECBase::ECDynArray<CGameEffect *>::s_default;
            unsigned id = ((unsigned int *)*p)[0x40 / 4];
            CClientExoApp *app = g_clientExoApp;
            CCCreature *creature = app->GetCreatureById(id);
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

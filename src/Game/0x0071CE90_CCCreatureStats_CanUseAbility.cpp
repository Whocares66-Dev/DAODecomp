#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::wstring& std::basic_string<wchar_t>::operator=(const std::wstring&);
#include "CRules.h"
#include <vector>
#include "EffectsHolder.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
// Isolate the header's unrelated partial support declarations from EffectsHolder.
#define Template CreaturePropertyTemplate
#define vector CreaturePropertyVector
#define wstring CreaturePropertyWString
#include "CreatureProperty.h"
#undef wstring
#undef vector
#undef Template
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x0071CE90 CCCreatureStats::CanUseAbility.

namespace std {

}


template<class T> struct StackReference { const T& value; __forceinline StackReference(const T& v) : value(v) {} };
namespace Core { template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key); }

__forceinline bool ContainsAbility(const std::vector<unsigned int>& values, unsigned int key) {
    return Core::VectorContains(values, StackReference<unsigned int>(key));
}




extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template <class T>
class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    int unkC;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T* Ptr(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
}

typedef ECBase::ECDynArray<CreatureProperty*> PropArray;

class CreatureProperties : public PropArray {
public:
    __forceinline float GetModifier(unsigned int id);
    __forceinline float GetCurrent(unsigned int id);
    CreatureProperty** GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

__forceinline float CreatureProperties::GetModifier(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        return (*GetProperty(id))->GetModifier();
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        return (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->GetModifier();
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->GetModifier();
    }
    return 0.0f;
}

__forceinline float CreatureProperties::GetCurrent(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        return (*GetProperty(id))->GetCurrent();
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        return (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

class CCCreature;

class CreatureAbilities {
public:
    bool CanUseItem(int abilityId, CCCreature* creature, std::wstring* tag);
};



class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature : public CCObject {
public:
    unsigned int ForScript_IsConjuring();
};



extern CRules* g_rules;

int GetAbilityType(unsigned int ability, int hint);

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0xf8 - 0x60];
    std::vector<unsigned int> activeModalAbilities;
    char pad2[0x190 - 0x108];
    CreatureProperties properties;
    CreatureAbilities* creatureAbilities;

    bool ClassHasMana();
    bool HasAbilitySource(int ability, std::wstring* tag, int itemId);
    int ForScript_CanUseConditionedAbility(unsigned int ability, int maxValue, int* out);
    float ForScript_GetRemainingCooldown(unsigned int ability, std::wstring* tag);
    int CanUseAbility(unsigned int ability, int* out, std::wstring* name);
};

// FUNCTION: 0x0071CE90
int CCCreatureStats::CanUseAbility(unsigned int ability, int* out, std::wstring* name) {
    if (ability == 0) {
        goto fail1;
    }
    {
    int type = GetAbilityType(ability, 0);
    std::wstring s;
    if (type == 4) {
        if (name != 0) {
            s = *name;
        }
        if (!HasAbilitySource(ability, &s, -1)) {
            if (out != 0) {
                *out = 0x3ba76;
            }
            goto fail1;
        } else if (creatureAbilities != 0 && !creatureAbilities->CanUseItem(ability, creature, &s)) {
            if (out != 0) {
                *out = 0;
            }
            goto fail2;
        }
    }
    {
    if (ContainsAbility(activeModalAbilities, ability)) {
        return 1;
    } }
    unsigned int flags = (4u << type) | 0x80u;
    if ((flags & ((EffectsHolder*)((char*)creature + 0x70))->GetEffectsFlags()) != 0) {
        if (out != 0) {
            *out = 0x36a90;
        }
        return 0;
    }
    float cost = 0.0f;
    g_rules->GetFloat(1, ability, 0xf03d763e, &cost);
    float modifier = properties.GetModifier(41);
    float factor = (float)((double)modifier * 0.009999999776482582 + 1.0);
    cost = factor * cost;
    float current = properties.GetCurrent(8);
    if (current < cost) {
        if (!ContainsAbility(activeModalAbilities, 0x29cc)) {
            if (out != 0) {
                *out = ClassHasMana() ? 0x5bdcb : 0x5bdcc;
            }
            return 0;
        }
    }
    int r = ForScript_CanUseConditionedAbility(ability, 0x7fffffff, out);
    if (!r) return 0;
    if (ForScript_GetRemainingCooldown(ability, &s) > 0.0f) return 0;
    {
        {
            int cmd = creature->GetCurrentCommand();
            if (cmd == 0 || *(char*)(cmd + 2) != 0x19 || *(int*)(cmd + 4) == 0) {
                goto ret1;
            }
            if (((CDataArrays*)*(int*)(cmd + 4))->GetInteger(0) != (int)ability) {
                goto ret1;
            }
            unsigned int conj = creature->ForScript_IsConjuring();
            if (conj != 0x25 && conj != 7) {
                goto ret1;
            }
            if (out != 0) {
                *out = 0x60a03;
            }
        }
    }
    return 0;
ret1:
    return 1;
    }
fail1:
    _ReadWriteBarrier();
    return 0;
fail2:
    return 0;
}



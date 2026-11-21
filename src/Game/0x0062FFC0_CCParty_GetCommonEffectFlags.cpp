#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// best attempt, score 71 (0 = match), GPT-6.1 Terra (Codex): Best score 71, first difference +0x1f: pointer selection branches and second lookup reload/register differ. Tried pointer arithmetic forms, null and bound condition variants, inline accessor, volatile reload, and signed versus unsigned size arithmetic. Adding n && i < n improved score from 76 to 71; volatile reload produces correct second branch shape but uses ecx for the reload and remains two bytes short. Suspect source accessor structure controls speculative lea and reload.
namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    unsigned int size();
};
}

class EffectsHolder {
public:
    unsigned int GetEffectsFlags();
};

class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class Stub {
public:
    std::vector<unsigned int>* GetAddress_0xC();
};

class CCParty {
public:
    char pad0[0x194];
    Stub stub;
    unsigned int GetCommonEffectFlags();
};

// FUNCTION: 0x0062FFC0
unsigned int CCParty::GetCommonEffectFlags()
{
    std::vector<unsigned int>* v = stub.GetAddress_0xC();
    unsigned int result = 0xffffffff;
    for (unsigned int i = 0; i < v->size(); ++i) {
        unsigned int* first = v->first;
        unsigned int n = first == 0 ? 0 : (unsigned int)(v->last - first);
        unsigned int* p;
        if (i < n)
            { _ReadWriteBarrier(); p = first + i; }
        else
            p = (unsigned int*)&ECBase::ECDynArray<CCCreature*>::s_default;
        if (*p != 0) {
            unsigned int* q;
            if (first != 0 && i < (unsigned int)(v->last - first))
                { _ReadWriteBarrier(); q = v->first; _ReadWriteBarrier(); q += i; }
            else
                q = (unsigned int*)&ECBase::ECDynArray<CCCreature*>::s_default;
            result &= ((CCCreature*)*q)->effects.GetEffectsFlags();
        }
    }
    return result;
}


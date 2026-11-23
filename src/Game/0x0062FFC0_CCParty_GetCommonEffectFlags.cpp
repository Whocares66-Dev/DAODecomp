#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
#include <intrin.h>
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
// best attempt, score 71 (0 = match), GPT-6.1 Terra (Codex): Best score 71, first difference +0x1f: pointer selection branches and second lookup reload/register differ. Tried pointer arithmetic forms, null and bound condition variants, inline accessor, volatile reload, and signed versus unsigned size arithmetic. Adding n && i < n improved score from 76 to 71; volatile reload produces correct second branch shape but uses ecx for the reload and remains two bytes short. Suspect source accessor structure controls speculative lea and reload.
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

class PartyStorage {
public:
    EffectVectorStorage<unsigned int>* GetAddress_0xC();
};

class CCParty {
public:
    char pad0[0x194];
    PartyStorage stub;
    unsigned int GetCommonEffectFlags();
};

// FUNCTION: 0x0062FFC0
unsigned int CCParty::GetCommonEffectFlags()
{
    EffectVectorStorage<unsigned int>* v = stub.GetAddress_0xC();
    unsigned int result = 0xffffffff;
    for (unsigned int i = 0; i < v->size(); ++i) {
        unsigned int* _Myfirst = v->_Myfirst;
        unsigned int n = _Myfirst == 0 ? 0 : (unsigned int)(v->_Mylast - _Myfirst);
        unsigned int* p;
        if (i < n)
            { _ReadWriteBarrier(); p = _Myfirst + i; }
        else
            p = (unsigned int*)&ECBase::ECDynArray<CCCreature*>::s_default;
        if (*p != 0) {
            unsigned int* q;
            if (_Myfirst != 0 && i < (unsigned int)(v->_Mylast - _Myfirst))
                { _ReadWriteBarrier(); q = v->_Myfirst; _ReadWriteBarrier(); q += i; }
            else
                q = (unsigned int*)&ECBase::ECDynArray<CCCreature*>::s_default;
            result &= ((CCCreature*)*q)->effects.GetEffectsFlags();
        }
    }
    return result;
}


#include "Gff4/BlockRef.h"
#include "EffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"
#include "EffectMatcherVector.h"

#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectsManager.h"
#include <stddef.h>
template __declspec(noinline) bool std::vector<void *>::empty() const;
template __declspec(noinline) std::vector<unsigned>::size_type std::vector<unsigned>::size() const;

class EffectIndices : public std::vector<unsigned>
{
  public:
    __forceinline unsigned &operator[](unsigned i)
    {
        unsigned count = _Myfirst ? unsigned(_Mylast - _Myfirst) : 0;
        if (i < count)
            _ReadWriteBarrier();
        else
            _ReadWriteBarrier();
        return _Myfirst[i];
    }
};

class MatcherPattern : public EffectMatcherVector
{
  public:
    __forceinline MatcherPattern(EffectMatcher &m, void *f, int a, bool b) : EffectMatcherVector(0)
    {
        m.fn = f;
        m.arg = a;
        m.flag = b;
        push_back(m);
    }
};

class EffectTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int GetTargetState();
    virtual bool vf68();
};

namespace Gff4
{
}

class AbilityMatchers : public EffectMatcherVector
{
  public:
    __forceinline AbilityMatchers(EffectMatcher &r) : EffectMatcherVector(0)
    {
        r.fn = (void *)&EffectMatcher::AbilityIs;
        r.arg = 0;
        r.flag = true;
        push_back(r);
    }
    ~AbilityMatchers()
    {
    }
};

namespace
{
typedef EffectsHolder StdLayoutClass0;
typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];
typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];
} // namespace

// From src/Game/0x00A64630_EffectsHolder_HasEffectListField.cpp
// FUNCTION: 0x00A64630
bool EffectsHolder::HasEffectListField(void *saveStruct)
{
    return ((Gff4::BlockRef *)saveStruct)->HasField(0x40ef);
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
EffectList *EffectsHolder::vf04()
{
    return 0;
}

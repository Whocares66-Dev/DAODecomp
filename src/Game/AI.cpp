// The original translation unit of the object 0x007C49B0..0x007C4A80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AI.h"
#include "CCCreature.h"
#include "GameModes.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "EffectMatcherVector.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "Gff4/BlockRef.h"
#include "EffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"
#include "Stub.h"

template <> std::vector<unsigned>::vector(size_type);

template <> __declspec(nothrow) void std::vector<unsigned>::_Tidy();

template <> std::vector<void *>::vector(size_type);

template <> __declspec(nothrow) void std::vector<void *>::_Tidy();

#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectsManager.h"

template <> bool std::vector<void *>::empty() const;

template <> std::vector<unsigned>::size_type std::vector<unsigned>::size() const;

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
        PushBack(&m);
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

class EffectObject
{
  public:
    int pad0[10];
    int state; // +0x28
};

class AbilityMatchers : public EffectMatcherVector
{
  public:
    __forceinline AbilityMatchers(EffectMatchRule &r) : EffectMatcherVector(0)
    {
        r.fn = (void *)&EffectMatcher::AbilityIs;
        r.value = 0;
        r.flag = true;
        PushBack(&r);
    }
    ~AbilityMatchers()
    {
    }
};

#include <stddef.h>

namespace
{
typedef EffectsHolder StdLayoutClass0;

typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];

typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];

} // namespace

// FUNCTION: 0x007C49B0
int __cdecl AI::AdjustAILevelForBand(void *creature, int baseLevel)
{
    int level = baseLevel;
    CCCreature *c = static_cast<CCCreature *>(creature);
    int r = c->IsDead();
    if (r == 0)
    {
        int s = static_cast<SEffectsHolder *>(c)->GetModelLodLevel();
        switch (s)
        {
        case 0:
            level = level + 2;
            break;
        case 2:
            level = level + 1;
            break;
        }
    }
    else
    {
        level = level - 1;
    }
    int u = ((level <= 0) - 1) & level;
    if (u >= 4)
    {
        u = 4;
    }
    return u;
}

// FUNCTION: 0x007C4A10
float __cdecl GameModes::DistanceToFocus2D(void *position)
{
    float result = 0.0f;
    if (g_clientExoApp != 0)
    {
        GameModeController *gm = g_clientExoApp->gameModeController;
        if (gm != 0)
        {
            CameraControllerExplore *cam = gm->cameraController;
            if (cam != 0)
            {
                result = Math::Vector4f::Distance2D(static_cast<const Math::Vector4f *>(position),
                                                    &reinterpret_cast<const Math::Vector4f &>(cam->GetFocus()));
            }
        }
    }
    return result;
}

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template <> void std::vector<void *>::_Tidy() throw();

namespace
{
class EffectMatchers : public EffectMatcherVector
{
  public:
    __forceinline EffectMatchers(EffectMatcher::Predicate test, int kind, bool inverted) : EffectMatcherVector(0)
    {
        const EffectMatcher matcher(test, kind, inverted);
        PushBack(matcher);
    }
};

} // namespace

// From src/Game/0x007C4A60_EffectsHolder_ShouldStartEffectVisual.cpp
// FUNCTION: 0x007C4A60
unsigned char __cdecl EffectsHolder::ShouldStartEffectVisual(void *effect, void *target)
{
    if (((EffectObject *)effect)->state == 1)
    {
        int r = ((EffectTarget *)target)->GetTargetState();
        if (r > 2)
        {
            return 0;
        }
    }
    return 1;
}

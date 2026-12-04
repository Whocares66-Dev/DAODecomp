#include "SEffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"
#include "EffectMatcherVector.h"
#include "EffectsManager.h"
#include "CCArea.h"
#include "AIMaster.h"
#include "CClientExoApp.h"

struct VisualEffectMatchers
{
    EffectMatcherVector matchers;
    __forceinline VisualEffectMatchers() : matchers(0)
    {
        EffectMatcher matcher;
        matcher.fn = (void *)EffectMatcher::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers.push_back(matcher);
    }
    ~VisualEffectMatchers()
    {
    }
};

struct DeathEffectMatchers
{
    EffectMatcherVector matchers;
    __forceinline DeathEffectMatchers() : matchers(0)
    {
        EffectMatcher desc;
        desc.fn = (void *)EffectMatcher::DurationTypeIs;
        desc.arg = 6;
        desc.flag = 0;
        matchers.push_back(desc);
    }
    ~DeathEffectMatchers() throw()
    {
    }
};

struct IdMatchers : public EffectMatcherVector
{
    __forceinline IdMatchers(int effectId) : EffectMatcherVector(0)
    {
        push_back(EffectMatcher(effectId));
    }
};

// From src/Game/0x00689AA0_SEffectsHolder_CreateVisual.cpp
// FUNCTION: 0x0067A3B0 EffectsHolder::~EffectsHolder
void ForceEmitEffectsHolderDtor(EffectsHolder *h)
{
    h->EffectsHolder::~EffectsHolder();
}

// FUNCTION: 0x00689AA0
int SEffectsHolder::CreateVisual(int a0, int a1, int a2, int a3, int a4)
{
    return -1;
}

// From src/Game/0x00689B20_SEffectsHolder_RunEventScript.cpp
// FUNCTION: 0x00689B20
void SEffectsHolder::RunEventScript(int event_id)
{
    ((CCArea *)((char *)this - 0xcc))->RunAreaEventScript((void *)event_id);
}

void SEffectsHolder::SEffectsHolder_SetControllerInteractionCount(unsigned char)
{
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
unsigned char SEffectsHolder::IsNotDeathblowing()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::PlayAnimation(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::SetAnimationPaused(unsigned char)
{
}

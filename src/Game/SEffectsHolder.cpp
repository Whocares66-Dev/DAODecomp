#include "SEffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"
#include "EffectMatcherVector.h"
#include "EffectsManager.h"
#include "CCArea.h"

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

#include "AIMaster.h"

#include "CClientExoApp.h"

// Defined here as in the original unit: the compiler then knows Get keeps ecx.
__declspec(noinline) void *EffectsManager::Get()
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai != 0)
        return ai->effectsManager;
    return 0;
}

void *operator new(unsigned int);
void operator delete(void *) throw();

// From src/Game/0x00689AA0_SEffectsHolder_CreateVisual.cpp
// FUNCTION: 0x0067A3B0 EffectsHolder::~EffectsHolder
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

// From src/Game/0x0079F200_SEffectsHolder_WriteToSave.cpp
// FUNCTION: 0x0079F200
void SEffectsHolder::WriteToSave(void *saveStruct)
{
    EffectList *list = GetEffectList();
    if (list != 0)
    {
        list->WriteToSave(saveStruct);
    }
}

// From src/Game/0x0079F220_SEffectsHolder_ReadFromSave.cpp
// FUNCTION: 0x0079F220
void SEffectsHolder::ReadFromSave(void *a, void *b, void *c)
{
    EffectList *list = GetEffectList();
    if (list)
    {
        list->ReadFromSave(a, b, c);
    }
}

// From src/Game/0x0079F460_SEffectsHolder_SEffectsHolder.cpp
// FUNCTION: 0x0079F460
SEffectsHolder::SEffectsHolder()
{
    notify = 1;
    immediate = 0;
}

// From src/Game/0x0079F4A0_SEffectsHolder_HasTopDeathEffect.cpp
// FUNCTION: 0x0079F4A0
bool SEffectsHolder::HasTopDeathEffect(bool requireFlag3)
{
    CGameEffect *e = vf04()->GetDword_0x0();
    bool result = false;
    if (e != 0)
    {
        result = (e->durationType == 6 && e->invalid == 0);
        if (result && requireFlag3)
        {
            result = (e->engineParams.GetFlag(3) == 1);
        }
    }
    return result;
}

// From src/Game/0x0079F6C0_SEffectsHolder_HasEffectOfType.cpp
// FUNCTION: 0x0079F6C0
bool SEffectsHolder::HasEffectOfType(int type)
{
    EffectMatcherVector matchers(0);
    matchers.push_back(EffectMatcher(EffectMatcher::TypeIs, type, 0));
    std::vector<void *> pattern(0);
    if (this->GetEffectList() != 0)
    {
        ((EffectList *)this->GetEffectList())->CollectEffectsMatchingPattern(&pattern, &matchers);
    }
    return pattern.size() > 0;
}

// From src/Game/0x0079FD00_SEffectsHolder_StartHeldVisualEffect.cpp
// FUNCTION: 0x0079FD00
void SEffectsHolder::StartHeldVisualEffect(int effectId)
{
    EffectsManager *manager = (EffectsManager *)EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (manager)
    {
        typedef void (EffectsManager::*ForEachRefFn)(SEffectsHolder *, const EffectMatcherVector &,
                                                     int (EffectsManager::*)(SEffectsHolder *, CGameEffect *));
        (manager->*reinterpret_cast<ForEachRefFn>(
                       static_cast<void (EffectsManager::*)(SEffectsHolder *, EffectMatcherVector *,
                                                            int (EffectsManager::*)(SEffectsHolder *, CGameEffect *))>(
                           &EffectsManager::ForEachMatchingEffect)))(
            this, EffectMatcherVector((EffectMatcher::Fn)EffectMatcher::IdIs, effectId, false),
            &EffectsManager::StartHeldVisualCallback);
    }
}

// From src/Game/0x007A0750_SEffectsHolder_StopAllEffectVisuals.cpp
// FUNCTION: 0x007A0750
void SEffectsHolder::StopAllEffectVisuals()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr)
    {
        VisualEffectMatchers filter;
        mgr->ForEachMatchingEffect(this, &filter.matchers, &EffectsManager::RemoveVisualEffectKeep);
    }
}

// From src/Game/0x007A07F0_SEffectsHolder_StopEffectVisualsMatching.cpp
// FUNCTION: 0x007A07F0
void SEffectsHolder::StopEffectVisualsMatching(EffectMatcherVector *filter)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    // VC8 merges the two compiler barriers while keeping this in ESI across
    // Get().
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr != 0)
    {
        EffectMatcherVector *matchers = filter;
        EffectMatcher matcher;
        matcher.fn = (void *)EffectMatcher::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers->push_back(matcher);
        mgr->ForEachMatchingEffect(this, matchers, &EffectsManager::RemoveVisualEffectKeep);
    }
}

// From src/Game/0x007A0D30_SEffectsHolder_RemoveDeathEffects.cpp
// FUNCTION: 0x007A0D30
void SEffectsHolder::RemoveDeathEffects()
{
    DeathEffectMatchers matchers;
    RemoveMatchingEffects(&matchers.matchers, true);
}

// From src/Game/0x007A16F0_SEffectsHolder_RemoveAllEffectsAndDropQuiet.cpp
// FUNCTION: 0x007A16F0
void SEffectsHolder::RemoveAllEffectsAndDropQuiet()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        notify = 0;
        mgr->RemoveAllEffectsAndDrop(this);
        notify = 1;
    }
}

// From src/Game/0x007A1710_SEffectsHolder_RemoveAllEffects.cpp
// FUNCTION: 0x007A1710
void SEffectsHolder::RemoveAllEffects()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        immediate = 1;
        notify = 0;
        mgr->RemoveAllEffectsKeep(this);
        notify = 1;
        immediate = 0;
    }
}

// From src/Game/0x007A1740_SEffectsHolder_RemoveEffectById.cpp
// FUNCTION: 0x007A1740
void SEffectsHolder::RemoveEffectById(int effectId)
{
    IdMatchers matchers(effectId);
    RemoveMatchingEffects(&matchers, false);
}

// From src/Game/0x007A17D0_SEffectsHolder_ApplyAllEffects.cpp
// FUNCTION: 0x007A17D0
void SEffectsHolder::ApplyAllEffects(unsigned char param_1)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        notify = param_1;
        mgr->ApplyAllEffects(this);
        notify = 1;
    }
}

// From src/Game/0x007A1800_SEffectsHolder_UpdateEffects.cpp
// FUNCTION: 0x007A1800
void SEffectsHolder::UpdateEffects()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr)
    {
        mgr->Update(this);
    }
}

// From src/Game/0x007A1A20_SEffectsHolder_AddEffect.cpp
// FUNCTION: 0x007A1A20
int SEffectsHolder::AddEffect(void *effect)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        return mgr->AddEffect(this, (CGameEffect **)&effect);
    }
    return 0;
}

// From src/Game/0x007A1A40_SEffectsHolder_ApplyDeathEffect.cpp
// FUNCTION: 0x007A1A40
void SEffectsHolder::ApplyDeathEffect()
{
    CGameEffect *e = new CGameEffect(7);
    unsigned int creator = this->Get();
    e->SetCreator(creator);
    e->durationType = 6;
    e->SetInteger(0, 1);
    AddEffect(e);
}

// The effects table's no-op slots share the exe's empty bodies (0x005BDCF0 no arguments, 0x00455850 one argument).
void SEffectsHolder::MarkEffectsDirty()
{
}

void SEffectsHolder::SEffectsHolder_SetControllerInteractionCount(unsigned char)
{
}

void SEffectsHolder::SetMovementSpeedMultiplier(float)
{
}

void SEffectsHolder::SEffectsHolder_OnSyncEffectApplied(CGameEffect *)
{
}

void SEffectsHolder::SEffectsHolder_OnSyncEffectRemoved(void *)
{
}

void SEffectsHolder::SEffectsHolder_OnDeath()
{
}

void SEffectsHolder::SEffectsHolder_OnRevive()
{
}

void SEffectsHolder::SEffectsHolder_SetAbilityUpkeepCost(float)
{
}

// the exe folds this trivial body with Stub::ReturnMinusOne_Arg1 (0x00401E40)
int SEffectsHolder::CreateVisualForEffect(void *)
{
    return -1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
unsigned char SEffectsHolder::IsActive()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
unsigned char SEffectsHolder::IsNotDeathblowing()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SEffectsHolder::RemoveVfx(int, int)
{
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
AnimBase *SEffectsHolder::GetAnimation()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::ApplyCameraShake(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::PlayAnimation(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::QueueEffectAnimation(CGameEffect *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::SetAnimationPaused(unsigned char)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::SetFadeScale(float)
{
}

#pragma once
// EffectsManager: two handler tables, indexed by effect type (structs.csv: sizeof 0x8).
// The handlers are members (holder, effect), stored in the tables by InitHandlerTables (0x007A1820);
// RemoveAlpha 0x0079FA30 keeps ecx (this) live and returns with ret 8.
#include "SEffectsHolder.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"

class EffectsManager {
public:
    typedef int (EffectsManager::*Handler)(SEffectsHolder* holder, CGameEffect* effect);

    EffectsManager();
    ~EffectsManager();
    static void* Get();
    void InitHandlerTables();
    // the product of float parameter `type` over the holder's effects, skipping the effect with id excludedId;
    // a member: its callers (RemoveAlpha 0x0079FA30) keep this in ecx for it, though its body never reads it
    float GetEffectFloatProduct(SEffectsHolder* holder, int type, float initial, int excludedId);

    // the callbacks passed to ForEachMatchingEffect, and the effect lifecycle entry points
    static bool __stdcall IsVisualUnstarted(SEffectsHolder* holder, CGameEffect* effect);  // 0x0079F330
    static int __stdcall IsHeldOrNonVisualEffect(CGameEffect* effect);  // 0x0079F380
    static int __stdcall StartHeldVisualCallback(SEffectsHolder* holder, CGameEffect* effect);  // 0x0079F3B0
    static int __stdcall RemoveEffectAndDrop(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A0C20
    void ForEachMatchingEffect(SEffectsHolder* holder, EffectMatcherVector* filter, Handler callback);  // 0x0079F5D0
    void SelectTopEffectVisual(SEffectsHolder* holder, CGameEffect* effect, bool flag);  // 0x0079F7A0
    void FitDurationToVisual(SEffectsHolder* holder, CGameEffect* effect, bool flag);  // 0x0079FA70
    void StartEffectVisual(SEffectsHolder* holder, CGameEffect* effect, int flag);  // 0x0079FC10
    int RemoveVisualEffectKeep(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A0210
    void RaiseRemoveEffect(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A0840
    int RemoveEffect(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A08E0
    int EndEffect(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A0A90
    int EndMatchingEffects(SEffectsHolder* holder, EffectMatcherVector* filter);  // 0x007A0AF0
    int AgeEffect(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A0B10
    int RemoveEffectKeep(SEffectsHolder* holder, CGameEffect* effect);  // 0x007A0C50
    void Update(SEffectsHolder* holder);  // 0x007A1500
    void RemoveAllEffectsAndDrop(SEffectsHolder* holder);  // 0x007A1570
    void RemoveAllEffectsKeep(SEffectsHolder* holder);  // 0x007A15E0
    void ApplyAllEffects(SEffectsHolder* holder);  // 0x007A1650
    int AddEffect(SEffectsHolder* holder, CGameEffect** effectRef);  // 0x007A1920

    int ApplyInteractiveMarker(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveInteractiveMarker(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyVisualEffect(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveVisualEffect(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyAreaOfEffect(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveAreaOfEffect(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyCameraShake(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyDeathEffectHandler(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveDeathEffectHandler(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyParalyze(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveParalyze(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyMovementRate(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveMovementRate(SEffectsHolder* holder, CGameEffect* effect);
    int ApplyAlpha(SEffectsHolder* holder, CGameEffect* effect);
    int RemoveAlpha(SEffectsHolder* holder, CGameEffect* effect);

    Handler* applyHandlers;   // +0x0
    Handler* removeHandlers;  // +0x4
};

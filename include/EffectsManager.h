#pragma once
// EffectsManager: two handler tables, indexed by effect type (structs.csv:
// sizeof 0x8). The handlers are members (holder, effect), stored in the tables
// by InitHandlerTables (0x007A1820); RemoveAlpha 0x0079FA30 keeps ecx (this)
// live and returns with ret 8.
#include "SEffectsHolder.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"
namespace Math { class Vector4f; }

class __single_inheritance EffectsManager
{
  public:
    typedef int (EffectsManager::*Handler)(SEffectsHolder *holder, CGameEffect *effect);

    EffectsManager();                     // 0x0079F120
    ~EffectsManager();                    // 0x0079F140
    static void MarkStaticsInitialized(); // 0x0079F110
    static EffectsManager *Get();                // 0x0079F480
    void InitHandlerTables();             // 0x007A1820
    // the product of float parameter `type` over the holder's effects, skipping
    // the effect with id excludedId; a member: its callers (RemoveAlpha
    // 0x0079FA30) keep this in ecx for it, though its body never reads it
    float GetEffectFloatProduct(SEffectsHolder * holder, int type, float initial,
                                int excludedId); // 0x0079F910

    // the callbacks passed to ForEachMatchingEffect, and the effect lifecycle
    // entry points
    bool IsVisualUnstarted(SEffectsHolder * holder,
                           CGameEffect * effect);      // 0x0079F330
    int IsHeldOrNonVisualEffect(CGameEffect * effect); // 0x0079F380
    int StartHeldVisualCallback(SEffectsHolder * holder,
                                CGameEffect * effect); // 0x0079F3B0
    int RemoveEffectAndDrop(SEffectsHolder * holder,
                            CGameEffect * effect); // 0x007A0C20
    void ForEachMatchingEffect(SEffectsHolder * holder, EffectMatcherVector * filter,
                               Handler callback); // 0x0079F5D0
    void SelectTopEffectVisual(SEffectsHolder * holder, CGameEffect * effect,
                               bool flag); // 0x0079F7A0
    void FitDurationToVisual(SEffectsHolder * holder, CGameEffect * effect,
                             unsigned char flag); // 0x0079FA70
    void StartEffectVisual(SEffectsHolder * holder, CGameEffect * effect,
                           Math::Vector4f * flag); // 0x0079FC10
    void RaiseApplyEffect(SEffectsHolder * holder,
                          CGameEffect * effect); // 0x0079FE90
    int RemoveVisualEffectKeep(SEffectsHolder * holder,
                               CGameEffect * effect); // 0x007A0210
    void RaiseRemoveEffect(SEffectsHolder * holder,
                           CGameEffect * effect);                    // 0x007A0840
    int RemoveEffect(SEffectsHolder * holder, CGameEffect * effect); // 0x007A08E0
    int EndEffect(SEffectsHolder * holder, CGameEffect * effect);    // 0x007A0A90
    void EndMatchingEffects(SEffectsHolder * holder,
                            EffectMatcherVector * filter);        // 0x007A0AF0
    int AgeEffect(SEffectsHolder * holder, CGameEffect * effect); // 0x007A0B10
    int RemoveEffectKeep(SEffectsHolder * holder,
                         CGameEffect * effect);                       // 0x007A0C50
    int ApplyEffect(SEffectsHolder * holder, CGameEffect * effect);   // 0x007A0E30
    void Update(SEffectsHolder * holder);                             // 0x007A1500
    void RemoveAllEffectsAndDrop(SEffectsHolder * holder);            // 0x007A1570
    void RemoveAllEffectsKeep(SEffectsHolder * holder);               // 0x007A15E0
    void ApplyAllEffects(SEffectsHolder * holder);                    // 0x007A1650
    int AddEffect(SEffectsHolder * holder, CGameEffect * *effectRef); // 0x007A1920

    int ApplyEffectType1(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveEffectType1(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyInteractiveMarker(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveInteractiveMarker(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyVisualEffect(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveVisualEffect(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyAreaOfEffect(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveAreaOfEffect(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyCameraShake(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveCameraShake(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyDeathEffectHandler(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveDeathEffectHandler(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyParalyze(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveParalyze(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyMovementRate(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveMovementRate(SEffectsHolder * holder, CGameEffect * effect);
    int ApplyAlpha(SEffectsHolder * holder, CGameEffect * effect);
    int RemoveAlpha(SEffectsHolder * holder, CGameEffect * effect);

    static bool s_staticsInitialized; // 0x00C389D4
    Handler *applyHandlers;           // +0x0
    Handler *removeHandlers;          // +0x4
};

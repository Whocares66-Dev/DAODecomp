#pragma once
// EffectsManager: two handler tables, indexed by effect type (structs.csv: sizeof 0x8).
// The handlers are members (holder, effect), stored in the tables by InitHandlerTables (0x007A1820);
// RemoveAlpha 0x0079FA30 keeps ecx (this) live and returns with ret 8.
class SEffectsHolder;
class CGameEffect;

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

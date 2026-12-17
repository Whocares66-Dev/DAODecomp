#pragma once
#include "EffectsHolder.h"
#include "CGameEffect.h"
namespace Math
{
class Vector4f;
}

class CScriptEvent;
class AnimBase;
class VisualEffectParams;
class ObjectTimer;
class SEffectsHolder : public EffectsHolder
{
  public:
    virtual void UpdateEffects();                            // new slot 4, matched, 0x007A1800
    virtual void ApplyAllEffects(unsigned char sendNotifications);// new slot 5, matched, 0x007A17D0
    virtual void RemoveAllEffects();                         // new slot 6, matched, 0x007A1710
    virtual void QueueEffectAnimation(CGameEffect *effect); /* new slot 7, not yet matched, named after
                                                                CCObject::QueueEffectAnimation */
    virtual unsigned int Get() = 0;
    virtual unsigned int GetObjectType() = 0;
    virtual void RunEffectEventScript(CScriptEvent *event) = 0; // slot 10
    virtual ObjectTimer *GetObjectTimer() = 0;
    virtual void PlayAnimation(unsigned int animId); /* new slot 12, not yet matched, named
                                                        after CCObject::PlayAnimation */
    virtual void MarkEffectsDirty();                 /* new slot 13, not yet matched, named after
                                                        CCCreature::MarkEffectsDirty */
    virtual void SEffectsHolder_SetControllerInteractionCount(unsigned char count); // new slot 14
    virtual int CreateVisualForEffect(CGameEffect *effect); /* new slot 15, not yet matched, named
                                                        after CCArea::CreateVisualForEffect */
    virtual int CreateVisual(VisualEffectParams *params, int id, int mode, const Math::Vector4f *position,
                             const Math::Vector4f *direction); // new slot 16, matched, 0x00689AA0
    virtual void RemoveVfx(int handle, bool immediate);    /* new slot 17, not yet matched, named
                                                              after CCObject::RemoveVfx */
    virtual void ApplyCameraShake(CGameEffect *effect);    /* new slot 18, not yet matched, named after
                                                       CCObject::ApplyCameraShake */
    virtual void SetAnimationPaused(unsigned char paused); /* new slot 19, not yet matched, named after
                                                              CCObject::SetAnimationPaused */
    virtual void ApplyDeathEffect();                       // new slot 20, matched, 0x007A1A40
    virtual void RemoveDeathEffects();                     // new slot 21, matched, 0x007A0D30
    virtual void SetMovementSpeedMultiplier(float value);  /* new slot 22, not yet matched, named after
                                                              CCCreature::SetMovementSpeedMultiplier */
    virtual void SetFadeScale(float value);                /* new slot 23, not yet matched, named
                                                              after CCObject::SetFadeScale */
    virtual AnimBase *GetAnimation();                      /* new slot 24, not yet matched, named after
                                                              CCObject::GetAnimation */
    virtual int GetModelLodLevel()
    {
        return -1;
    } /* new slot 25, not yet matched, named after
CCObject::GetModelLodLevel */
    virtual bool IsNotDeathblowing(); /* new slot 26, matched in CCArea.cpp (0x005C5E80), named after
                                         CCObject::IsNotDeathblowing */
    virtual bool IsActive();          /* new slot 27, matched, named after CCObject::IsActive */
    virtual void SEffectsHolder_OnSyncEffectApplied(
        CGameEffect *effect);                                             /* new slot 28, not yet matched, named after
                                                                             CCCreature::SEffectsHolder_OnSyncEffectApplied */
    virtual void SEffectsHolder_OnSyncEffectRemoved(CGameEffect *effect); /* new slot 29, not yet matched, named after
                                                                      CCCreature::SEffectsHolder_OnSyncEffectRemoved */
    virtual void SEffectsHolder_OnDeath();                                /* new slot 30, not yet matched, named after
                                                                             CCCreature::SEffectsHolder_OnDeath */
    virtual void SEffectsHolder_OnRevive();                               /* new slot 31, not yet matched, named after
                                                                             CCCreature::SEffectsHolder_OnRevive */
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value);        /* new slot 32, not yet matched, named after
                                                                             CCCreature::SEffectsHolder_SetAbilityUpkeepCost */
    virtual void ReadFromSave(CResGFF *resGff, unsigned int *parentStruct,
                              Gff4::BlockRef *blockRef); // new slot 33, matched, 0x0079F220
    virtual ~SEffectsHolder()
    {
    }

    void WriteToSave(Gff4::BlockRef *saveStruct);
    SEffectsHolder();
    SEffectsHolder(const SEffectsHolder &source)
    {
        notify = source.notify;
        immediate = source.immediate;
    }
    bool HasTopDeathEffect(bool requireFlag3);
    bool HasEffectOfType(int type);
    void StartHeldVisualEffect(int effectId);
    void StopAllEffectVisuals();
    void StopEffectVisualsMatching(EffectMatcherVector *filter);
    void RemoveAllEffectsAndDropQuiet();
    void RemoveEffectById(int effectId);
    int AddEffect(CGameEffect *effect);
    bool IsHolderCreator(CGameEffect *effect);                                       // 0x0079F4F0 (thiscall on the
                                                                                     // SEffectsHolder subobject)
    int SyncPartner(CGameEffect *effect);                                            // 0x0079F510
    void GetVisualParams(CGameEffect *effect, VisualEffectParams *params, int *out); // 0x0079F540 (this unread)
};

// Candidate for 0x006A3C50 CCCreature::StartRootMotionLunge.

#include <xmmintrin.h>
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)

class AnimBase;

// Derived interface slots from SEffectsHolder.h; its bundled base declarations
// conflict with the verified EffectsHolder.h included above.
class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();  // new slot 4, matched, 0x007A1800
    virtual void ApplyAllEffects(unsigned char param_1);  // new slot 5, matched, 0x007A17D0
    virtual void RemoveAllEffects();  // new slot 6, matched, 0x007A1710
    virtual void QueueEffectAnimation(CGameEffect* param_2);  /* new slot 7, not yet matched, named after CCObject::QueueEffectAnimation */
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int animId);  /* new slot 12, not yet matched, named after CCObject::PlayAnimation */
    virtual void MarkEffectsDirty();  /* new slot 13, not yet matched, named after CCCreature::MarkEffectsDirty */
    virtual /*?*/ void SetControllerInteractionCount(/* signature not read: see the disassembly */);  /* new slot 14, not yet matched, named after CCCreature::SetControllerInteractionCount */
    virtual int CreateVisualForEffect(void* effect);  /* new slot 15, not yet matched, named after CCArea::CreateVisualForEffect */
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);  // new slot 16, matched, 0x00689AA0
    virtual void RemoveVfx(int handle, int immediate);  /* new slot 17, not yet matched, named after CCObject::RemoveVfx */
    virtual void ApplyCameraShake(void* effect);  /* new slot 18, not yet matched, named after CCObject::ApplyCameraShake */
    virtual void SetAnimationPaused(unsigned char paused);  /* new slot 19, not yet matched, named after CCObject::SetAnimationPaused */
    virtual void ApplyDeathEffect();  // new slot 20, matched, 0x007A1A40
    virtual void RemoveDeathEffects();  // new slot 21, matched, 0x007A0D30
    virtual void SetMovementSpeedMultiplier(float value);  /* new slot 22, not yet matched, named after CCCreature::SetMovementSpeedMultiplier */
    virtual void SetFadeScale(float value);  /* new slot 23, not yet matched, named after CCObject::SetFadeScale */
    virtual int GetAnimation();  /* new slot 24, not yet matched, named after CCObject::GetAnimation */
};

class AnimBase {
public:
    int pad0[0xD0 / 4];
    __m128 rootMotionTargetPosition;  // 0xD0
    int unkE0;                        // 0xE0
    int unkE4;                        // 0xE4
    unsigned char unkE8;              // 0xE8
    unsigned char unkE9;              // 0xE9
    unsigned char unkEA;              // 0xEA
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;   // 0x070
    void StartRootMotionLunge(__m128* pos);
};

// FUNCTION: 0x006A3C50
void CCCreature::StartRootMotionLunge(__m128* pos)
{
    if ((effects.GetEffectsFlags() & 1) == 0)
    {
        AnimBase* anim = reinterpret_cast<AnimBase*>(effects.GetAnimation());
        if (anim != 0)
        {
            anim->unkE8 = 0;
            anim->unkE9 = 0;
            anim->unkEA = 1;
            anim->rootMotionTargetPosition = *pos;
            anim->unkE8 = 1;
            anim->unkE4 = 0x1f4;
        }
    }
}

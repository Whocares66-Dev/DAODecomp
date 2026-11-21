// Updates projectile fade and marks it for removal when cessation finishes.

struct AnimBase {
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float opacity, bool immediate);
};

struct CGameEffect;
class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
};

class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char param_1);
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation(CGameEffect *param_2);
    virtual unsigned int Get() = 0;
    virtual unsigned char GetObjectType() = 0;
    virtual void RunEventScript(int event_id) = 0;
    virtual void * GetObjectTimer() = 0;
    virtual void PlayAnimation(unsigned int animId);
    virtual void MarkEffectsDirty();
    virtual void SetControllerInteractionCount();
    virtual int CreateVisualForEffect(void*effect);
    virtual int __stdcall CreateVisual(int a0, int a1, int a2, int a3, int a4);
    virtual void RemoveVfx(int handle, int immediate);
    virtual void ApplyCameraShake(void*effect);
    virtual void SetAnimationPaused();
    virtual void ApplyDeathEffect();
    virtual void RemoveDeathEffects();
    virtual void SetMovementSpeedMultiplier(float value);
    virtual void SetFadeScale(float value);
    virtual AnimBase* GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual unsigned char IsActive();
    virtual void SEffectsHolder_OnSyncEffectApplied(void*effect);
    virtual void SEffectsHolder_OnSyncEffectRemoved(void*effect);
    virtual void SEffectsHolder_OnDeath();
    virtual void SEffectsHolder_OnRevive();
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value);
    virtual void ReadFromSave(void*a, void*b, void*c);
};

#include "TwoDimArrayCache.h"

class ProjectileCache : public TwoDimArrayCache {
public:
    class ProjectileEntry : public TwoDimArrayCache::Entry {
    public:
        int padC[(0x38 - 0x0C)/4];
        bool staticCollisions, dynamicCollisions, simulation, alphaFade;
    };
    __forceinline ProjectileEntry* GetProjectile(unsigned int key) { return static_cast<ProjectileEntry*>(GetEntry(key)); }
    virtual ProjectileEntry* CreateEntry();
};
extern ProjectileCache g_projectileCache;

#include "CGameObject.h"
namespace SmartData { class SmartObject { public: virtual void* GetClassInfo(); int pad0[21]; }; }
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual AnimBase* GetAnimation();
    int pad0[(0x440 - 0x74)/4];
};
class CProjectile : public CCObject {
public:
    int pad440;
    int life;
    char pad2[0x478 - 0x448];
    float ceasingSeconds;
    float cessationLength;
    char pad3[0x4a4 - 0x480];
    int projectileRow;

    void UpdateCessation(float dt);
};

// FUNCTION: 0x007E6CB0
void CProjectile::UpdateCessation(float dt)
{
    ceasingSeconds = dt + ceasingSeconds;
    ProjectileCache::ProjectileEntry* entry = g_projectileCache.GetProjectile(projectileRow);
    if (entry->alphaFade) {
        if (cessationLength - ceasingSeconds <= 0.75) {
            float shown;
            if (ceasingSeconds < cessationLength) {
                shown = ceasingSeconds;
            } else {
                shown = cessationLength;
            }
            float diff = cessationLength - shown;
            float frac = diff / cessationLength;
            AnimBase* anim = GetAnimation();
            anim->SetOpacity(frac, false);
        }
    }
    if (ceasingSeconds >= cessationLength) {
        life = 2;
    }
}

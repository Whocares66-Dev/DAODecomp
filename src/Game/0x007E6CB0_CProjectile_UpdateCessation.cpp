// Updates projectile fade and marks it for removal when cessation finishes.

// These independently verified headers contain incompatible auxiliary declarations.
// Keep their declaration sets separate in this translation unit.
#define _interlockedbittestandset win_interlockedbittestandset
#define _interlockedbittestandreset win_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define _SECURE_SCL 0
#include <string>
#include <intrin.h>
#include "Gff4/TypeWord.h"
namespace EffectDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
namespace ServerEffectDeclarations {
#include "SEffectsHolder.h"
}
namespace ProjectileEntryDeclarations {
#include "ProjectileCache/ProjectileEntry.h"
}
#define TwoDimArrayCache ProjectileCacheBase
#include "ProjectileCache.h"
#undef TwoDimArrayCache
#include "TwoDimArrayCache.h"
typedef ServerEffectDeclarations::SEffectsHolder SEffectsHolder;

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
extern ProjectileCache g_projectileCache;
__forceinline ProjectileCache::ProjectileEntry* GetProjectile(ProjectileCache* cache, unsigned int key)
{
    return static_cast<ProjectileCache::ProjectileEntry*>(reinterpret_cast<TwoDimArrayCache*>(cache)->GetEntry(key));
}

#include "CGameObject.h"
namespace SmartData { class SmartObject { public: virtual void* GetClassInfo(); int pad0[21]; }; }
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual int GetAnimation();
    int pad0[(0x440 - 0x78)/4];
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
    ProjectileCache::ProjectileEntry* entry = GetProjectile(&g_projectileCache, projectileRow);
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
            AnimBase* anim = reinterpret_cast<AnimBase*>(GetAnimation());
            anim->SetOpacity(frac, false);
        }
    }
    if (ceasingSeconds >= cessationLength) {
        life = 2;
    }
}

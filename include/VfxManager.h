#pragma once
#include "CCVisualEffectPool.h"
#include "Math/Vector4f.h"
#include "VisualEffectParams.h"
#include "ECBase/ECDynArray.h"
#include <vector>

class VfxManager {
public:
    VfxManager();  // 0x0079E790
    static VfxManager* Get();  // 0x0079E820
    CCVisualEffect* Find(unsigned int id);  // 0x0079D780
    void Remove(unsigned int id, bool flag);  // 0x0079EAE0
    int Place(VisualEffectParams* params, int id, int mode, const Math::Vector4f* pos, const Math::Vector4f* dir, int arg);  // 0x0079EDC0
    void DestroyAllEffects();  // 0x0079E0B0
    void CollectEffectsOfObject(unsigned int objectId, ECBase::ECDynArray<CCVisualEffect*>* outVector);  // 0x0079E4C0
    void FinishPlacement(void** effectHolder, unsigned int ownerId, bool loaded, void* crustTarget);  // 0x0079D9F0
    void LoadAndPlace(void** effectHolder, VisualEffectParams* descriptor, void* crustTarget, float size);  // 0x0079DB90
    void ReleaseListedEffects();  // 0x0079E460
    void RemoveEffectsOfObject(unsigned int objectId, bool flag);  // 0x0079EC20
    void Update(float dt, bool forceWhilePaused);  // 0x0079EE20

    CCVisualEffectPool pool;  // +0x00
    std::vector<unsigned int> list44;  // +0x44
    std::vector<unsigned int> pendingLoads;  // +0x54
    ECBase::ECDynArray<unsigned int> kept;  // +0x64
    unsigned int keptCap;  // +0x74
    bool flag78;  // +0x78
};

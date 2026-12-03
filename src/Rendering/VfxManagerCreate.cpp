#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "CCVisualEffect.h"
#include "VfxManager.h"
#include "LoadVFXTask.h"
#include "CClientExoApp.h"
#include "VisualEffectCache.h"
#include "Graphics/IBaseObject.h"
#include "Multithreading/ThreadManager.h"
#include "Resources.h"

extern VisualEffectCache g_visualEffectCache;

static __forceinline unsigned int EffectKey(const VisualEffectParams &params)
{
    return params.f0;
}

// Separate from VfxManager.cpp so template/inline boundaries match the exe's
// register coloring in CreateEffect (0x0079E8A0).
// FUNCTION: 0x0079E8A0
CCVisualEffect *VfxManager::CreateEffect(VisualEffectParams *descriptor, int heldMode, const Math::Vector4f *position,
                                         const Math::Vector4f *orientation, int crustTarget)
{
    VfxManager *volatile manager = this;
    CCVisualEffect *allocated = static_cast<CCVisualEffectPool *>(&pool)->NewEffect();
    CCVisualEffect *result = allocated;
    if (!allocated)
        return result;
    CCVisualEffect &effect = *allocated;
    list44.push_back(result);
    if (position)
        effect.SetPosition(position);
    if (orientation)
        effect.SetOrientation(&orientation->v);

    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(EffectKey(*descriptor)));
    const unsigned char usesModel = entry->crustEffect;
    Graphics::IBaseObject *target = reinterpret_cast<Graphics::IBaseObject *>(crustTarget);
    float scale = 0.0f;
    CCObject *owner = g_clientExoApp->GetObjectById(descriptor->owner);
    if (owner)
    {
        if (usesModel && !target)
            target = static_cast<Graphics::IBaseObject *>(owner->GetModelObject());
        scale = owner->PersonalSpace();
    }
    if (!crustTarget)
    {
        unsigned ownerId = descriptor->owner;
        effect.owner = ownerId;
    }
    if (target)
        effect.crustTarget = target->slot15();
    const bool hasTarget = target != 0;
    const bool inModeNine = g_clientExoApp->GetGameMode() == 9;
    bool allowQueue = !(hasTarget || inModeNine);
    int placement = heldMode == 1 ? 1 : 2;
    effect.placement = placement;
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && allowQueue && heldMode != 2)
    {
        unsigned id = effect.CGameObject_data.Get();
        VfxManager *receiver = manager;
        crustTarget = static_cast<int>(id);
        _ReadWriteBarrier();
        receiver->pendingLoads.push_back(reinterpret_cast<const unsigned &>(crustTarget));
        g_visualEffectCache.AddReference(descriptor->f0);
        LoadVFXTask *waiter = new LoadVFXTask(reinterpret_cast<unsigned>(allocated),
                                              reinterpret_cast<const VFXParams *>(descriptor), scale);
        Multithreading::ThreadManager::Get()->QueueTask(waiter, 0);
        return allocated;
    }
    manager->LoadAndPlace(reinterpret_cast<void **>(&result), descriptor, target, scale);
    return result;
}

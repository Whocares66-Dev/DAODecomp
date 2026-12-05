// The original translation unit of the object 0x0079D410..0x0079F110 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECBase/ECDynArray.h"
#include "VfxManager.h"
#include "CameraRig.h"
#include "CClientExoApp.h"
#include "FinalizeVFXTask.h"
#include "VisualEffectCache.h"
#include "CCObject.h"
#include "CCArea.h"
#include "AnimBase.h"
#include "Animation/AnimationManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"
#include <string.h>
#pragma hdrstop

// The event array inlines its destructor down to the stock vector's out-of-line
// _Tidy.

// The temporary effect lists use the same destructor shape and call At out of
// line.

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

extern VisualEffectCache g_visualEffectCache;

extern Eclipse::IGraphicsInternal *g_graphics;

extern "C" unsigned long __stdcall GetTickCount();

static __forceinline unsigned int EffectOwner(CCVisualEffect *effect)
{
    return effect->owner;
}

static __forceinline unsigned int EffectCrustTarget(CCVisualEffect *effect)
{
    return effect->crustTarget;
}

static __forceinline unsigned char EffectCrustBound(CCVisualEffect *effect)
{
    return effect->crustBound;
}

static __forceinline int EffectPhase(const CCVisualEffect *effect)
{
    int phase;
    memcpy(&phase, &effect->phase, sizeof(phase));
    return phase;
}

#include <CCVisualEffectPool.h>
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"

template __declspec(noinline) void std::vector<CCVisualEffect *>::resize(size_type n);

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "CCVisualEffect.h"
#include "LoadVFXTask.h"
#include "Graphics/IBaseObject.h"
#include "Resources.h"

static __forceinline unsigned int EffectKey(const VisualEffectParams &params)
{
    return params.f0;
}

#include "TwoDimArrayCache.h"

// FUNCTION: 0x0079D410
bool VfxManager::AddEffectToScene(void *effect, void *ownerInterface)
{
    void *scene = g_graphics->GetCurrentScene();
    if (ownerInterface != 0)
    {
        scene =
            static_cast<GraphicsStructures::Object *>(static_cast<Graphics::IBaseObject *>(ownerInterface))->GetScene();
    }
    else
    {
        unsigned int ownerId = EffectOwner(static_cast<CCVisualEffect *>(effect));
        if (ownerId != static_cast<unsigned int>(-1))
        {
            CGameObject *owner = g_clientExoApp->GetGameObjectById(ownerId);
            if (owner != 0)
            {
                if (owner->AsObject() != 0)
                {
                    CCObject *object = owner->AsObject();
                    // This slot returns the same object on both calls.
                    __assume(object != 0);
                    AnimBase *animation = static_cast<SEffectsHolder &>(*object).GetAnimation();
                    if (animation != 0)
                    {
                        scene = animation->GetSceneInstance();
                    }
                }
                else if (owner->AsArea() != 0)
                {
                    scene = reinterpret_cast<CCArea *>(owner->AsArea())->scene;
                }
            }
        }
    }
    if (scene != 0)
    {
        static_cast<CCObject *>(effect)->AddToScene(scene);
        return true;
    }
    return false;
}

// FUNCTION: 0x0079D4D0
void VfxManager::StartCameraShake(int durationMs, float a, float b, float c, float d)
{
    CameraRig *camera = (CameraRig *)g_clientExoApp->GetCamera();
    if (camera != 0)
    {
        camera->StartShake(a, b, c, d, (float)((double)durationMs / 1000.0));
    }
}

// FUNCTION: 0x0079D580
bool VfxManager::SyncEffectToOwner(CCVisualEffect *effect)
{
    CCVisualEffect *eff = effect;
    unsigned int ownerId = eff->owner;
    CCObject *owner = g_clientExoApp->GetObjectById(ownerId);
    if (owner == 0)
    {
        return false;
    }
    if (!owner->AsItem())
    {
        Math::Vector4f pos;
        pos.x = owner->position.x;
        pos.y = owner->position.y;
        pos.z = owner->position.z;
        eff->CCObject::SetPosition(&pos, false);
        unsigned int key = eff->row;
        VisualEffectCache::VisualEffectEntry *entry =
            static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
        if (entry->fixedOrientation == 0)
        {
            eff->SetOrientation(&owner->orientation.v);
        }
        return true;
    }
    else
    {
        Graphics::IBaseObject *model = static_cast<Graphics::IBaseObject *>(owner->GetModelObject());
        if (model == 0)
        {
            return false;
        }
        Math::Vector4f homogeneous;
        eff->CCObject::SetPosition(static_cast<Math::Vector4f *>(
                                       reinterpret_cast<Vector3 *>(&homogeneous)->FromHomogeneous(&model->GetPlace())),
                                   false);
        unsigned int key = eff->row;
        VisualEffectCache::VisualEffectEntry *entry =
            static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
        if (entry->fixedOrientation == 0)
        {
            eff->SetOrientation(&owner->orientation.v);
        }
        return true;
    }
}

// FUNCTION: 0x0079D690
bool VfxManager::AttachToOwnerModel(void *effect, unsigned int ownerId, void *ownerModel)
{
    CCObject *owner = g_clientExoApp->GetObjectById(ownerId);
    if (owner != 0)
    {
        Graphics::IBaseObject *model = static_cast<Graphics::IBaseObject *>(owner->GetModelObject());
        if (ownerModel != 0)
        {
            model = static_cast<Graphics::IBaseObject *>(ownerModel);
        }
        if (model != 0)
        {
            CCObject *effectObject = static_cast<CCObject *>(effect);
            __assume(effectObject != 0);
            AnimBase *animation = static_cast<SEffectsHolder *>(effectObject)->GetAnimation();
            Graphics::IBaseObject *effectModel = animation->modelLods->currentModel;
            if (effectModel != 0)
            {
                CCVisualEffect *fx = static_cast<CCVisualEffect *>(effect);
                unsigned int row = fx->row;
                VisualEffectCache::VisualEffectEntry *entry =
                    static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(row));
                unsigned char crustEffect = entry->crustEffect;
                bool ready = effectModel->slot32();
                if (crustEffect != 0 && ready)
                {
                    bool result = model->AttachEffectObject(effectModel);
                    fx->crustBound = 1;
                    return result;
                }
                model->BindEmittersToPhysics(effectModel);
                effectModel->SetPlaceTeleport(&model->GetPlace());
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0079D780
CCVisualEffect *VfxManager::Find(unsigned int id)
{
    CCVisualEffect *result = 0;
    unsigned i = 0;
    for (;;)
    {
        if (i >= list44.InlineSize())
            break;
        if ((*list44.GetOrDefault(i))->CGameObject_data.Get() == id)
        {
            result = *list44.GetOrDefault(i);
            break;
        }
        ++i;
    }
    return result;
}

// FUNCTION: 0x0079D810
void VfxManager::StartHeldEffect(unsigned int handle)
{
    CCVisualEffect *effect = Find(handle);
    if (effect != 0)
    {
        if (effect->placement == 3)
        {
            if (effect->phase == 0)
            {
                effect->AdvancePhase();
                return;
            }
        }
        else
        {
            effect->placement = 2;
        }
    }
}

// FUNCTION: 0x0079D850
bool VfxManager::DetonateEmitter(void *event)
{
    bool result = false;
    CCVisualEffect *effect = Find(static_cast<unsigned int *>(event)[5]);
    if (effect != 0)
    {
        unsigned char handled = effect->OnAnimEventDetonateEmitter(event);
        // The virtual handler returns its Boolean result in an unsigned byte.
        memcpy(&result, &handled, sizeof(result));
    }
    return result;
}

// From src/Rendering/0x0079D880_CCVisualEffectPool_Release.cpp
// FUNCTION: 0x0079D880
template <> void ChunkPool<CCVisualEffect>::Release(CCVisualEffect **effectSlot)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = records.IndexOf(*effectSlot);
    if (idx == 0xffffffff)
        return;
    if (idx >= usedCount)
        return;
    CCVisualEffect **slot = effectSlot;
    (*slot)->~CCVisualEffect();
    usedCount = usedCount - 1;
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = *slot;
    *slot = 0;
}

// From src/Rendering/0x0079D9A0_CCVisualEffectPool_ReleaseAll.cpp
// FUNCTION: 0x0079D9A0
template <> void ChunkPool<CCVisualEffect>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            CCVisualEffect **ref;
            if (i < records.Count())
            {
                ref = records.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<CCVisualEffect *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// FUNCTION: 0x0079D9F0
void VfxManager::FinishPlacement(void **effectHolder, unsigned int ownerId, bool loaded, void *crustTarget)
{
    if (*effectHolder == 0)
    {
        return;
    }
    if (loaded)
    {
        if (list44.VectorContains(*reinterpret_cast<CCVisualEffect **>(effectHolder)))
        {
            if (!AddEffectToScene(*effectHolder, crustTarget))
                goto remove;
            CCArea *area = g_clientExoApp->GetAreaById(ownerId);
            if (area == 0)
            {
                loaded &= AttachToOwnerModel(*effectHolder, ownerId, crustTarget);
                SyncEffectToOwner(static_cast<CCVisualEffect *>(*effectHolder));
            }
            if (!loaded)
                goto remove;
            if (static_cast<CCVisualEffect *>(*effectHolder)->placement != 1)
            {
                static_cast<CCVisualEffect *>(*effectHolder)->AdvancePhase();
            }
            static_cast<CCVisualEffect *>(*effectHolder)->placement = 3;
            if (area != 0)
            {
                CCVisualEffect *effect = static_cast<CCVisualEffect *>(*effectHolder);
                effect->SetPosition(&effect->position);
                effect = static_cast<CCVisualEffect *>(*effectHolder);
                effect->SetOrientation(&effect->orientation.v);
            }
        }
        if (list44.VectorContains(*reinterpret_cast<CCVisualEffect **>(effectHolder)))
        {
            return;
        }
    }
remove:
    list44.RemoveValue(*reinterpret_cast<CCVisualEffect **>(effectHolder));
    pool.Release(reinterpret_cast<CCVisualEffect **>(effectHolder));
}

// From src/Rendering/0x0079DAE0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079DAE0
template <> ChunkPool<CCVisualEffect>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int> *)this)->size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < ((std::vector<unsigned int> *)this)->size());
    }
}

// FUNCTION: 0x0079DB90
void VfxManager::LoadAndPlace(void **effectHolder, VisualEffectParams *descriptor, void *crustTarget, float size)
{
    void *crust = crustTarget;
    bool loaded = false;
    VfxManager *self = this;
    if (*effectHolder != 0)
    {
        loaded = static_cast<CCVisualEffect *>(*effectHolder)
                     ->LoadFromRow(*descriptor, static_cast<Graphics::IBaseObject *>(crust), size);
        if (loaded)
        {
            CCVisualEffect *fx = static_cast<CCVisualEffect *>(*effectHolder);
            VisualEffectCache::VisualEffectEntry *entry =
                static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(fx->row));
            ECBase::ECString name(entry->blendTreeName);
            name = name.Trim(L" \t");
            if (name.size() != 0)
            {
                static_cast<CCVisualEffect *>(*effectHolder)->GetAnimation()->AddTree(name + L".anb", 0xf);
            }
        }
    }
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        FinalizeVFXTask *task = new FinalizeVFXTask(static_cast<EffectObj *>(*effectHolder), descriptor->owner, loaded);
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
    }
    else
    {
        self->FinishPlacement(effectHolder, descriptor->owner, loaded, crust);
    }
}

// FUNCTION: 0x0079DF10
void VfxManager::DestroyEffect(CCVisualEffect *effect)
{
    CCVisualEffect *destroyed = effect;
    VfxManager *self = this;
    CCObject *owner = g_clientExoApp->GetObjectById(EffectOwner(destroyed));
    if (owner != 0)
    {
        Graphics::IBaseObject *model = static_cast<Graphics::IBaseObject *>(owner->GetModelObject());
        if (model != 0)
        {
            AnimBase *animation = static_cast<SEffectsHolder &>(*destroyed).GetAnimation();
            if (animation != 0)
            {
                Graphics::IBaseObject *effectModel = animation->modelLods->currentModel;
                if (effectModel != 0)
                {
                    if (EffectCrustBound(destroyed) == 1)
                    {
                        model->DetachEffectObject(effectModel);
                    }
                    else
                    {
                        model->UnbindEmittersFromPhysics(effectModel);
                    }
                }
            }
        }
    }

    list44.RemoveValue(effect);
    bool pending;
    {
        unsigned int key = destroyed->CGameObject_data.Get();
        pending = pendingLoads.VectorContains(key);
    }
    if (!pending)
    {
        destroyed->ResetVisualState();
        unsigned int row = destroyed->row;
        unsigned int tick = GetTickCount();
        ECBase::ECDynArray<KeptEffect> *cache = &kept;
        unsigned int oldestTick = 0xffffffff;
        unsigned int oldestIndex = 0;
        unsigned int index = 0;
        KeptEffect *begin;
        KeptEffect *end;
        cache->GetRange(&begin, &end);
        for (KeptEffect *entry = begin; entry < end; ++entry)
        {
            if (entry->second->row == row)
            {
                entry->first = tick;
                self->pool.Release(&effect);
                return;
            }
            if (entry->first < oldestTick)
            {
                oldestTick = entry->first;
                oldestIndex = index;
            }
            ++index;
        }
        if (cache->InlineSize() >= self->keptCap)
        {
            KeptEffect *entry = static_cast<KeptEffect *>(cache->At(oldestIndex));
            self->pool.Release(&entry->second);
            entry->first = tick;
            entry->second = destroyed;
            return;
        }
        KeptEffect entry;
        entry.second = destroyed;
        entry.first = tick;
        cache->push_back(entry);
    }
}

// FUNCTION: 0x0079E0B0
void VfxManager::DestroyAllEffects()
{
    if (list44.RawFirst() != 0)
    {
        unsigned count = ((int)list44.RawLast() - (int)list44.RawFirst()) >> 2;
        if (count != 0)
            do
            {
                DestroyEffect(list44[count - 1]);
                --count;
            } while (count > 0);
    }
}

// From src/Rendering/0x0079E1F0_CCVisualEffectPool_Grow.cpp
// FUNCTION: 0x0079E1F0
template <> bool ChunkPool<CCVisualEffect>::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    CCVisualEffect *p = (CCVisualEffect *)::operator new(n * sizeof(CCVisualEffect));
    if (!p)
        return false;
    chunks.push_back(p);
    unsigned int used = records.size();
    records.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        *records.GetOrDefault(used + i) = p;
    return true;
}

// From src/Rendering/0x0079E2B0_CCVisualEffectPool_Acquire.cpp
// FUNCTION: 0x0079E2B0
template <> CCVisualEffect *ChunkPool<CCVisualEffect>::Acquire()
{
    CCVisualEffect *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = *records.GetOrDefault(idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(CCVisualEffect **)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// FUNCTION: 0x0079E3A0
bool VfxManager::DestroyEffectIfFinished(void *message)
{
    unsigned int id = static_cast<unsigned int *>(message)[5];
    CCVisualEffect *effect = Find(id);
    if (effect != 0)
    {
        if (effect->AdvancePhase() == 5)
        {
            DestroyEffect(effect);
        }
    }
    return true;
}

// FUNCTION: 0x0079E3E0
bool VfxManager::StopEffect(CCVisualEffect *effect, bool immediate)
{
    if (effect != 0)
    {
        if (effect->phase != 5 && !immediate && effect->phase != 0)
        {
            if (effect->GetStopMode() == 1)
            {
                return true;
            }
            if (effect->phase == 4)
            {
                return true;
            }
            effect->StopPhaseAnimation(500);
            effect->StopPhaseAnimation(0x1f6);
            effect->FadeOutPhaseAnimation(0x1f5);
            if (effect->SetPhase(4))
            {
                return true;
            }
        }
        DestroyEffect(effect);
        return true;
    }
    return false;
}

// FUNCTION: 0x0079E460
void VfxManager::ReleaseListedEffects()
{
    KeptEffect *begin;
    KeptEffect *end;
    ECBase::ECDynArray<KeptEffect> *k = &kept;
    k->GetRange(&begin, &end);
    KeptEffect *p = begin;
    KeptEffect *e = end;
    while (p < e)
    {
        pool.Release(&p->second);
        ++p;
    }
    k->Clear(false);
}

// FUNCTION: 0x0079E4C0
void VfxManager::CollectEffectsOfObject(unsigned int objectId, ECBase::ECDynArray<CCVisualEffect *> *outVector)
{
    for (unsigned i = 0; i < list44.InlineSize(); ++i)
    {
        if (EffectOwner(list44[i]) == objectId || EffectCrustTarget(list44[i]) == objectId)
            outVector->push_back(list44[i]);
    }
}

// FUNCTION: 0x0079E580
void VfxManager::MoveAttachedEffects(GraphicsStructures::Object *fromObject, GraphicsStructures::Object *toObject)
{
    unsigned i = 0;
    ECBase::ECDynArray<CCVisualEffect *> list(0);
    CollectEffectsOfObject(fromObject->slot15(), &list);
    for (; i < list.InlineSize(); ++i)
    {
        if (EffectCrustBound(list[i]) == 1)
        {
            AnimBase *anim = list[i]->GetAnimation();
            if (anim != 0)
            {
                Graphics::IBaseObject *model = anim->modelLods->currentModel;
                if (model != 0)
                {
                    GraphicsStructures::CrustHookMap *crust = model->GetCrustMap();
                    if (crust != 0 && crust->followedObject == fromObject)
                    {
                        fromObject->DetachEffectObject(model);
                        toObject->AttachEffectObject(model);
                    }
                }
            }
        }
    }
}

// From src/Rendering/0x0079E6A0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079E6A0
template <> ChunkPool<CCVisualEffect>::ChunkPool(unsigned int n) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (n > 0)
        Grow(n);
}

// From src/Rendering/0x0079E730_CCVisualEffectPool_NewEffect.cpp
// FUNCTION: 0x0079E730
CCVisualEffect *CCVisualEffectPool::NewEffect()
{
    CCVisualEffect *e = Acquire();
    if (e)
        new (e) CCVisualEffect(-1);
    return e;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x0079E790
VfxManager::VfxManager() : pool(0x14), list44(0), pendingLoads(0), kept(0)
{
    flag78 = false;
    keptCap = 0x10;
    kept.Reserve(0x10);
}

// FUNCTION: 0x0079E820
VfxManager *VfxManager::Get()
{
    static VfxManager *s_instance;
    if (s_instance == 0)
    {
        s_instance = new VfxManager();
    }
    return s_instance;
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

// FUNCTION: 0x0079EAA0
bool VfxManager::HandleAnimationEvent(void *event)
{
    bool handled = false;
    switch (*(int *)event)
    {
    case 8:
        handled = OnAnimationEvent8(event);
        break;
    case 0xd:
        handled = DestroyEffectIfFinished(event);
        break;
    case 0x10:
        handled = DetonateEmitter(event);
        break;
    }
    return handled;
}

// FUNCTION: 0x0079EAE0
void VfxManager::Remove(unsigned int id, bool flag)
{
    CCVisualEffect *effect = Find(id);
    StopEffect(effect, flag);
}

// FUNCTION: 0x0079EB00
void VfxManager::DispatchAnimationEvents()
{
    struct EventBuffer
    {
        ECBase::ECDynArray<AnimationEvent *> events;
        __forceinline EventBuffer() : events(0)
        {
        }
    } buffer;
    ECBase::ECDynArray<AnimationEvent *> &events = buffer.events;
    unsigned int n = list44.InlineSize();
    if (n != 0)
    {
        do
        {
            --n;
            CCVisualEffect *effect = *list44.GetOrDefault(n);
            if (effect->active == 1)
            {
                Animation::AnimationManager *manager = Animation::AnimationManager::Get();
                manager->TakeEventsFor(effect->CGameObject_data.Get(), events, reinterpret_cast<void *>(1));
                unsigned int count = events.InlineSize();
                unsigned int j = 0;
                if (count > 0)
                {
                    do
                    {
                        AnimationEvent **event = events.RawFirst() && j < events.InlineSize()
                                                     ? events.RawFirst() + j
                                                     : &ECBase::ECDynArray<AnimationEvent *>::s_default;
                        HandleAnimationEvent(*event);
                        ++j;
                    } while (j < count);
                }
                events.DeleteAll(false);
            }
        } while (n > 0);
    }
}

// FUNCTION: 0x0079EC20
void VfxManager::RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully)
{
    if (list44.RawFirst() != 0)
    {
        unsigned int n = ((int)list44.RawLast() - (int)list44.RawFirst()) >> 2;
        if (n != 0)
            do
            {
                n--;
                CCVisualEffect *effect = list44[n];
                if (EffectOwner(effect) == objectId || EffectCrustTarget(effect) == objectId)
                {
                    if (stopGracefully)
                    {
                        Remove(effect->CGameObject_data.Get(), false);
                    }
                    else
                    {
                        DestroyEffect(effect);
                    }
                }
            } while (n > 0);
    }
}

// FUNCTION: 0x0079ECA0
void __stdcall VfxManager::ApplyRemoteMaterial(unsigned int effectHandle)
{
    CCVisualEffect *effect = Get()->Find(effectHandle);
    if (effect != 0 && EffectCrustBound(effect))
    {
        CCObject *owner = g_clientExoApp->GetObjectById(EffectOwner(effect));
        if (owner != 0)
        {
            Graphics::IBaseObject *model = static_cast<Graphics::IBaseObject *>(effect->GetModelObject());
            Graphics::IBaseObject *ownerModel = static_cast<Graphics::IBaseObject *>(owner->GetModelObject());
            if (ownerModel != 0 && model != 0)
            {
                ownerModel->OnObjectAttached(model);
            }
        }
    }
}

// FUNCTION: 0x0079ED10
int LoadVFXTask::Execute(float unused)
{
    VfxManager::Get()->LoadAndPlace((void **)&data.handle, reinterpret_cast<VisualEffectParams *>(&data.a), 0, data.s);
    delete this;
    return 3;
}

// From src/Rendering/0x0079ED50_FinalizeVFXTask_Execute.cpp
// FUNCTION: 0x0079ED50
int FinalizeVFXTask::Execute(float unused)
{
    void *local = (void *)this->holder->attr.Get();
    VfxManager::Get()->pendingLoads.RemoveValue((unsigned int)local);
    static_cast<TwoDimArrayCache *>(&g_visualEffectCache)->ReleaseReference(this->holder->cacheKey);
    VfxManager::Get()->FinishPlacement((void **)&this->holder, this->ownerId, this->loaded, (void *)0);
    delete this;
    return 3;
}

FinalizeVFXTask *CreateFinalizeVFXTaskForVtable()
{
    return new FinalizeVFXTask;
}

// FUNCTION: 0x0079EDC0
int VfxManager::Place(VisualEffectParams *params, int id, int mode, const Math::Vector4f *pos,
                      const Math::Vector4f *dir, int arg)
{
    if (Find(id) != 0)
    {
        return id;
    }
    CCVisualEffect *effect = CreateEffect(params, mode, pos, dir, arg);
    if (effect != 0)
    {
        return effect->CGameObject_data.Get();
    }
    return -1;
}

// FUNCTION: 0x0079EE20
void VfxManager::Update(float dt, bool forceWhilePaused)
{
    unsigned int index = 0;
    int paused = g_clientExoApp->pausedFlag.Get();
    unsigned char animate = 1;
    for (; index < list44.InlineSize(); ++index)
    {
        CCVisualEffect *effect = list44[index];
        if (effect != 0 && EffectPhase(effect) != 0)
        {
            if (paused != 0 && !forceWhilePaused)
            {
                unsigned int row = effect->row;
                animate = static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(row))
                              ->pauseAnimate;
            }
            if (animate || forceWhilePaused)
            {
                effect->AIUpdate(dt);
                CGameObject *owner = g_clientExoApp->GetGameObjectById(EffectOwner(effect));
                if (owner != 0)
                {
                    CCObject *isObject = owner->AsObject();
                    int isArea = owner->AsArea();
                    if (isObject != 0 && isArea == 0)
                    {
                        SyncEffectToOwner(effect);
                    }
                }
            }
        }
    }
    DispatchAnimationEvents();
}

// FUNCTION: 0x0079EF50
void VfxManager::DuplicateAttachedEffects(GraphicsStructures::Object *fromObject, GraphicsStructures::Object *toObject,
                                          int ownerId, ECBase::ECDynArray<int> *idFilter)
{
    ECBase::ECDynArray<CCVisualEffect *> effects(0);
    CollectEffectsOfObject(fromObject->slot15(), &effects);
    int newOwner = ownerId;
    unsigned int index = 0;
    for (;;)
    {
        if (index >= effects.InlineSize())
        {
            return;
        }
        if (idFilter == 0 || (ownerId = (*effects.GetOrDefault(index))->row, idFilter->VectorContains(ownerId)))
        {
            if (EffectCrustBound(*effects.GetOrDefault(index)) == 1)
            {
                CCObject *object = *effects.GetOrDefault(index);
                __assume(object != 0);
                AnimBase *animation = static_cast<SEffectsHolder *>(object)->GetAnimation();
                if (animation != 0)
                {
                    Graphics::IBaseObject *model = animation->modelLods->currentModel;
                    if (model != 0)
                    {
                        GraphicsStructures::CrustHookMap *crust = model->GetCrustMap();
                        if (crust != 0 && crust->followedObject == fromObject)
                        {
                            struct ScopedParams
                            {
                                VisualEffectParams value;
                                __forceinline ScopedParams()
                                {
                                    value.f0 = 0;
                                    value.owner = -1;
                                    value.scale = 1.0f;
                                    value.tint = 0;
                                }
                                __forceinline ~ScopedParams()
                                {
                                    value.ReleaseTint();
                                }
                            } params;
                            CCVisualEffect *effect = *static_cast<CCVisualEffect **>(effects.At(index));
                            params.value.f0 = effect->row;
                            params.value.owner = newOwner;
                            Graphics::IBaseObject *target = toObject;
                            VfxManager::Get()->Place(&params.value, -1, 2, 0, 0, reinterpret_cast<int>(target));
                        }
                    }
                }
            }
        }
        ++index;
    }
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
__declspec(noinline) bool VfxManager::OnAnimationEvent8(void *)
{
    return false;
}

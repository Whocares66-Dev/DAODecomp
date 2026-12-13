// The original translation unit of the object 0x0079D410..0x0079F110 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "VfxManager.h"
#include "CameraRig.h"
#include "CClientExoApp.h"
#include "FinalizeVFXTask.h"
#include "VisualEffectCache.h"
#include "CCArea.h"
#include "Animation/AnimationManager.h"
#include "AnimationEvent.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Multithreading/ThreadManager.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "LoadVFXTask.h"

// DispatchAnimationEvents calls the 269-byte specialization in CCObject.cpp
// (0x0079EBF5 calls 0x00699560). The primary template emits a different body.
extern template void ECBase::ECDynArray<AnimationEvent *>::DeleteAll(bool);

// The temporary effect lists use the same destructor shape and call At out of
// line.

extern VisualEffectCache g_visualEffectCache;

extern Eclipse::IGraphicsInternal *g_graphics;

extern "C" unsigned long __stdcall GetTickCount();

static inline unsigned int EffectOwner(CCVisualEffect *effect)
{
    return effect->owner;
}

static inline VisualEffectCache::VisualEffectEntry *EffectEntry(unsigned int row)
{
    return static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(row));
}

template __declspec(noinline) void std::vector<CCVisualEffect *>::resize(size_type n);

// FUNCTION: 0x0079D360
LoadVFXTask::LoadVFXTask(CCVisualEffect *handle, const VisualEffectParams *params, float scale)
    : Multithreading::Task(5)
{
    data.handle = handle;
    data.params = *params;
    data.s = scale;
}

// The original destructor omits the vftable store; keep constructor emission
// above.
class __declspec(novtable) LoadVFXTask;
// FUNCTION: 0x0079D3C0
LoadVFXTask::~LoadVFXTask()
{
}

// FUNCTION: 0x0079D410
bool VfxManager::AddEffectToScene(void *effect, Graphics::IBaseObject *ownerInterface)
{
    CCVisualEffect *fx = static_cast<CCVisualEffect *>(effect);
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    if (ownerInterface != 0)
    {
        scene = static_cast<GraphicsStructures::Object *>(ownerInterface)->GetScene();
    }
    else
    {
        unsigned int ownerId = fx->owner;
        if (ownerId != UINT_MAX)
        {
            CGameObject *owner = g_clientExoApp->GetGameObjectById(ownerId);
            if (owner != 0)
            {
                if (owner->AsObject() != 0)
                {
                    CCObject *object = owner->AsObject();
                    AnimBase *animation = object->GetAnimation();
                    if (animation != 0)
                    {
                        scene = animation->GetSceneInstance();
                    }
                }
                else if (owner->AsArea() != 0)
                {
                    scene = owner->AsArea()->scene;
                }
            }
        }
    }
    if (scene != 0)
    {
        fx->AddToScene(scene);
        return true;
    }
    return false;
}

// FUNCTION: 0x0079D4D0
void VfxManager::StartCameraShake(int durationMs, float a, float b, float c, float d)
{
    CameraRig *camera = g_clientExoApp->GetCamera();
    if (camera != 0)
    {
        camera->StartShake(a, b, c, d, (float)(durationMs / 1000.0));
    }
}

// FUNCTION: 0x0079D530 ECBase::ECDynArray<VfxManager::KeptEffect>::At

// FUNCTION: 0x0079D580
bool VfxManager::SyncEffectToOwner(CCVisualEffect *effect)
{

    const unsigned int ownerId = effect->owner;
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
        effect->CCObject::SetPosition(&pos, false);

        VisualEffectCache::VisualEffectEntry *entry = EffectEntry(effect->row);
        if (entry->fixedOrientation == 0)
        {
            effect->SetOrientation(&owner->orientation);
        }
        return true;
    }
    else
    {
        Graphics::IBaseObject *model = owner->GetModelObject();
        if (model == 0)
        {
            return false;
        }
        Math::Vector4f homogeneous;
        effect->CCObject::SetPosition(homogeneous.FromHomogeneous(&model->GetPlace()), false);

        VisualEffectCache::VisualEffectEntry *entry = EffectEntry(effect->row);
        if (entry->fixedOrientation == 0)
        {
            effect->SetOrientation(&owner->orientation);
        }
        return true;
    }
}

// FUNCTION: 0x0079D690
bool VfxManager::AttachToOwnerModel(void *effect, unsigned int ownerId, Graphics::IBaseObject *ownerModel)
{
    CCObject *owner = g_clientExoApp->GetObjectById(ownerId);
    if (owner != 0)
    {
        Graphics::IBaseObject *model = owner->GetModelObject();
        if (ownerModel != 0)
        {
            model = ownerModel;
        }
        if (model != 0)
        {
            CCVisualEffect *effectObject = static_cast<CCVisualEffect *>(effect);
            AnimBase *animation = effectObject->GetAnimation();
            Graphics::IBaseObject *effectModel = animation->modelLods->currentModel;
            if (effectModel != 0)
            {

                VisualEffectCache::VisualEffectEntry *entry = EffectEntry(effectObject->row);
                unsigned char crustEffect = entry->crustEffect;
                bool ready = effectModel->slot32();
                if (crustEffect != 0 && ready)
                {
                    bool result = model->AttachEffectObject(effectModel);
                    effectObject->crustBound = 1;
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
        if (list44[i]->CGameObject_data.Get() == id)
        {
            result = list44[i];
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
bool VfxManager::DetonateEmitter(AnimationEvent *event)
{
    bool result = false;
    CCVisualEffect *effect = Find(event->owner);
    if (effect != 0)
    {
        unsigned char handled = effect->OnAnimEventDetonateEmitter(event);
        // The virtual handler returns its Boolean result in an unsigned byte.
        memcpy(&result, &handled, sizeof(result));
    }
    return result;
}

// From src/Rendering/0x0079D880_CCVisualEffectPool_Release.cpp
// FUNCTION: 0x0079D880 ChunkPool<CCVisualEffect>::Release

// From src/Rendering/0x0079D9A0_CCVisualEffectPool_ReleaseAll.cpp
// FUNCTION: 0x0079D9A0 ChunkPool<CCVisualEffect>::ReleaseAll

// FUNCTION: 0x0079D9F0
void VfxManager::FinishPlacement(CCVisualEffect **effectHolder, unsigned int ownerId, bool loaded,
                                 Graphics::IBaseObject *crustTarget)
{
    if (*effectHolder == 0)
    {
        return;
    }
    if (loaded)
    {
        if (list44.VectorContains(*effectHolder))
        {
            if (!AddEffectToScene(*effectHolder, crustTarget))
                goto remove;
            CCArea *area = g_clientExoApp->GetAreaById(ownerId);
            if (area == 0)
            {
                loaded &= AttachToOwnerModel(*effectHolder, ownerId, crustTarget);
                SyncEffectToOwner(*effectHolder);
            }
            if (!loaded)
                goto remove;
            if ((*effectHolder)->placement != 1)
            {
                (*effectHolder)->AdvancePhase();
            }
            (*effectHolder)->placement = 3;
            if (area != 0)
            {
                CCVisualEffect *effect = *effectHolder;
                effect->SetPosition(&effect->position);
                effect = *effectHolder;
                effect->SetOrientation(&effect->orientation);
            }
        }
        if (list44.VectorContains(*effectHolder))
        {
            return;
        }
    }
remove:
    list44.RemoveValue(*effectHolder);
    pool.Release(effectHolder);
}

// From src/Rendering/0x0079DAE0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079DAE0 ChunkPool<CCVisualEffect>::~ChunkPool

// FUNCTION: 0x0079DB90
void VfxManager::LoadAndPlace(CCVisualEffect **effectHolder, VisualEffectParams *descriptor,
                              Graphics::IBaseObject *crustTarget, float size)
{

    bool loaded = false;

    if (*effectHolder != 0)
    {
        loaded = (*effectHolder)->LoadFromRow(*descriptor, crustTarget, size);
        if (loaded)
        {
            const unsigned row = (*effectHolder)->row;
            VisualEffectCache::VisualEffectEntry *entry = EffectEntry(row);
            ECBase::ECString name(entry->blendTreeName);
            name = name.Trim(L" \t");
            if (name.size() != 0)
            {
                (*effectHolder)->GetAnimation()->AddTree(name + L".anb", 0xf);
            }
        }
    }
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        FinalizeVFXTask *task = new FinalizeVFXTask(*effectHolder, descriptor->owner, loaded);
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
    }
    else
    {
        FinishPlacement(effectHolder, descriptor->owner, loaded, crustTarget);
    }
}

// FUNCTION: 0x0079DE70 ECBase::ECDynArray<VfxManager::KeptEffect>::Reserve

// FUNCTION: 0x0079DEA0 ECBase::ECDynArray<VfxManager::KeptEffect>::ECDynArray<VfxManager::KeptEffect>

// FUNCTION: 0x0079DF10
void VfxManager::DestroyEffect(CCVisualEffect *effect)
{
    CCVisualEffect *destroyed = effect;

    CCObject *owner = g_clientExoApp->GetObjectById(destroyed->owner);
    if (owner != 0)
    {
        Graphics::IBaseObject *model = owner->GetModelObject();
        if (model != 0)
        {
            AnimBase *animation = destroyed->GetAnimation();
            if (animation != 0)
            {
                Graphics::IBaseObject *effectModel = animation->modelLods->currentModel;
                if (effectModel != 0)
                {
                    if (destroyed->crustBound == 1)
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
                pool.Release(&effect);
                return;
            }
            if (entry->first < oldestTick)
            {
                oldestTick = entry->first;
                oldestIndex = index;
            }
            ++index;
        }
        if (cache->InlineSize() >= keptCap)
        {
            KeptEffect *entry = cache->At(oldestIndex);
            pool.Release(&entry->second);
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
        unsigned count = list44.RawLast() - list44.RawFirst();
        if (count != 0)
            do
            {
                DestroyEffect(list44[count - 1]);
                --count;
            } while (count > 0);
    }
}

// FUNCTION: 0x0079E110 ECBase::ECDynArray<VfxManager::KeptEffect>::Clear

// From src/Rendering/0x0079E1F0_CCVisualEffectPool_Grow.cpp
// FUNCTION: 0x0079E1F0 ChunkPool<CCVisualEffect>::Grow

// From src/Rendering/0x0079E2B0_CCVisualEffectPool_Acquire.cpp
// FUNCTION: 0x0079E2B0 ChunkPool<CCVisualEffect>::Acquire

// FUNCTION: 0x0079E3A0
bool VfxManager::DestroyEffectIfFinished(AnimationEvent *event)
{
    unsigned int id = event->owner;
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
        if (list44[i]->owner == objectId || list44[i]->crustTarget == objectId)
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
        if (list[i]->crustBound == 1)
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
// FUNCTION: 0x0079E6A0 ChunkPool<CCVisualEffect>::ChunkPool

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

// FUNCTION: 0x0079E8A0
CCVisualEffect *VfxManager::CreateEffect(VisualEffectParams *descriptor, int heldMode, const Math::Vector4f *position,
                                         const Math::Vector4f *orientation, Graphics::IBaseObject *crustTarget)
{

    CCVisualEffect *allocated = static_cast<CCVisualEffectPool *>(&pool)->NewEffect();
    CCVisualEffect *result = allocated;
    if (!allocated)
        return result;
    CCVisualEffect &effect = *allocated;
    list44.push_back(result);
    if (position)
        effect.SetPosition(position);
    if (orientation)
        effect.SetOrientation(orientation);

    VisualEffectCache::VisualEffectEntry *entry = EffectEntry(descriptor->row);
    const unsigned char usesModel = entry->crustEffect;
    Graphics::IBaseObject *target = crustTarget;
    float scale = 0.0f;
    CCObject *owner = g_clientExoApp->GetObjectById(descriptor->owner);
    if (owner)
    {
        if (usesModel && !target)
            target = owner->GetModelObject();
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

        pendingLoads.push_back(id);
        g_visualEffectCache.AddReference(descriptor->row);
        LoadVFXTask *waiter = new LoadVFXTask(allocated, descriptor, scale);
        Multithreading::ThreadManager::Get()->QueueTask(waiter, 0);
        return allocated;
    }
    LoadAndPlace(&result, descriptor, target, scale);
    return result;
}

// FUNCTION: 0x0079EAA0
bool VfxManager::HandleAnimationEvent(AnimationEvent *event)
{
    bool handled = false;
    switch (event->type)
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
    ECBase::ECDynArray<AnimationEvent *> events(0);
    unsigned int n = list44.InlineSize();
    if (n != 0)
    {
        do
        {
            --n;
            CCVisualEffect *effect = list44[n];
            if (effect->active == 1)
            {
                Animation::AnimationManager *manager = Animation::AnimationManager::Get();
                manager->TakeEventsFor(effect->CGameObject_data.Get(), events, 1);
                unsigned int count = events.InlineSize();
                unsigned int j = 0;
                if (count > 0)
                {
                    do
                    {
                        AnimationEvent **event = events.GetOrDefault(j);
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
        unsigned int n = list44.RawLast() - list44.RawFirst();
        if (n != 0)
            do
            {
                n--;
                CCVisualEffect *effect = list44[n];
                if (effect->owner == objectId || effect->crustTarget == objectId)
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
void VfxManager::ApplyRemoteMaterial(unsigned int effectHandle)
{
    CCVisualEffect *effect = Get()->Find(effectHandle);
    if (effect != 0 && effect->crustBound)
    {
        CCObject *owner = g_clientExoApp->GetObjectById(EffectOwner(effect));
        if (owner != 0)
        {
            Graphics::IBaseObject *model = effect->GetModelObject();
            Graphics::IBaseObject *ownerModel = owner->GetModelObject();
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
    VfxManager::Get()->LoadAndPlace(&data.handle, &data.params, 0, data.s);
    delete this;
    return 3;
}

// From src/Rendering/0x0079ED50_FinalizeVFXTask_Execute.cpp
// FUNCTION: 0x0079ED50
int FinalizeVFXTask::Execute(float unused)
{
    unsigned int local = this->holder->CGameObject_data.Get();
    VfxManager::Get()->pendingLoads.RemoveValue(local);
    g_visualEffectCache.ReleaseReference(this->holder->row);
    VfxManager::Get()->FinishPlacement(&this->holder, this->ownerId, this->loaded, 0);
    delete this;
    return 3;
}

// FUNCTION: 0x0079EDC0
int VfxManager::Place(VisualEffectParams *params, int id, int mode, const Math::Vector4f *pos,
                      const Math::Vector4f *dir, Graphics::IBaseObject *arg)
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
        if (effect != 0 && effect->phase != 0)
        {
            if (paused != 0 && !forceWhilePaused)
            {
                unsigned int row = effect->row;
                animate = EffectEntry(row)->pauseAnimate;
            }
            if (animate || forceWhilePaused)
            {
                effect->AIUpdate(dt);
                CGameObject *owner = g_clientExoApp->GetGameObjectById(EffectOwner(effect));
                if (owner != 0)
                {
                    CCObject *isObject = owner->AsObject();
                    CCArea *isArea = owner->AsArea();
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
        if (idFilter == 0 || (ownerId = effects[index]->row, idFilter->VectorContains(ownerId)))
        {
            if (effects[index]->crustBound == 1)
            {
                CCObject *object = effects[index];
                AnimBase *animation = object->GetAnimation();
                if (animation != 0)
                {
                    Graphics::IBaseObject *model = animation->modelLods->currentModel;
                    if (model != 0)
                    {
                        GraphicsStructures::CrustHookMap *crust = model->GetCrustMap();
                        if (crust != 0 && crust->followedObject == fromObject)
                        {
                            VisualEffectParams params(0, -1);
                            CCVisualEffect *effect = *effects.At(index);
                            params.row = effect->row;
                            params.owner = newOwner;
                            Graphics::IBaseObject *target = toObject;
                            VfxManager::Get()->Place(&params, -1, 2, 0, 0, target);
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

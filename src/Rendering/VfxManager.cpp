#include "VfxManager.h"
#include "CameraRig.h"
#include "CClientExoApp.h"
#include "FinalizeVFXTask.h"
#include "VisualEffectCache.h"
#include "CCObject.h"
#include "AnimBase.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "Stub.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"

extern VisualEffectCache g_visualEffectCache;
extern const wchar_t DAT_00adee0c[];

// The effect's id attribute (+0x04), owner (+0x450) and crust target (+0x454): the effect header keeps them in pads.
static __forceinline SmartData::Attribute<int>* EffectIdAttr(CCVisualEffect* effect)
{
    return (SmartData::Attribute<int>*)((char*)effect + 4);
}
static __forceinline unsigned int EffectOwner(CCVisualEffect* effect) { return *(unsigned int*)((char*)effect + 0x450); }
static __forceinline unsigned int EffectCrustTarget(CCVisualEffect* effect) { return *(unsigned int*)((char*)effect + 0x454); }
static __forceinline unsigned char EffectCrustBound(CCVisualEffect* effect) { return *((unsigned char*)effect + 0x440); }

// FUNCTION: 0x0079D4D0
void __stdcall VfxManager::StartCameraShake(int durationMs, float a, float b, float c, float d)
{
    CameraRig* camera = (CameraRig*)g_clientExoApp->GetCamera();
    if (camera != 0) {
        camera->StartShake(a, b, c, d, (float)((double)durationMs / 1000.0));
    }
}

// FUNCTION: 0x0079D780
CCVisualEffect* VfxManager::Find(unsigned int id)
{
    CCVisualEffect* result = 0;
    unsigned i = 0;
    for (;;) {
        if (i >= list44.InlineSize())
            break;
        if ((unsigned int)EffectIdAttr(*list44.GetOrDefault(i))->Get() == id) {
            result = *list44.GetOrDefault(i);
            break;
        }
        ++i;
    }
    return result;
}

// FUNCTION: 0x0079DB90
void VfxManager::LoadAndPlace(void** effectHolder, VisualEffectParams* descriptor, void* crustTarget, float size)
{
    void* crust = crustTarget;
    bool loaded = false;
    VfxManager* self = this;
    if (*effectHolder != 0) {
        loaded = static_cast<CCVisualEffect*>(*effectHolder)->LoadFromRow(descriptor, crust, size);
        if (loaded) {
            CCVisualEffect* fx = static_cast<CCVisualEffect*>(*effectHolder);
            VisualEffectCache::VisualEffectEntry* entry = static_cast<VisualEffectCache::VisualEffectEntry*>(
                g_visualEffectCache.GetEntry(fx->row));
            ECBase::ECString name(entry->blendTreeName);
            name = name.Trim(DAT_00adee0c);
            if (name.size() != 0) {
                reinterpret_cast<CCObject*>(*effectHolder)->GetAnimation()->AddTree(name + L".anb", 0xf);
            }
        }
    }
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        FinalizeVFXTask* task = new FinalizeVFXTask(
            static_cast<EffectObj*>(*effectHolder), descriptor->owner, loaded);
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
    } else {
        self->FinishPlacement(effectHolder, descriptor->owner, loaded, crust);
    }
}

// FUNCTION: 0x0079E0B0
void VfxManager::DestroyAllEffects()
{
    if (list44.RawFirst() != 0) {
        unsigned count = ((int)list44.RawLast() - (int)list44.RawFirst()) >> 2;
        if (count != 0) do {
            DestroyEffect(list44[count - 1]);
            --count;
        } while (count > 0);
    }
}

// FUNCTION: 0x0079E460
void VfxManager::ReleaseListedEffects()
{
    std::pair<unsigned int, CCVisualEffect*>* begin;
    std::pair<unsigned int, CCVisualEffect*>* end;
    ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >* k = &kept;
    k->GetRange(&begin, &end);
    std::pair<unsigned int, CCVisualEffect*>* p = begin;
    std::pair<unsigned int, CCVisualEffect*>* e = end;
    while (p < e) {
        pool.Release(&p->second);
        ++p;
    }
    k->Clear(false);
}

// FUNCTION: 0x0079E4C0
void VfxManager::CollectEffectsOfObject(unsigned int objectId, ECBase::ECDynArray<CCVisualEffect*>* outVector)
{
    for (unsigned i = 0; i < list44.InlineSize(); ++i) {
        if (EffectOwner(list44[i]) == objectId || EffectCrustTarget(list44[i]) == objectId)
            outVector->push_back(list44[i]);
    }
}

// FUNCTION: 0x0079E580
void VfxManager::MoveAttachedEffects(GraphicsStructures::Object* fromObject, GraphicsStructures::Object* toObject)
{
    unsigned i = 0;
    ECBase::ECDynArray<CCVisualEffect*> list(0);
    CollectEffectsOfObject(fromObject->slot15(), &list);
    for (; i < list.InlineSize(); ++i) {
        if (EffectCrustBound(list[i]) == 1) {
            AnimBase* anim = reinterpret_cast<CCObject*>(list[i])->GetAnimation();
            if (anim != 0) {
                Graphics::IBaseObject* model = anim->modelLods->currentModel;
                if (model != 0) {
                    GraphicsStructures::CrustHookMap* crust = model->GetCrustMap();
                    if (crust != 0 && crust->followedObject == fromObject) {
                        fromObject->DetachEffectObject(model);
                        toObject->AttachEffectObject(model);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0079E790
VfxManager::VfxManager()
    : pool(0x14), list44(0), pendingLoads(0), kept(0)
{
    flag78 = false;
    keptCap = 0x10;
    kept.Reserve(0x10);
}

// FUNCTION: 0x0079E820
VfxManager* VfxManager::Get()
{
    static VfxManager* s_instance;
    if (s_instance == 0) {
        s_instance = new VfxManager();
    }
    return s_instance;
}

// FUNCTION: 0x0079EAA0
bool VfxManager::HandleAnimationEvent(void* event)
{
    bool handled = false;
    switch (*(int*)event) {
    case 8:
        handled = ((Stub*)this)->ReturnFalse_4(event);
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
    CCVisualEffect* effect = Find(id);
    StopEffect(effect, flag);
}

// FUNCTION: 0x0079EC20
void VfxManager::RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully)
{
    if (list44.RawFirst() != 0) {
        unsigned int n = ((int)list44.RawLast() - (int)list44.RawFirst()) >> 2;
        if (n != 0) do {
            n--;
            CCVisualEffect* effect = list44[n];
            if (EffectOwner(effect) == objectId || EffectCrustTarget(effect) == objectId) {
                if (stopGracefully) {
                    Remove(EffectIdAttr(effect)->Get(), false);
                }
                else {
                    DestroyEffect(effect);
                }
            }
        } while (n > 0);
    }
}

// FUNCTION: 0x0079EDC0
int VfxManager::Place(VisualEffectParams* params, int id, int mode, const Math::Vector4f* pos, const Math::Vector4f* dir, int arg)
{
    if (Find(id) != 0) {
        return id;
    }
    CCVisualEffect* effect = CreateEffect(params, mode, pos, dir, arg);
    if (effect != 0) {
        return EffectIdAttr(effect)->Get();
    }
    return -1;
}

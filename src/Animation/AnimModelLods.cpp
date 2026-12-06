// The original translation unit of the object 0x00A67920..0x00A69300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include <limits>
#include "AnimModelLods.h"
#include "AnimModelLod.h"
#include "Resources.h"
#include <string.h>
#include "Physics/ISimulatable.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics.h"
#include "LodManager.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/ISceneInstance.h"
#include "VfxManager.h"
#include "ILodRecycler.h"

__forceinline bool IsFlag1(const AnimModelLod *lod)
{
    return ((lod->flags >> 1) & 1) != 0;
}

__forceinline bool IsFlag2(const AnimModelLod *lod)
{
    return ((lod->flags >> 2) & 1) != 0;
}

template __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                                     ECMemory::StringAllocator<wchar_t> >::resize(size_type);

extern ECBase::ECString g_emptyString;

extern Eclipse::IGraphicsInternal *g_graphics;

typedef AnimModelLods::ModelMap::Tree LodModelMap;

static __forceinline void ClearLodMap(AnimModelLods *self, AnimModelLods::ModelMap &mapField)
{
    LodModelMap &models = mapField.entries;
    const int count = static_cast<int>(models.size());
    for (int i = 0; i < count; ++i)
    {
        self->Queue(models[i]);
    }
    models.clear();
}

#include "ECResMan/DeleteSourceTask.h"
#include "ModelDeleteTask.h"
#include "Graphics/IBaseObject.h"
#include "Multithreading/ThreadManager.h"
#include "Animation/KeyedEntryList.h"

namespace Multithreading
{
unsigned int GetCurrentThreadId();

} // namespace Multithreading
extern unsigned int __security_cookie;

extern unsigned int g_graphicsThreadId;

typedef AnimModelLods::ModelMap ModelCollection;

template <> inline __declspec(noinline) void ModelCollection::Erase(Iterator &position)
{
    if (position.valid)
    {
        entries.erase(position.it);
        position.valid = false;
    }
}

// FUNCTION: 0x005329D0
template <> inline __declspec(noinline) bool ModelCollection::Contains(const int &key)
{
    return entries.find(key) != entries.end();
}

// FUNCTION: 0x00A67920
void AnimModelLods::DeleteAllLodSlots()
{
    AnimModelLod **p = lodSlots;
    unsigned int i = 4;
    do
    {
        AnimModelLod *m = *p;
        if (m != 0)
        {
            m->~AnimModelLod();
            ::operator delete(m);
        }
        *p = 0;
        p = p + 1;
        i = i - 1;
    } while (i != 0);
}

// From src/Animation/0x00A67960_AnimModelLods_ReleaseCurrentLod.cpp
// FUNCTION: 0x00A67960
void AnimModelLods::ReleaseCurrentLod()
{
    AnimModelLod **p = lodSlots;
    for (int i = 0; i < 4; ++i, ++p)
    {
        if (*p != 0)
        {
            bool active = (((*p)->flags >> 1) & 1) != 0;
            if (active)
            {
                AnimModelLod *cur = *p;
                bool keep = (((cur->flags) >> 2) & 1) != 0;
                if (!keep)
                {
                    if (*p != 0)
                    {
                        cur->~AnimModelLod();
                        ::operator delete(cur);
                    }
                    *p = 0;
                }
                else
                {
                    *(volatile unsigned int *)&cur->flags ^= 2;
                }
                return;
            }
        }
    }
}

// From src/Animation/0x00A679C0_AnimModelLods_ReleasePendingLod.cpp
// FUNCTION: 0x00A679C0
void AnimModelLods::ReleasePendingLod(unsigned int level)
{
    AnimModelLod *m = lodSlots[level];
    if (m != 0)
    {
        bool a = ((m->flags >> 2) & 1) != 0;
        if (a)
        {
            bool b = ((m->flags >> 1) & 1) != 0;
            if (!b)
            {
                m->~AnimModelLod();
                ::operator delete(m);
                lodSlots[level] = 0;
                return;
            }
            *(volatile unsigned int *)&m->flags ^= 4;
        }
    }
}

// From src/Animation/0x00A67A20_AnimModelLods_ReleaseCurrentLodsInMask.cpp
// FUNCTION: 0x00A67A20
void AnimModelLods::ReleaseCurrentLodsInMask(unsigned int levelMask)
{
    AnimModelLod **p = lodSlots;
    for (int i = 0; i < 4; ++i)
    {
        if ((levelMask & (1u << i)) != 0 && *p != 0 && IsFlag1(*p))
        {
            goto found;
        }
        ++p;
    }
    return;
found:
    if (!IsFlag2(*p))
    {
        AnimModelLod *m = *p;
        if (m != 0)
        {
            m->~AnimModelLod();
            ::operator delete(m);
        }
        *p = 0;
    }
    else
    {
        (*p)->flags ^= 2;
    }
}

// From src/Animation/0x00A67A90_AnimModelLods_HasAnyLodSlot.cpp
// FUNCTION: 0x00A67A90
bool AnimModelLods::HasAnyLodSlot()
{
    unsigned int i = 0;
    AnimModelLod **p = lodSlots;
    do
    {
        if (*p != 0)
        {
            return true;
        }
        i = i + 1;
        p = p + 1;
    } while (i < 4);
    return false;
}

// From src/Animation/0x00A67AB0_AnimModelLods_GetOwnerLodLevel.cpp
// FUNCTION: 0x00A67AB0
int AnimModelLods::GetOwnerLodLevel()
{
    int result = 3;
    int lod = owner->ownerLodLevel;
    if (lod != -1)
    {
        result = lod;
    }
    return result;
}

// From src/Resources/0x00A67AD0_ECResMan_DeleteSourceTask_Execute.cpp
// FUNCTION: 0x00A67AD0
int ECResMan::DeleteSourceTask::Execute(float unused)
{
    if (unk18 != 0)
    {
        delete static_cast<Multithreading::Task *>(unk18);
    }
    delete this;
    return 3;
}

// folded in the exe with ECResMan::DeleteSourceTask::Execute (0x00A67AD0)
int ModelDeleteTask::Execute(float)
{
    if (model != 0)
    {
        delete static_cast<Multithreading::Task *>(model);
    }
    delete this;
    return 3;
}

// From src/Rendering/0x00A67B00_ModelDeleteTask_Queue.cpp
// FUNCTION: 0x00A67B00
void AnimModelLods::Queue(Graphics::IBaseObject *model)
{
    if (!KeyedEntryList::ReleaseIfListed(model))
    {
        if ((int)Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
        {
            Multithreading::Task *task = new ModelDeleteTask(model);
            reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
            return;
        }
        delete model;
    }
}

// From src/Animation/0x00A67BE0_AnimModelLods_ModelFileForLevel.cpp
// FUNCTION: 0x00A67BE0
int AnimModelLods::ModelFileForLevel(ECBase::ECString *name, unsigned int level, ECBase::ECString *out)
{
    int result = -1;
    ECBase::ECDynArray<ECBase::ECString> *list = 0;
    if (level <= 3)
    {
        list = &owner->lodModelNames[level];
    }
    if (name->size() != 0 && !(list != 0 && list->Contains(*name)))
    {
        int *row = (int *)LodManager::LevelOrderRow(level);
        for (int id = 0; id < 4; id++)
        {
            ECBase::ECString::Format(out, L"%ls_%d.mmh", name->c_str(), row[id]);
            if (ECResMan::Manager()->HasResource(*out))
            {
                result = row[id];
                break;
            }
        }
        if (result == -1)
        {
            ECBase::ECString::Format(out, L"%ls.mmh", name->c_str());
            if (!ECResMan::Manager()->HasResource(*out))
            {
                ECBase::ECString::Format(out, L"%ls_0.mmh", name->c_str());
            }
            result = 0;
        }
        out->resize(out->size() - 4);
    }
    else
    {
        *out = g_emptyString;
    }
    return result;
}

static __forceinline void QueueModel(AnimModelLods &owner, Graphics::IBaseObject *&model)
{
    owner.Queue(model);
    model = 0;
}

static __forceinline bool FirstModel(ModelCollection &models, ModelCollection::Iterator &position)
{
    if (!models.entries.empty())
    {
        position.it = models.entries.begin();
        position.valid = true;
        return true;
    }
    return false;
}

static __forceinline bool NextModel(ModelCollection &models, ModelCollection::Iterator &position)
{
    if (!position.valid)
        return false;
    ++position.it;
    if (position.it == models.entries.end())
        return false;
    return position.valid;
}

static __forceinline Graphics::IBaseObject *const &ModelAt(ModelCollection &models,
                                                           const ModelCollection::Iterator &position)
{
    return models.Value(position);
}

static __forceinline void DiscardCurrentModel(AnimModelLods &owner, ModelCollection::Iterator &position)
{
    if (FirstModel(owner.mapA, position))
    {
        do
        {
            if (ModelAt(owner.mapA, position) == owner.currentModel)
            {
                owner.mapA.Erase(position);
                break;
            }
        } while (NextModel(owner.mapA, position));
    }
    QueueModel(owner, owner.currentModel);
}

static __forceinline void RecycleCurrentModel(AnimModelLods &owner, ModelCollection::Iterator &position)
{
    if (FirstModel(owner.mapA, position))
    {
        do
        {
            if (ModelAt(owner.mapA, position) == owner.currentModel)
                return;
        } while (NextModel(owner.mapA, position));
    }
    ILodRecycler *recycler = ILodRecycler::s_instance;
    bool canRecycle = recycler && recycler->AcquireObject(owner.ownerLodLevel, owner.currentModel->slot15());
    if (!canRecycle)
    {
        QueueModel(owner, owner.currentModel);
        return;
    }
    if (!owner.mapB.Insert(owner.ownerLodLevel, owner.currentModel))
        QueueModel(owner, owner.currentModel);
}

// FUNCTION: 0x00A67CF0
void AnimModelLods::ReleaseModelLod(unsigned int level)
{
    ModelMap::Iterator found = mapB.TryFind(reinterpret_cast<const int &>(level));
    if (found.valid == true)
    {
        Queue(found.it->second);
        mapB.entries.erase(found.it);
        ILodRecycler *recycler = ILodRecycler::s_instance;
        if (recycler && currentModel)
            recycler->ReleaseObject(level, currentModel->slot15());
    }
}

// FUNCTION: 0x00A67D80
void AnimModelLods::ReleaseCurrentModel(bool recycle)
{
    if (currentModel && pendingModel != currentModel)
    {
        Graphics::ISceneInstance *scene = static_cast<GraphicsStructures::Object *>(currentModel)->GetScene();
        if (scene)
            scene->RemoveObject(currentModel, false);

        ModelCollection::Iterator position((ModelCollection::Iterator::UninitTag()));
        if (!recycle)
            DiscardCurrentModel(*this, position);
        else
            RecycleCurrentModel(*this, position);
    }
    currentModel = 0;
}

// From src/Animation/0x00A67FC0_AnimModelLods_Reset.cpp
// FUNCTION: 0x00A67FC0
void AnimModelLods::Reset()
{
    DeleteAllLodSlots();
    ReleaseCurrentModel(false);
    ClearLodMap(this, mapA);
    ClearLodMap(this, mapB);
    for (int level = 0; level < 4; ++level)
    {
        lodNames[level].Clear(false);
        lodHashes[level].Clear(false);
    }
}

// From src/Animation/0x00A68100_AnimModelLods_CollectModelFilesForLevel.cpp
// FUNCTION: 0x00A68100
void AnimModelLods::CollectModelFilesForLevel(ECBase::ECDynArray<ECBase::ECString> *names, unsigned int level,
                                              ECBase::ECDynArray<ECBase::ECString> *files,
                                              ECBase::ECDynArray<unsigned int> *hashes)
{
    files->Clear(false);
    hashes->Clear(false);
    ECBase::ECString local;
    for (unsigned int i = 0; i < names->size(); ++i)
    {
        const ECBase::ECString *p;
        if (names->RawFirstRef() == 0 || i >= (unsigned int)(names->RawLastRef() - names->RawFirstRef()))
        {
            p = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        }
        else
        {
            p = &(*(ECBase::ECString *volatile *)&names->RawFirstRef())[i];
        }
        unsigned int h = ModelFileForLevel((ECBase::ECString *)p, level, &local);
        if (local.size() > 0)
        {
            files->push_back(local);
            hashes->push_back(h);
        }
    }
}

// From src/Animation/0x00A68220_AnimModelLods_AnimModelLods.cpp
// FUNCTION: 0x00A68220
AnimModelLods::AnimModelLods(AnimBase *o) : owner(o), currentModel(0), pendingModel(0)
{
    ownerLodLevel = -1;
    memset(lodSlots, 0, sizeof(lodSlots));
}

// From src/Animation/0x00A68320_AnimModelLods_AnimModelLods.cpp
// FUNCTION: 0x00A68320
AnimModelLods::~AnimModelLods()
{
    Reset();
}

// From src/Animation/0x00A68400_AnimModelLods_CollectModelFiles.cpp
// FUNCTION: 0x00A68400
void AnimModelLods::CollectModelFiles(ECBase::ECDynArray<ECBase::ECString> *modelNames)
{
    unsigned int level = 0;
    ECBase::ECDynArray<ECBase::ECString> *outFileNames = lodNames;
    do
    {
        CollectModelFilesForLevel(modelNames, level, outFileNames,
                                  (ECBase::ECDynArray<unsigned int> *)(outFileNames + 4));
        level = level + 1;
        outFileNames = outFileNames + 1;
    } while (level <= 3);
}

// FUNCTION: 0x00A68A40
void AnimModelLods::PollLoads()
{
    AnimModelLod **p = lodSlots;
    for (int level = 0; level < 4; ++level, ++p)
    {
        if (*p != 0)
        {
            AnimModel *model = 0;
            if ((*p)->Poll(&model))
            {
                bool kept = false;
                unsigned char f1 = (unsigned char)(((*p)->flags >> 1) & 1);
                if (f1 != 0)
                {
                    kept = true;
                    pendingModel = (Graphics::IBaseObject *)model;
                    ActivatePendingModel(1, level);
                }
                if (((*p)->flags & 1) != 0)
                {
                    kept = true;
                    pendingModel = (Graphics::IBaseObject *)model;
                    ActivatePendingModel(0, level);
                }
                unsigned char f2 = (unsigned char)(((*p)->flags >> 2) & 1);
                if (f2 != 0)
                {
                    LodModelMap &models = mapA.entries;
                    if (models.insert(LodModelMap::value_type(level, reinterpret_cast<LodModelMap::mapped_type>(model)))
                            .second == true)
                    {
                        kept = true;
                    }
                }
                delete *p;
                *p = 0;
                if (!kept)
                {
                    Queue((Graphics::IBaseObject *)model);
                }
            }
        }
    }
}

// FUNCTION: 0x00A68B30
bool AnimModelLods::LoadModel(void *modelNames, const ECBase::ECString &role, int a, int b, int c, int d)
{
    bool result = false;
    ReleaseCurrentLod();
    ECBase::ECDynArray<ECBase::ECString> names(0);
    names.push_back(*(ECBase::ECString *)modelNames);
    CollectModelFiles(&names);
    int level = GetOwnerLodLevel();
    ECBase::ECDynArray<ECBase::ECString> *range = &lodNames[level];
    if (range->RawFirstRef() != 0 && (range->RawLastRef() - range->RawFirstRef()) != 0)
    {
        ECBase::ECString *elem = static_cast<ECBase::ECString *>(range->At(0));
        if (elem->size() > 0)
        {
            if ((char)d != 0)
            {
                RequestLodModel(level, 0, (int)&role, a, b, c);
                result = true;
            }
            else
            {
                Graphics::IBaseObject *model = g_graphics->CreateModelNode(*elem, role, a, b, c);
                pendingModel = model;
                int ownerVal = owner->ownerLodLevel;
                result = ActivatePendingModel(0, ownerVal);
            }
        }
    }
    return result;
}

// From src/Animation/0x00A68C60_AnimModelLods_LoadModels.cpp
// FUNCTION: 0x00A68C60
bool AnimModelLods::LoadModels(void *modelNames, const ECBase::ECString &name, int b, int c, int d, int async,
                               void *readyModel)
{
    bool result = false;
    ReleaseCurrentLod();
    CollectModelFiles((ECBase::ECDynArray<ECBase::ECString> *)modelNames);
    int level = GetOwnerLodLevel();
    ECBase::ECDynArray<ECBase::ECString> *r = &lodNames[level];
    if (r->RawFirstRef() != 0 && (r->RawLastRef() - r->RawFirstRef()) != 0)
    {
        if (readyModel == 0)
        {
            if ((char)async != 0)
            {
                RequestLodModel(level, 0, (int)&name, b, c, d);
                result = true;
            }
            else
            {
                pendingModel = (Graphics::IBaseObject *)g_graphics->CreateModelNodeFromNames(r, (void *)&name, b, c, d);
                AnimBase *o = owner;
                result = ActivatePendingModel(0, o->ownerLodLevel);
            }
        }
        else
        {
            AnimBase *o = owner;
            pendingModel = (Graphics::IBaseObject *)readyModel;
            int lvl = o->ownerLodLevel;
            result = ActivatePendingModel(0, lvl);
        }
    }
    return result;
}

// From src/Animation/0x00A68D50_AnimModelLods_LoadCrustModel.cpp
// FUNCTION: 0x00A68D50
bool AnimModelLods::LoadCrustModel(int a, int b, int c, int d, int e, void *crustTarget)
{
    ReleaseCurrentLod();
    pendingModel =
        (Graphics::IBaseObject *)g_graphics->CreateModelNodeFromFile((void *)a, (void *)b, crustTarget, c, d, e);
    ActivatePendingModel(0, owner->ownerLodLevel);
    return true;
}

// FUNCTION: 0x00A68DB0
void AnimModelLods::ReloadModel(bool band)
{
    if (pendingModel || !currentModel || static_cast<GraphicsStructures::Object &>(*currentModel).slot32())
        return;

    int id = currentModel->slot15();
    int kind = -1;
    if (currentModel->AsSimulatable())
        kind = currentModel->AsSimulatable()->vf20();

    int level = GetOwnerLodLevel();
    ReleaseCurrentLod();
    if (level == ownerLodLevel)
        return;

    pendingModel = mapA.FindValue(level);
    if (!pendingModel)
    {
        AnimModelLods::ModelMap::Iterator found = mapB.TryFind(level);
        if (found.valid == true)
        {
            pendingModel = mapB.ValueOrDefault(found);
            mapB.Erase(found);
            if (ILodRecycler::s_instance)
                ILodRecycler::s_instance->ReleaseObject(level, id);
        }
    }
    if (!pendingModel)
    {
        if (band == true)
        {
            RequestLodLikeCurrent(level, 1);
        }
        else
        {
            ECBase::ECString *role = static_cast<ECBase::ECString *>(currentModel->slot02());
            int columns;
            if (currentModel->AsSimulatable())
                columns = currentModel->AsSimulatable()->GetColumnCount();
            else
                columns = 0;
            ECBase::ECDynArray<ECBase::ECString> *names = &lodNames[level];
            if (names->size() > 1)
            {
                if (lodHashes[level] != lodHashes[ownerLodLevel])
                    pendingModel = static_cast<Graphics::IBaseObject *>(
                        g_graphics->CreateModelNodeFromNames(names, role, id, kind, columns));
                else
                {
                    ownerLodLevel = level;
                    return;
                }
            }
            else if (names->size() > 0)
            {
                if (lodHashes[level] != lodHashes[ownerLodLevel])
                {
                    Eclipse::IGraphicsInternal *graphics = g_graphics;
                    pendingModel = graphics->CreateModelNode(*static_cast<ECBase::ECString *>(names->At(0)), *role, id,
                                                             kind, columns);
                }
                else
                {
                    ownerLodLevel = level;
                    return;
                }
            }
        }
        if (!pendingModel)
            return;
    }
    ActivatePendingModel(1, level);
}

// FUNCTION: 0x00A68910
bool AnimModelLods::ActivatePendingModel(int mode, int level)
{
    Graphics::IBaseObject *pending = pendingModel;
    bool hadPending = pending != 0;
    if ((mode == 0 || mode == 1) && pending != 0 && currentModel != 0)
    {
        GraphicsStructures::Object *pendingObj = &static_cast<GraphicsStructures::Object &>(*pending);
        GraphicsStructures::Object *sourceObject = &static_cast<GraphicsStructures::Object &>(*currentModel);
        bool transferMorph = mode == 1;
        if (transferMorph && sourceObject->GetMorphSafePointer()->IsValid() &&
            !pendingObj->GetMorphSafePointer()->IsValid())
        {
            bool big = level > 1;
            pendingObj->SetMorph(sourceObject->GetMorphSafePointer(), big);
        }
        pendingObj->TakeOverFrom(sourceObject, transferMorph, transferMorph);
        VfxManager::Get()->MoveAttachedEffects(sourceObject, pendingObj);
    }
    ReleaseCurrentModel(mode == 1);
    currentModel = pendingModel;
    ownerLodLevel = level;
    pendingModel = 0;
    owner->OnModelActivated(mode);
    if (mode == 0)
    {
        for (unsigned i = 0; i < 4; ++i)
        {
            ReleaseModelLod(i);
            RequestModelLod(i, false, true);
            if (owner->IsLodRequested(i))
                RequestModelLod(i, true, true);
        }
    }
    return hadPending;
}

// FUNCTION: 0x00A686E0
void AnimModelLods::RequestModelLod(int level, bool role, bool flag)
{
    if (!role)
    {
        ReleasePendingLod(level);
        ModelMap::Iterator found = mapA.TryFind(level);
        if (found.valid == true)
        {
            Graphics::IBaseObject *model = found.it->second;
            mapA.entries.erase(found.it);
            if (model != currentModel)
                Queue(model);
        }
        return;
    }
    if (currentModel == 0)
        return;
    if (mapA.Contains(level))
        return;
    int b = currentModel->slot15();
    // One slot serves for the simulatable's value and, later, the model (its address goes to Insert).
    Graphics::IBaseObject *model = reinterpret_cast<Graphics::IBaseObject *>(-1);
    if (currentModel->AsSimulatable() != 0)
        model = reinterpret_cast<Graphics::IBaseObject *>(currentModel->AsSimulatable()->vf20());
    if (level == owner->ownerLodLevel)
    {
        model = currentModel;
    }
    else
    {
        ModelMap::Iterator found = mapB.TryFind(level);
        if (found.valid == true)
        {
            model = mapB.ValueOrDefault(found);
            mapB.Erase(found);
            if (ILodRecycler::s_instance != 0)
                ILodRecycler::s_instance->ReleaseObject(level, b);
        }
        else if (flag == true)
        {
            RequestLodLikeCurrent(level, 2);
            return;
        }
        else
        {
            int c = reinterpret_cast<int>(model);
            ECBase::ECString *name = static_cast<ECBase::ECString *>(currentModel->slot02());
            int d = currentModel->AsSimulatable() != 0 ? currentModel->AsSimulatable()->GetColumnCount() : 0;
            ECBase::ECDynArray<ECBase::ECString> *names = &lodNames[level];
            if (names->size() > 1)
            {
                model =
                    static_cast<Graphics::IBaseObject *>(g_graphics->CreateModelNodeFromNames(names, name, b, c, d));
            }
            else if (names->size() > 0)
            {
                Eclipse::IGraphicsInternal *gfx = g_graphics;
                model = gfx->CreateModelNode(*static_cast<ECBase::ECString *>(names->At(0)), *name, b, c, d);
            }
            else
            {
                return;
            }
        }
    }
    if (model != 0)
        mapA.Insert(level, model);
}

// FUNCTION: 0x00A68640
void AnimModelLods::RequestLodLikeCurrent(int lod, int reason)
{
    if (lod != -1)
    {
        int a = (int)currentModel->slot02();
        int iVar1 = currentModel->AsSimulatable() != 0 ? currentModel->AsSimulatable()->GetColumnCount() : 0;
        int b = currentModel->slot15();
        int c = -1;
        if (currentModel->AsSimulatable() != 0)
        {
            Physics::ISimulatable *p = currentModel->AsSimulatable();
            c = p->vf20();
        }
        RequestLodModel(lod, reason, a, b, c, iVar1);
    }
}

// FUNCTION: 0x00A68430
void AnimModelLods::RequestLodModel(int level, int role, int a, int b, int c, int d)
{
    if (level == -1)
        return;
    if (lodSlots[level] == 0)
    {
        ECBase::ECDynArray<ECBase::ECString> *names = &lodNames[level];
        if (lodNames[level].size() > 1)
        {
            if (lodHashes[level] != lodHashes[ownerLodLevel])
            {
                GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(currentModel);
                bool merged = level > 1;
                Multithreading::SynchSafePointer<GraphicsStructures::Morph> noMorph(0);
                lodSlots[level] =
                    new AnimModelLod(names, *(object ? object->GetMorphSafePointer() : &noMorph), merged, b, c, d, a);
            }
            else
            {
                ownerLodLevel = level;
                return;
            }
        }
        else if (lodNames[level].size())
        {
            if (lodHashes[level] != lodHashes[ownerLodLevel])
            {
                lodSlots[level] = new AnimModelLod(*static_cast<ECBase::ECString *>(names->At(0)), b, c, d, a);
            }
            else
            {
                ownerLodLevel = level;
                return;
            }
        }
    }
    if (lodSlots[level] != 0)
    {
        lodSlots[level]->flags |= 1u << role;
    }
}

// From src/Animation/0x00A68640_AnimModelLods_RequestLodLikeCurrent.cpp
static float DAT_00c4c544 = std::numeric_limits<float>::infinity();

// FUNCTION: 0x00AD4DA0 `dynamic initializer for 'DAT_00c4c544''

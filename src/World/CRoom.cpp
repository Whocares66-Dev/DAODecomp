// The original translation unit of the object 0x005D1FA0..0x005D3EB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "IntLimits.h"
#include "CRoom.h"
#include "Math/Vector3f.h"
#include "EC/ModelPlacementArray.h"
#include "IAreaLayout.h"
#include "ECResMan/ResMan.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "RoomLoadingTask.h"
#include "ECBase/ECString.h"
#include "ECMemory/Pools.h"
#include "CClientExoApp.h"
#include "Math/SineFade.h"
#include "IRoomLayout.h"
#include "ECBase/ECDynArray.h"
#include "EC/ChunkManager.h"
#include "RoomMask.h"
#include "EC/ModelPlacement.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include "Multithreading/ThreadManager.h"
#include <hash_map>
#include "CResRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/FieldIds.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Resources.h"
#include <string.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArrayOps.h"
#include "FreeLODMemoryTask.h"
#include "Quaternion.h"
#include "ResRef.h"
#include <math.h>

bool CRoom::EnsurePoolId(int index)
{
    return true;
}

// CRoom tuning constants in .rdata (0x00AFFFA4..0x00AFFFB3; 0x00AFFFB4 1e-6f and 0x00AFFFB8 PI are already emitted).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kRoomMinFadeStep = 0.01f;         // 0x00AFFFA4
extern const float kRoomHalfDarkness = 0.5f;         // 0x00AFFFA8
extern const float kRoomDarknessFadeDuration = 0.7f; // 0x00AFFFAC (StartDarknessFade)
extern const float kRoomFullDarkness = 1.0f;         // 0x00AFFFB0

extern const float DAT_00B58750;

extern CClientExoApp *g_clientExoApp;

template __declspec(noinline) bool std::vector<GraphicsStructures::ConstructObjectTask *>::empty() const;

struct RoomModelUse
{
    ECBase::ECString name;
    unsigned int renderableNodes;
    int primitives;
};

struct RoomModelUseCompare : stdext::hash_compare<RoomModelUse>
{
    size_t operator()(const RoomModelUse &key) const
    {
        return const_cast<ECBase::ECString &>(key.name).LowerCaseCrc32();
    }

    bool operator()(const RoomModelUse &left, const RoomModelUse &right) const
    {
        return const_cast<ECBase::ECString &>(left.name).LowerCaseCrc32() <
               const_cast<ECBase::ECString &>(right.name).LowerCaseCrc32();
    }
};

typedef stdext::hash_map<RoomModelUse, int, RoomModelUseCompare> RoomModelCounts;

static __forceinline bool TakeObject(CRoom *room, unsigned int i, Graphics::IBaseObject **scene)
{
    bool available = *room->pendingObjects.GetOrDefault(i) != 0;
    if (available == true)
    {
        if (scene[i])
            delete scene[i];
        scene[i] = reinterpret_cast<Graphics::IBaseObject *>(*room->pendingObjects.GetOrDefault(i));
        scene[i]->SetRoom(room);
        scene[i]->SetFlagBits(0x8000);
        *room->pendingObjects.GetOrDefault(i) = 0;
    }
    return available;
}

static __forceinline unsigned int &RoomVisAt(ECBase::ECDynArray<unsigned int> &v, unsigned int n)
{
    if (n < v.InlineSize())
        return v.CheckedAt(n);
    return ECBase::ECDynArray<unsigned int>::s_default;
}

// Keep indexed access inline when Unload calls vector::size out of line.
static __forceinline GraphicsStructures::Object *&RoomObjectAt(
    ECBase::ECDynArray<GraphicsStructures::Object *> &objects, unsigned int index)
{
    if (objects.RawFirst() != 0 && index < objects.InlineSize())
        return objects.CheckedAt(index);
    return ECBase::ECDynArray<GraphicsStructures::Object *>::s_default;
}

static __forceinline Graphics::IBaseObject *RoomBaseObjectAt(ECBase::ECDynArray<GraphicsStructures::Object *> &objects,
                                                             unsigned int index)
{
    return reinterpret_cast<Graphics::IBaseObject *>(RoomObjectAt(objects, index));
}

static __forceinline EC::ModelPlacementArray *ModelPlacementsOf(CRoom *room)
{
    return reinterpret_cast<EC::ModelPlacementArray *>(room->GetModelPlacements());
}

static __forceinline unsigned int ListPointerCount(const Gff4::StructReader::ListPointer &list)
{
    return list.data && list.offset != ~0u ? *reinterpret_cast<const unsigned int *>(list.data + list.offset) : 0;
}

static __forceinline void ResetDarkness(Math::SineFade &fade)
{
    fade.from = 1.0f;
    fade.to = 1.0f;
    fade.active = false;
    fade.duration = 0.0f;
    fade.elapsed = 0.0f;
    fade.current = 1.0f;
}

inline FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b) : Multithreading::Task(7)
{
    poolA = reinterpret_cast<void *>(b);
    poolB = reinterpret_cast<void *>(a);
}

// FUNCTION: 0x005D1FA0
void CRoom::SetModelHandle(unsigned int index, Graphics::IBaseObject *value)
{
    modelHandles[index] = value;
}

// FUNCTION: 0x005D1FC0
int FreeLODMemoryTask::Execute(float unused)
{
    ECMemory::FreeSubPool((unsigned int)this->poolA);
    ECMemory::FreeSubPool((unsigned int)this->poolB);
    delete this;
    return 3;
}

namespace EC
{
// FUNCTION: 0x005D1FF0
void __cdecl GetRoomResourceSizes(int mode, void *resourceName, bool, int *outSize, int *outGpuSize)
{
    ECBase::ECString *name = static_cast<ECBase::ECString *>(resourceName);
    int &size = *outSize;
    int &gpuSize = *outGpuSize;
    size = 0;
    gpuSize = 0;
    ECResMan::ResMan *manager = ECResMan::Manager();
    unsigned int dot = name->find_last_of(L".", ECBase::ECString::npos);
    ECBase::ECString gpuName = name->Left(dot) + L".gpu.rim";
    if (mode == 0)
    {
        size = manager->GetRimSize(name, true);
        gpuSize += manager->GetRimSize(&gpuName, true);
    }
    else if (mode == 1)
    {
        size = manager->GetRimSize(name, mode);
        gpuSize += manager->GetRimSize(&gpuName, true);
    }
}
} // namespace EC

// FUNCTION: 0x005D2100
void CRoom::SetFadeEnabled(bool lit)
{
    fadeEnabled = lit;
    appliedDarkness = -1.0f;
}

// From src/World/0x005D2120_EC_ModelPlacementArray_Data.cpp
// FUNCTION: 0x005D2120
inline __declspec(noinline) void *EC::ModelPlacementArray::Data()
{
    if (count == 0)
    {
        return 0;
    }
    return base;
}

// From src/World/0x005D2130_RoomLoadingTask_RoomLoadingTask.cpp
// FUNCTION: 0x005D2130
RoomLoadingTask::RoomLoadingTask(CRoom *room) : Multithreading::Task(1)
{
    this->roomField = room;
}

// FUNCTION: 0x005D2150
void CRoom::StartDarknessFade(int seen, int immediate)
{
    float fVar1 = darknessFade.current;
    float local_8 = 0.0f;
    switch (seen)
    {
    case 0:
        local_8 = 1.0f;
        break;
    case 2:
        local_8 = DAT_00B58750;
        break;
    }
    float dur = kRoomDarknessFadeDuration;
    if (static_cast<unsigned char>(immediate) || (g_clientExoApp != 0 && g_clientExoApp->GetGameMode() == 9))
    {
        dur = 0.0f;
    }
    darknessFade.from = fVar1;
    darknessFade.to = local_8;
    darknessFade.duration = dur;
    darknessFade.elapsed = 0.0f;
    if (dur > 0.0f)
    {
        darknessFade.current = fVar1;
        darknessFade.active = true;
    }
    else
    {
        darknessFade.current = local_8;
        darknessFade.active = false;
    }
    darknessLevel = darknessFade.current;
}

// FUNCTION: 0x005D2210
void CRoom::SetSeen(int seen, int immediate)
{
    seenState = seen;
    StartDarknessFade(seen, immediate);
}

// FUNCTION: 0x005D2230
void IRoomLayout::QueueFreeLevelMemory(int level)
{
    unsigned int b = poolIds[level];
    unsigned int a = poolIds[level + 2];
    Multithreading::ThreadManager::Get()->QueueTask(new FreeLODMemoryTask(a, b), 0);
    poolIds[level] = -1;
    poolIds[level + 2] = -1;
}

// FUNCTION: 0x005D22E0
bool CRoom::CanSeeRoom(int roomNumber)
{
    bool found = false;
    if (roomNumber == roomId)
    {
        found = true;
    }
    else
    {
        for (int i = 0; i < static_cast<int>(visibilityList.size()); ++i)
        {
            if (RoomVisAt(visibilityList, static_cast<unsigned int>(i)) == static_cast<unsigned int>(roomNumber))
            {
                found = true;
                break;
            }
        }
    }
    return found;
}

// FUNCTION: 0x005D2360
void CRoom::Show(bool shown)
{
    ECBase::ECDynArray<GraphicsStructures::Object *> &objects = *GetSceneObjectVector();
    unsigned int count = objects.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (RoomObjectAt(objects, i) != 0)
        {
            RoomBaseObjectAt(objects, i)->SetTintAlpha(&darknessLevel);
            if (shown)
                RoomBaseObjectAt(objects, i)->SetFlagBits(1);
            else
                RoomBaseObjectAt(objects, i)->ClearFlagBits(1);
        }
    }
    NoOp();
    this->shown = shown;
}

// FUNCTION: 0x005D2480 ECBase::ECDynArray<int >::GetRange
template void ECBase::ECDynArray<int>::GetRange(int **, int **);

// FUNCTION: 0x005D2800
void CRoom::ApplyDarknessLevel(float level)
{
    ECBase::ECDynArray<unsigned int> objects(0);
    darknessLevel = level;
    bool eq = (level == 1.0f);
    Show(!eq);
}

// FUNCTION: 0x005D2880
unsigned int CRoom::ResetPendingObjects()
{
    EC::ModelPlacementArray *mpa = ModelPlacementsOf(this);
    unsigned int n = mpa->count;
    pendingObjects.Clear(false);
    pendingObjects.ReserveIfAboveSize(n);
    for (unsigned int i = 0; i < n; ++i)
    {
        pendingObjects.push_back(0);
    }
    modelHandles = reinterpret_cast<Graphics::IBaseObject **>(pendingObjects.Begin());
    return n;
}

// FUNCTION: 0x005D2970
void CRoom::TakeInObjects(EC::ChunkManager *layout)
{
    EC::ModelPlacementArray *mpa = ModelPlacementsOf(this);
    unsigned int count = mpa->count;
    char *placement = static_cast<char *>(mpa->Data());
    Graphics::IBaseObject **scene = static_cast<Graphics::IBaseObject **>(GetSceneObjectsBegin());
    int placed = 0;
    unsigned int i = 0;
    if (i < count)
    {
        char *volatile savedPlacement = placement;
        do
        {
            if (TakeObject(this, i, scene))
            {
                placement = savedPlacement;
                ++placed;
                layout->scene->PlaceModelObject(scene[i], this, placement);
            }
            ++i;
            placement += sizeof(EC::ModelPlacement);
            savedPlacement = placement;
        } while (i < count);
    }
    NoOp();
    if (placed <= 0 && count != 0)
    {
        loadState = 3;
        layout->RemovePendingRoom(this);
        return;
    }
    ApplyDarknessLevel(darknessFade.current);
    Show(shown);
    loadState = 1;
    layout->RemovePendingRoom(this);
}

// FUNCTION: 0x005D2B20
void CRoom::DeleteObjectTasks()
{
    GraphicsStructures::ConstructObjectTask **first;
    GraphicsStructures::ConstructObjectTask **last;
    objectTasks.GetRange(&first, &last);
    GraphicsStructures::ConstructObjectTask **task =
        static_cast<GraphicsStructures::ConstructObjectTask **volatile &>(first);
    GraphicsStructures::ConstructObjectTask **end =
        static_cast<GraphicsStructures::ConstructObjectTask **volatile &>(last);
    for (; task < end; ++task)
    {
        if (*task != 0)
        {
            Multithreading::Task *queuedTask = *static_cast<GraphicsStructures::ConstructObjectTask *volatile *>(task);
            if (queuedTask != 0)
                delete queuedTask;
        }
    }
    objectTasks.Clear(false);
}

void ProfileLoadTag(int);

// FUNCTION: 0x005D2B80
void CRoom::QueueObjectTasks()
{
    loadState = 0;
    ResetPendingObjects();
    EC::ModelPlacementArray *placements = ModelPlacementsOf(this);
    EC::ModelPlacement *data = static_cast<EC::ModelPlacement *>(placements->Data());
    unsigned int n = placements->count;
    ECBase::ECDynArray<GraphicsStructures::ConstructObjectTask *> *vec = &objectTasks;
    vec->ReserveIfAboveSize(n);
    ProfileLoadTag(10);
    unsigned int i = 0;
    EC::ModelPlacement *entry;
    if (n > 0)
    {
        entry = data;
        do
        {
            Multithreading::Event *ev = 0;
            if (i == n - 1)
                ev = &pendingEvent;
            GraphicsStructures::ConstructObjectTask *task = 0;
            task = new GraphicsStructures::ConstructObjectTask(ev, &entry->objectParams, GetMaxInt(),
                                                               ECMemory::GetCurrentPoolId());
            Multithreading::ThreadManager::Get()->QueueTask(task, 0);
            vec->push_back(task);
            ++i;
            ++entry;
        } while (i < n);
    }
    ProfileLoadTag(10);
    if (!vec->empty())
        objectsPending = 1;
    else
        loadState = 1;
}

// From src/World/0x005D2D30_RoomLoadingTask_Execute.cpp
// FUNCTION: 0x005D2D30
int RoomLoadingTask::Execute(float arg1)
{
    this->roomField->QueueObjectTasks();
    this->roomField->loadingInBackground = 0;
    typedef void(__thiscall * DelFn)(void *, int);
    DelFn del = (DelFn)(*(void ***)this)[0];
    del(this, 1);
    return 3;
}

// FUNCTION: 0x005D2D60
void CRoom::DiscardPendingObjects(void *layout)
{
    pendingObjects.Clear(false);
    modelHandles = 0;
    if (objectsPending != 0)
    {
        pendingEvent.Wait(0xffffffff);
        objectsPending = 0;
        GraphicsStructures::ConstructObjectTask **first;
        GraphicsStructures::ConstructObjectTask **last;
        objectTasks.GetRange(&first, &last);
        GraphicsStructures::ConstructObjectTask **task =
            static_cast<GraphicsStructures::ConstructObjectTask **volatile &>(first);
        GraphicsStructures::ConstructObjectTask **end =
            static_cast<GraphicsStructures::ConstructObjectTask **volatile &>(last);
        for (; task < end; ++task)
        {
            if (*task != 0)
                delete static_cast<Graphics::IBaseObject *>(
                    (*static_cast<GraphicsStructures::ConstructObjectTask *volatile *>(task))->constructedObject);
        }
    }
    DeleteObjectTasks();
}

// FUNCTION: 0x005D2DF0
void CRoom::UpdateDarkness(float seconds)
{
    if (loadState == 1)
    {
        darknessFade.Advance(seconds);
        seconds = darknessFade.current;
        if (fadeEnabled == 0)
        {
            seconds = 0.0f;
        }
        if (seconds != appliedDarkness)
        {
            appliedDarkness = seconds;
            ApplyDarknessLevel(seconds);
        }
    }
}

// FUNCTION: 0x005D2E60
void CRoom::Update(float seconds, void *layout)
{
    if (objectsPending != 0 && pendingEvent.Wait(0))
    {
        GraphicsStructures::ConstructObjectTask **first;
        GraphicsStructures::ConstructObjectTask **last;
        objectTasks.GetRange(&first, &last);
        unsigned int index = 0;
        GraphicsStructures::ConstructObjectTask **task =
            static_cast<GraphicsStructures::ConstructObjectTask **volatile &>(first);
        GraphicsStructures::ConstructObjectTask **end =
            static_cast<GraphicsStructures::ConstructObjectTask **volatile &>(last);
        for (; task < end; ++task)
        {
            if (*task != 0)
                SetModelHandle(
                    index,
                    static_cast<Graphics::IBaseObject *>(
                        (*static_cast<GraphicsStructures::ConstructObjectTask *volatile *>(task))->constructedObject));
            else
                SetModelHandle(index, 0);
            ++index;
        }
        DeleteObjectTasks();
        modelHandles = 0;
        TakeInObjects(static_cast<EC::ChunkManager *>(layout));
        objectsPending = 0;
    }
}

// FUNCTION: 0x005D2F00
void CRoom::Load(int index, void *layout, bool background)
{
    if (loadState != 0)
    {
        ECBase::ECString::Format(&rimName, L"%ls_%i.rim", ((IAreaLayout *)layout)->layoutName.c_str(), roomId);
        ECResMan::ResMan *mgr = ECResMan::Manager();
        bool loaded = (mgr->GetRimLoadState(&rimName) == 2);
        if (background)
        {
            if (loaded)
            {
                QueueObjectTasks();
            }
            else
            {
                RoomLoadingTask *task = new RoomLoadingTask(this);
                if (poolIds[index] == -1 && !EnsurePoolId(index))
                {
                    return;
                }
                loadState = 0;
                int b = poolIds[index + 2];
                int a = poolIds[index];
                if (!mgr->LoadRim(&rimName, true, (void *)task, 0, -1, a, b))
                {
                    QueueObjectTasks();
                }
                else
                {
                    loadingInBackground = 1;
                }
            }
        }
        else
        {
            if (!loaded)
            {
                if (poolIds[index] == -1 && !EnsurePoolId(index))
                {
                    return;
                }
                mgr->LoadRim(&rimName, false, 0, 0, -1, poolIds[index], poolIds[index + 2]);
            }
            loadState = 0;
            int count = (int)ResetPendingObjects();
            for (int i = 0; i < count; ++i)
            {
                void *placement = ((EC::ModelPlacementArray *)GetModelPlacements())->GetAt(i);
                GraphicsStructures::GraphicsStructuresManager *gsm =
                    GraphicsStructures::GraphicsStructuresManager::Get();
                if (modelHandles[i] == 0)
                {
                    modelHandles[i] = static_cast<Graphics::IBaseObject *>(gsm->CreateObject((char *)placement + 0xb0));
                }
            }
            modelHandles = 0;
            TakeInObjects((EC::ChunkManager *)layout);
        }
    }
}

// FUNCTION: 0x005D30E0
void CRoom::Unload(void *layout, int arg2)
{
    ECBase::ECDynArray<GraphicsStructures::Object *> *objects = GetSceneObjectVector();
    for (unsigned int i = 0; i < objects->size(); ++i)
    {
        if (RoomObjectAt(*objects, i))
        {
            delete RoomObjectAt(*objects, i);
            RoomObjectAt(*objects, i) = 0;
        }
    }
    loadState = 2;
    NoOp();
    ECResMan::Manager()->ReleaseRim(rimName);
    DiscardPendingObjects(layout);
    QueueFreeLevelMemory(1);
    requestedState = 3;
}

// FUNCTION: 0x005D31D0
void CRoom::SetState(int state, EC::ChunkManager *chunks, int unused)
{
    if (state != 1 && !loadingInBackground)
    {
        if (GetState() != state)
        {
            requestedState = state;
            switch (state)
            {
            case 3:
                if (loadState == 2)
                {
                    DiscardPendingObjects(chunks);
                    return;
                }
                if (loadState == 1)
                {
                    Unload(chunks, 0);
                }
                if (loadState == 0)
                {
                    DiscardPendingObjects(chunks);
                }
                loadState = 1;
                chunks->RemovePendingRoom(this);
                Unload(chunks, 0);
                return;
            case 4:
                if (loadState != 1 && loadState != 0)
                {
                    Load(1, chunks, true);
                    return;
                }
                chunks->RemovePendingRoom(this);
                return;
            case 5:
                if (loadState != 1)
                {
                    if (loadState == 0)
                    {
                        chunks->AddPendingRoom(this);
                        return;
                    }
                    Load(1, chunks, false);
                    return;
                }
                break;
            }
        }
    }
}

// FUNCTION: 0x005D32F0
CRoom::~CRoom()
{
    visibilityList.Clear(false);
    modelPlacements.count = 0;
    QueueFreeLevelMemory(0);
}

// FUNCTION: 0x005D33B0
inline int IRoomLayout::GetState()
{
    return requestedState;
}

// FUNCTION: 0x005D33C0
inline bool IRoomLayout::IsLoadPending()
{
    return loadState == 0;
}

// FUNCTION: 0x005D33D0
inline int CRoom::GetIndex()
{
    return index;
}

// FUNCTION: 0x005D33E0
inline float CRoom::GetDarknessLevel()
{
    return darknessLevel;
}

// FUNCTION: 0x005D33F0
inline int *CRoom::GetModelPlacements()
{
    return reinterpret_cast<int *>(&modelPlacements);
}

// FUNCTION: 0x005D3400
inline int CRoom::GetModelPlacementCount()
{
    return modelPlacements.count;
}

// FUNCTION: 0x005D3430
void CRoom::CountModelUses(void *counts)
{
    EC::ModelPlacementArray *placements = ModelPlacementsOf(this);
    EC::ModelPlacement *data = static_cast<EC::ModelPlacement *>(placements->Data());
    if (placements->count > 0)
    {
        EC::ModelPlacement *placement = data;
        GraphicsStructures::ObjectParams *params = &placement->objectParams;
        unsigned int remaining = placements->count;
        do
        {
            ECBase::ECString &name = params->name;
            if (!name.empty())
            {
                Graphics::IBaseObject *object =
                    static_cast<Graphics::IBaseObject *>(GraphicsStructures::GetManager()->CreateObject(params));
                if (object != 0)
                {
                    {
                        RoomModelUse key;
                        key.name = name;
                        static_cast<volatile unsigned int &>(key.renderableNodes) = object->GetRenderableNodeCount();
                        static_cast<volatile int &>(key.primitives) = object->SumNodeBatchPrimitiveCounts();
                        RoomModelCounts &modelCounts = *static_cast<RoomModelCounts *>(counts);
                        int &previousCount = modelCounts[key];
                        int &count = modelCounts[key];
                        count = previousCount + 1;
                    }
                    delete object;
                }
            }
            ++placement;
            params = &placement->objectParams;
            --remaining;
        } while (remaining != 0);
    }
}

// From src/World/0x005D3560_EC_ModelPlacementArray_SetSize.cpp
// FUNCTION: 0x005D3560
void EC::ModelPlacementArray::SetSize(unsigned int count)
{
    if (count == 0)
    {
        if (base != 0)
        {
            delete[] base;
            base = 0;
            unk8 = 0;
        }
    }
    else if (count > (unsigned int)unk8)
    {
        SetCapacity(count);
    }
    unk4 = count;
}

// FUNCTION: 0x005D35C0
CRoom::CRoom(int index, int roomNumber)
    : pendingEvent(0, 0), objectTasks(0), rimName(), unk314(0), unk318(1.0f), index(index), pendingObjects(0),
      modelPlacements(0)
{
    appliedDarkness = -1.0f;
    roomId = roomNumber;
    objectsPending = 0;
    shown = 1;
    loadingInBackground = 0;
    ResetDarkness(darknessFade);
    seenState = 0;
    loadState = 2;
    darknessLevel = 0.0f;
    requestedState = 3;
    modelHandles = 0;
    fadeEnabled = 1;
    rimName = "";
}

extern const unsigned int DAT_00AF046C;

// The exe calls these out of line.
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type); // 0x0063D330

template __declspec(noinline) void std::vector<int>::resize(size_type); // 0x005AE960

template __declspec(noinline) void std::vector<GraphicsStructures::Object *>::resize(size_type); // 0x005AE960

namespace Gff4
{
inline __declspec(noinline) float *CopyFloatVector3(float *__restrict dst, const void *base, int offset)
{
    const float *src = reinterpret_cast<const float *>(static_cast<const char *>(base) + offset);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    return dst;
}

} // namespace Gff4

inline __declspec(noinline) void *Gff4::StructReader::ReadFloatVector3(void *outVector3, const void *valueRef,
                                                                       const float *defaultValue)
{
    if (valueRef != 0)
    {
        unsigned int local[2];
        unsigned int *p = GetQword_0x0(local);
        ImageHeader *header = reinterpret_cast<ImageHeader *>(*p);
        const char *base = reinterpret_cast<const char *>(header) + header->dataBase;
        const Field *field = static_cast<const Field *>(valueRef);
        int offset = dataPtr + field->offset - base;
        CopyFloatVector3(static_cast<float *>(outVector3), base, offset);
        return outVector3;
    }
    static_cast<float *>(outVector3)[0] = defaultValue[0];
    static_cast<float *>(outVector3)[1] = defaultValue[1];
    static_cast<float *>(outVector3)[2] = defaultValue[2];
    return outVector3;
}

inline __declspec(noinline) void *Gff4::StructReader::ReadFloatVector3ById(void *outVector3, int fieldId,
                                                                           const float *defaultValue)
{
    TemplateView buf;
    ReadFloatVector3(outVector3, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return outVector3;
}

// FUNCTION: 0x005D3750
bool CRoom::LoadRml(const CResRef &filename, void *owner)
{
    EC::ChunkManager *chunks = static_cast<EC::ChunkManager *>(owner);
    if (rmlLoaded)
        return true;
    if (!filename.IsNotEmpty())
        return false;
    ResRef *fileName = const_cast<CResRef &>(filename);
    Gff4::ListReader placements;
    Resources res = Resources::Find(ECBase::ECString(fileName->ToCString()), DAT_00AF046C);
    if (!res.resource)
        return false;
    unsigned int size = res.Size();
    Gff4::ImageView image(res.Data(), size);
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    {
        Math::Vector4f zero(0.0f, 0.0f, 0.0f);
        Math::Vector4f pos;
        _mm_store_ps(
            &positionX,
            static_cast<Math::Vector4f *>(root.ReadFloatVector3ById(&pos, Gff4::FieldId::Position, &zero.x))->v);
    }
    {
        Math::Vector4f identity(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f rotation;
        Math::Vector4f *rot = static_cast<Math::Vector4f *>(
            root.ReadFloatVector4ById(&rotation, Gff4::FieldId::Orientation, static_cast<void *>(&identity)));
        rotationX = rot->x;
        rotationY = rot->y;
        rotationZ = rot->z;
        rotationW = rot->w;
    }
    if (chunks)
    {
        Math::Vector4f lo, hi;
        chunks->GetRoomBoundsMin(&lo, roomId);
        chunks->GetRoomBoundsMax(&hi, roomId);
        SetBounds(&lo, &hi);
        Math::Vector4f sum;
        sum.v = _mm_add_ps(lo.v, hi.v);
        Math::Vector4f center;
        _mm_store_ps(&layoutBoundsCenter.x,
                     static_cast<Math::Vector4f *>(Vector3::DivideScalar(&center, &sum, 2.0f))->v);
    }
    unsigned char byteDefault = 1;
    Gff4::Field *shadowField = root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomDynShadowEnabled);
    dynShadowEnabled = static_cast<signed char>(root.ReadByte(shadowField, &byteDefault)) > 0;
    if (root.GetTemplateView().FindFieldById(Gff4::FieldId::DynamicShadowVectorGame))
    {
        const Math::Vector4f *unit = Math::Vector4f::UnitZW();
        Math::Vector4f fallback(-unit->x, -unit->y, -unit->z, unit->w);
        Math::Vector4f dir;
        dynShadowDirection = *static_cast<Math::Vector4f *>(
            root.ReadFloatVector4ById(&dir, Gff4::FieldId::DynamicShadowVectorGame, &fallback.x));
    }
    else
    {
        root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomDynShadowDirection);
        const Vector3 *unit = (Vector3 *)&Vector3f::UnitZ();
        Math::Vector4f fallback(-unit->x, -unit->y, -unit->z);
        Vector3 direction;
        root.ReadFloatVector3ById(&direction, Gff4::FieldId::EnvRoomDynShadowDirection, &fallback.x);
        dynShadowDirection = Math::Vector4f(direction.x, direction.y, direction.z, 0.0f);
    }
    {
        root.ReadListById(&placements, Gff4::FieldId::EnvRoomModelList);
        unsigned int count = placements.first ? *placements.first : 0;
        modelPlacements.SetSize(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::StructReader item = placements.GetStructElement(i);
            ReadModelPlacement(&item, static_cast<EC::ModelPlacement *>(modelPlacements.GetAt(i)));
        }
    }
    ECBase::ECDynArray<GraphicsStructures::Object *> *objects = GetSceneObjectVector();
    unsigned int placementCount = modelPlacements.count;
    objects->resize(placementCount);
    NoOp();
    {
        Gff4::StructReader::ListPointer list;
        {
            Gff4::StructReader::ListPointer tmp;
            root.MakeListReader(&tmp, root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomVisibilityList));
            list = tmp;
        }
        unsigned int count = ListPointerCount(list);
        visibilityList.resize(count);
        if (count > 0)
        {
            const void *src = list.data + list.offset + sizeof(unsigned int);
            memcpy(visibilityList.Begin(), src, count * sizeof(unsigned int));
        }
    }
    {
        Gff4::StructReader::ListPointer list;
        {
            Gff4::StructReader::ListPointer tmp;
            root.MakeListReader(&tmp, root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomConnectivityList));
            list = tmp;
        }
        unsigned int count = ListPointerCount(list);
        connectivityList.resize(count);
        if (count > 0)
        {
            const void *src = list.data + list.offset + sizeof(unsigned int);
            memcpy(connectivityList.Begin(), src, count * sizeof(unsigned int));
        }
    }
    {
        Gff4::StructReader::ListPointer list;
        {
            Gff4::StructReader::ListPointer tmp;
            root.MakeListReader(&tmp, root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvRoomLightVisList));
            list = tmp;
        }
        unsigned int count = ListPointerCount(list);
        lightVisList.resize(count);
        if (count > 0)
        {
            const void *src = list.data + list.offset + sizeof(int);
            memcpy(lightVisList.Begin(), src, count * sizeof(int));
        }
    }
    byteDefault = 0;
    Gff4::Field *fogEnabled = root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvFogEnabled);
    if (root.ReadByte(fogEnabled, &byteDefault))
    {
        Math::Vector4f black(0.0f, 0.0f, 0.0f);
        Math::Vector4f color;
        root.ReadFloatVector3(&color, root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvFogColor), black);
        SetFogColor(color);
        Vector3 fog;
        fog.x = 0.0f;
        {
            Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvFogMinDistance);
            fog.x = root.ReadFloat(field, &fog.x);
        }
        SetFogMinDistance(fog.x);
        fog.x = 0.0f;
        {
            Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvFogMaxDistance);
            fog.x = root.ReadFloat(field, &fog.x);
        }
        SetFogMaxDistance(fog.x);
        fog.x = 0.0f;
        {
            Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvFogMaxIntensity);
            fog.x = root.ReadFloat(field, &fog.x);
        }
        SetFogMaxIntensity(fog.x);
    }
    rmlLoaded = true;
    return true;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
GraphicsStructures::SpeedTreeForest *CRoom::GetCollisionTreeForest()
{
    return 0;
}

GraphicsStructures::SpeedTreeForest *CRoom::GetPlainTreeForest()
{
    return 0;
}

bool CRoom::IsLoaded()
{
    return true;
}

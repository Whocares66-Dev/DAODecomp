// The original translation unit of the object 0x005C8210..0x005CA610 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Math/CollisionOutputParameter.h"
#include "EC/ChunkManager.h"
#include "GameModeLoadingState.h"
#include "EC/CExteriorChunk.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "ILayoutPolicy.h"
#include "CResRef.h"
#include "EC/ChunkViewer.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "FixedArray.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "Stub.h"
#include "AtmosphereSky.h"
#include "Math/Float4.h"
#include "CRoom.h"
#include "ECMemory/Pools.h"
#include "IGUISystem.h"
#include "LodManager.h"
#include "Graphics/ICamera.h"
#include <math.h>

extern const double DAT_00AFFF78;

extern ECBase::ECString g_emptyString;

int g_chunkTeleportLoading;

namespace SpeedTree
{
void __cdecl SetAllocator();

}

namespace EC
{
void GetRoomResourceSizes(int mode, void *name, bool layoutChunk, int *size, int *gpuSize);

}

EC::ChunkManager *EC::ChunkManager::s_instance;

unsigned int EC::ChunkManager::s_globalFlags;

const double EC::ChunkManager::s_viewerJumpDistanceSquared = 900.0;

static __forceinline IRoomLayout *&RoomRef(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return FixedArray<IRoomLayout *>::s_default;
    return static_cast<IRoomLayout **>(rooms.data)[i];
}

template <> inline __declspec(noinline) void std::vector<EC::ChunkViewer *>::push_back(EC::ChunkViewer *const &val)
{
    this->insert(this->end(), val);
}

template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

static __forceinline Graphics::IBaseObject *CreateSkydome(const ECBase::ECString &modelName,
                                                          const ECBase::ECString &objectName)
{
    GraphicsStructures::GraphicsStructuresManager *manager = GraphicsStructures::GraphicsStructuresManager::Get();
    return static_cast<Graphics::IBaseObject *>(manager->CreateObjectFromArgs(
        const_cast<ECBase::ECString *>(&modelName), const_cast<ECBase::ECString *>(&objectName), -1, -1, 0,
        &g_emptyString, &g_emptyString));
}

#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>

extern int g_graphicsDetailLevel;

extern void *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;

typedef ResourceMap::_Mybase ResourceTree;

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferEffect *>::~ECDynArray()
{
}

template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();

static __forceinline Renderer::FrameBufferResource *FindResourceByName(Renderer::FrameBufferEffect *effect,
                                                                       const ECBase::ECString &name)
{
    return effect->FindResource(&name);
}

// FUNCTION: 0x005C8210
EC::CExteriorChunk *EC::ChunkManager::NewExteriorChunk(int id, int cellIndex, const ECBase::ECString &name)
{
    EC::CExteriorChunk *chunk = new EC::CExteriorChunk(id, cellIndex, name);
    if (chunk != 0)
    {
        chunk->chunkManager = this;
        chunk->EnsureFrameBufferEffects();
        return chunk;
    }
    return 0;
}

// From src/World/0x005C82C0_EC_ChunkManager_LoadLayoutChunk.cpp
// FUNCTION: 0x005C82C0
void EC::ChunkManager::LoadLayoutChunk()
{
    if (layoutChunk != 0)
    {
        layoutChunk->Unload(this, false);
        scene->RemoveLayoutObjects(layoutChunk);
        if (layoutChunk != 0)
        {
            delete layoutChunk;
        }
        layoutChunk = 0;
    }
    ECBase::ECString *name = &layoutName;
    CExteriorChunk *p = NewExteriorChunk(-3, -1, *name);
    if (p != 0)
    {
        ECBase::ECString s = *name + L".rim";
        int st = ECResMan::Manager()->GetRimLoadState(&s);
        int c, d;
        if (st == 2 ? true
                    : (d = p->poolIds[2], c = p->poolIds[0], ECResMan::Manager()->LoadRim(&s, true, 0, 0, -1, c, d)))
        {
            p->LoadRml(this);
            p->BuildTreeForests(this);
            if (p->loadState != 3)
            {
                layoutChunk = p;
                p->BuildVisibilityMasks(0);
            }
            else
            {
                delete p;
                return;
            }
        }
        else
        {
            delete p;
            return;
        }
    }
}

// FUNCTION: 0x005C8410
void __cdecl EC::ChunkManager::SetGlobalFlags(unsigned int bits)
{
    s_globalFlags |= bits;
}

// FUNCTION: 0x005C8420
void __cdecl EC::ChunkManager::ClearGlobalFlags(unsigned int bits)
{
    s_globalFlags &= ~bits;
}

// FUNCTION: 0x005C8430
void EC::ChunkManager::UpdateRoomState(IRoomLayout *room, ChunkViewer **, int)
{
    int state = 1;
    if (listener4E4 != 0)
    {
        listener4E4->Decide(reinterpret_cast<Layout *>(this), 0, reinterpret_cast<Chunk *>(room), &state);
    }
    room->SetState(state, this, 0);
}

// FUNCTION: 0x005C8520
void EC::ChunkManager::RemakeTreeBounds()
{
    int i = 0;
    int count = GetRoomCount();
    if (0 < count)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(i);
            if (room != 0)
            {
                GraphicsStructures::SpeedTreeForest *forest = room->GetCollisionTreeForest();
                if (forest != 0)
                    forest->RemakeBounds();
                forest = room->GetPlainTreeForest();
                if (forest != 0)
                    forest->RemakeBounds();
            }
            ++i;
            count = GetRoomCount();
        } while (i < count);
    }
}

// FUNCTION: 0x005C8670
void EC::ChunkManager::Unload()
{
    if (flag510)
    {
        if (speedTreeWind != 0)
        {
            scene->speedTreeWorld->SetWind(0);
            GraphicsStructures::CSpeedTreeWind *wind = speedTreeWind;
            if (wind != 0)
            {
                delete wind;
            }
            speedTreeWind = 0;
        }
        Graphics::IBaseObject *skydome = scene538;
        if (skydome != 0)
        {
            scene->RemoveObject(skydome, false);
            skydome = scene538;
            if (skydome != 0)
            {
                delete skydome;
            }
            scene538 = 0;
        }
        IRoomLayout *chunk = layoutChunk;
        if (chunk != 0)
        {
            chunk->Unload(this, false);
            scene->RemoveLayoutObjects(layoutChunk);
            chunk = layoutChunk;
            if (chunk != 0)
            {
                delete chunk;
            }
            layoutChunk = 0;
        }
        for (unsigned int i = 0; i < rooms.count; ++i)
        {
            if (RoomRef(rooms, i) != 0)
            {
                // Reload the array bounds before invoking the room callback.
                _ReadWriteBarrier();
                RoomRef(rooms, i)->Unload(this, false);
                scene->RemoveLayoutObjects(RoomRef(rooms, i));
            }
        }
        rooms.DeleteAll();
        if (f534 != 0)
        {
            delete f534;
            f534 = 0;
        }
        if (listener4E4 != 0)
        {
            delete listener4E4;
            listener4E4 = 0;
        }
        flag510 = false;
    }
}

// From src/World/0x005C8830_EC_ChunkManager_LoadWind.cpp
// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    if (!s2c.empty())
    {
        scene->EnableSpeedTreeWorld(true);
        GraphicsStructures::SpeedTreeWorld *world = scene->speedTreeWorld;
        if (speedTreeWind != 0)
        {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind *w =
            (GraphicsStructures::CSpeedTreeWind *)GraphicsStructures::CSpeedTreeWind::Create((void *)5);
        bool ok = w->LoadWnd(&s2c);
        if (ok)
        {
            speedTreeWind = w;
            world->SetWind(w);
            return;
        }
        scene->EnableSpeedTreeWorld(false);
        if (w != 0)
        {
            delete w;
        }
        return;
    }
    scene->EnableSpeedTreeWorld(false);
}

// FUNCTION: 0x005C88E0
void EC::ChunkManager::LoadSkydome()
{
    if (scene538 == 0)
    {
        const ECBase::ECString &modelName = s10;
        if (modelName.empty())
            return;
        scene538 = CreateSkydome(modelName, L"Skydome");
        if (scene538 != 0)
        {
            scene538->SetFlagBits(0x1000);
            scene->AddObject(scene538, true);
        }
    }
}

// FUNCTION: 0x005C8D10
IRoomLayout *EC::ChunkManager::NewRoom(int index, int roomId)
{
    ECBase::ECString name;
    ECBase::ECString &resourceName = GetRoomName(index);
    ECBase::ECString::Format(&name, L"%ls[0]", resourceName.c_str());
    int size;
    int gpuSize;
    GetRoomResourceSizes(0, &resourceName, roomId == -3, &size, &gpuSize);
    int poolId;
    int gpuPoolId;
    ECMemory::AllocateSubPools(size, gpuSize, &poolId, &gpuPoolId, &name);
    IRoomLayout *room = new CRoom(index, roomId);
    if (room != 0)
    {
        room->poolIds[0] = poolId;
        room->poolIds[2] = gpuPoolId;
        room->chunkManager = this;
        room->EnsureFrameBufferEffects();
    }
    return room;
}

// From src/World/0x005C8E50_EC_ChunkManager_LoadExteriorChunks.cpp
// FUNCTION: 0x005C8E50
void EC::ChunkManager::LoadExteriorChunks()
{
    if (listener4E4)
    {
        delete listener4E4;
    }
    listener4E4 = 0;
    int iVar2 = ia4;
    int iStack_4 = ia0;
    if (iVar2 > 0 && iStack_4 > 0)
    {
        FixedArray<IRoomLayout *> *roomSlots = &this->rooms;
        roomSlots->Resize(iStack_4 * iVar2);
        if (iStack_4 > 0)
        {
            for (int y = 0; y < iStack_4; ++y)
            {
                for (int iStack_c = 0; iStack_c < iVar2; ++iStack_c)
                {
                    unsigned int key = y * iVar2 + iStack_c;
                    int roomId = GetRoomIdOfCell(key);
                    if (roomId >= 0)
                    {
                        const ECBase::ECString &name = GetRoomName(roomId);
                        EC::CExteriorChunk *ch = NewExteriorChunk(roomId, key, name);
                        if (ch == 0)
                            break;
                        ch->BuildVisibilityMasks(0);
                        ch->LoadTiles(this);
                        if (ch->loadState != 3)
                        {
                            IRoomLayout **slot = key >= roomSlots->count ? &FixedArray<IRoomLayout *>::s_default
                                                                         : roomSlots->Data() + key;
                            *slot = ch;
                        }
                        else
                        {
                            delete ch;
                            IRoomLayout **slot = key >= roomSlots->count ? &FixedArray<IRoomLayout *>::s_default
                                                                         : roomSlots->Data() + key;
                            *slot = 0;
                        }
                    }
                }
            }
        }
    }
}

// From src/World/0x005C8F90_EC_ChunkManager_LoadInteriorRooms.cpp
// FUNCTION: 0x005C8F90
void EC::ChunkManager::LoadInteriorRooms()
{
    if (listener4E4 != 0)
    {
        delete listener4E4;
    }
    listener4E4 = (ILayoutPolicy *)ILayoutPolicy::Create(4, 20.0, 120.0);
    unsigned int count = this->GetRoomCount();
    if (count > 0)
    {
        if (rooms.count > 0)
        {
            rooms.DeleteAll();
        }
        rooms.Resize(count);
        for (unsigned int key = 0; key < count; ++key)
        {
            int roomId = GetRoomIdOfCell(key);
            IRoomLayout *room = NewRoom(key, roomId);
            if (room != 0)
            {

                room->SetName(GetRoomName(roomId));
                ECBase::ECString filename = GetRoomName(roomId) + L".rml";
                room->LoadRml(filename, this);
                if (room->loadState != 3)
                {
                    RoomRef(rooms, key) = room;
                }
                else
                {
                    delete room;
                }
            }
        }
        BuildRoomMasks();
        layoutChunk = 0;
    }
    else
    {
        layoutChunk = 0;
    }
}

// FUNCTION: 0x005C9170
bool EC::ChunkManager::HasPendingRooms()
{
    mutex4B0.Lock(-1);
    bool result = !field4D0.empty();
    mutex4B0.Unlock();
    return result;
}

namespace Renderer
{
bool __cdecl FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect);

}

// The executable labels this raw array accessor std::vector<?>::begin.

namespace Renderer
{
bool __cdecl FBParseAssignment(wchar_t *name, FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line);

} // namespace Renderer

#include "Renderer/FrameBufferResource.h"

typedef WStringMap<Renderer::FrameBufferResource *> RMap;

// Begin with the empty case first (the branch order here: jne to the begin()
// path).
static __forceinline void BeginE(RMap &m, RMap::Iterator &it)
{
    if (m.map.empty())
        it.valid = false;
    else
    {
        it.it = m.map.begin();
        it.valid = true;
    }
}

// FUNCTION: 0x005C92B0
void EC::ChunkManager::RemovePendingRoom(void *room)
{
    mutex4B0.Lock(-1);
    field4D0.RemoveValue(static_cast<IRoomLayout *>(room)->roomId);
    mutex4B0.Unlock();
}

// FUNCTION: 0x005C9690
void EC::ChunkManager::Initialize(Graphics::ISceneInstance *scene)
{
    EclipseGame *game = EclipseGame::Get();
    unsigned char enabled = game->f258;
    f561 = enabled;
    this->scene = scene;
    s_instance = this;
    viewers.ReserveIfAboveSize(3);
    field4F8.ReserveIfAboveSize(2);
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&field520.x, _mm_load_ps(&zero.x));
    listener4E4 = 0;
    reinterpret_cast<GameModeLoadingState *>(this->scene)->SetGameLoadStep(reinterpret_cast<int>(this));
    int type = layoutType;
    if (type == 1)
    {
        SpeedTree::SetAllocator();
        f534 = new GraphicsStructures::SpeedTreeLibrary();
        LoadExteriorChunks();
    }
    else
    {
        LoadInteriorRooms();
    }
    this->scene->umbraScene->cutoffEnabled = b74;
    flag510 = true;
}

template __declspec(noinline) bool std::vector<EC::ChunkViewer *>::empty() const;

// FUNCTION: 0x005C97F0
void EC::ChunkManager::SetViewer(ChunkViewer *viewer)
{
    if (!f581 && g_clientExoApp->GetGameMode() == 0 && !viewers.empty())
    {
        Math::Vector4f next;
        Math::Vector4f previous;
        next.x = viewer->position.x;
        next.y = viewer->position.y;
        next.z = viewer->position.z;
        const Math::Vector4f *oldPosition = &(*static_cast<ChunkViewer **>(viewers.At(0)))->position;
        previous.x = oldPosition->x;
        previous.y = oldPosition->y;
        previous.z = oldPosition->z;
        float distanceSquared = Math::Vector4f::DistanceSquared(&next, &previous);
        if (s_viewerJumpDistanceSquared < distanceSquared)
        {
            f583 = false;
            f581 = true;
            g_chunkTeleportLoading = 1;
            f584 = false;
            f582 = g_clientExoApp->pausedFlag.Get();
            g_clientExoApp->SetPaused(true, false);
        }
    }
    viewers.Clear(false);
    viewers.push_back(viewer);
}

static __forceinline EC::ChunkViewer **FirstViewer(ECBase::ECDynArray<EC::ChunkViewer *> &viewers)
{
    if (viewers.size() != 0)
    {
        return &viewers.front();
    }
    return 0;
}

// FUNCTION: 0x005C9900
void EC::ChunkManager::UpdateRoomStates()
{
    unsigned int count = viewers.size();
    EC::ChunkViewer **viewerData = FirstViewer(viewers);
    field4F8.Clear(false);
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::ChunkViewer *viewer = viewerData[i];
        if (viewer->active)
        {
            field4F8.push_back(viewer);
            viewer->Update(this);
        }
    }

    count = field4F8.size();
    unsigned int roomCount = rooms.Size();
    unsigned int j = 0;
    IRoomLayout **roomData = rooms.GetData();
    EC::ChunkViewer **activeData = FirstViewer(field4F8);
    for (; j < roomCount; ++j)
    {
        IRoomLayout *room = roomData[j];
        if (room != 0 && room->loadState != 3)
        {
            UpdateRoomState(room, activeData, count);
        }
    }
}

static __forceinline void AppendPendingRoom(ECBase::ECDynArray<unsigned int> &pendingRooms, unsigned int roomId)
{
    if (pendingRooms.IndexOf(roomId) == -1)
    {
        pendingRooms.push_back(roomId);
    }
}

// FUNCTION: 0x005C9A50
void EC::ChunkManager::AddPendingRoom(void *room)
{
    mutex4B0.Lock(-1);
    AppendPendingRoom(field4D0, static_cast<IRoomLayout *>(room)->roomId);
    mutex4B0.Unlock();
}

// From src/World/0x005C9FD0_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005C9FD0
EC::ChunkManager::ChunkManager()
    : mutex4B0(true, 0), field4D0(0), scene(0), listener4E4(0), viewers(0), field4F8(0), f508(0), f50C(0),
      flag510(false), field520(0, 0, 0), layoutChunk(0), f534(0), scene538(0), speedTreeWind(0), f540(0),
      streamPoint(0, 0, 0), useViewers(true), f561(false), lodPosition(0, 0, 0), f580(false), f581(false), f582(0),
      f583(false), f584(false)
{
}

// FUNCTION: 0x005CA100
void *EC::ChunkManager::GetLayoutChunk()
{
    return layoutChunk;
}

// From src/World/0x005CA110_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005CA110
EC::ChunkManager::~ChunkManager()
{
    bool loaded = flag510;
    if (loaded)
    {
        Unload();
    }
}

extern "C" unsigned long __stdcall GetTickCount();

extern LodManager g_lodManager;

namespace AreaLayout
{
namespace Update
{
bool s_treeUpdateEnabled = true;

}

} // namespace AreaLayout

static __forceinline EC::ITimer *GetGameTimer(EclipseGame *game)
{
    return game->timerB4;
}

template <> inline __declspec(noinline) EC::ChunkViewer **ECBase::ECDynArray<EC::ChunkViewer *>::Begin()
{
    if (!this->empty())
        return &this->front();
    return 0;
}

// FUNCTION: 0x005CA1B0
void EC::ChunkManager::Update()
{
    s_instance = this;
    const unsigned int now = GetTickCount();
    const unsigned int elapsedMs = now - f540;
    const float dt = (elapsedMs * 0.001f) > 0.1f ? 0.1f : (elapsedMs * 0.001f);
    f540 = now;
    if (!flag510 || !AreaLayout::Update::s_treeUpdateEnabled)
        return;

    if (f534)
    {
        f534->UpdateModels();
        if (!g_clientExoApp->pausedFlag.Get())
        {
            if (EclipseGame::Get())
            {
                f534->UpdateWinds(GetGameTimer(EclipseGame::Get())->GetDeltaSeconds());
            }
            else
            {
                f534->UpdateWinds(dt);
            }
        }
    }

    if (!f580)
    {
        const Math::Vector4f *point = &streamPoint;
        Math::Vector4f previousPosition(point->x, point->y, point->z);
        if (useViewers)
        {
            ChunkViewer **list = viewers.Begin();
            unsigned int count = viewers.InlineSize();
            for (unsigned int i = 0; i < count; ++i)
            {
                if (list[i]->active)
                {
                    streamPoint.v = list[i]->position.v;
                    break;
                }
            }
        }
        else
        {
            Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
            if (camera)
                camera->GetPosition(&streamPoint.x);
        }
        if (!f581 && !g_clientExoApp->GetGameMode() &&
            Math::Vector4f::DistanceSquared(&previousPosition, &streamPoint) > s_viewerJumpDistanceSquared)
        {
            f583 = false;
            f581 = true;
            g_chunkTeleportLoading = 1;
            f584 = false;
            f582 = g_clientExoApp->pausedFlag.Get();
            g_clientExoApp->SetPaused(true, false);
        }
    }

    IRoomLayout **roomList = rooms.GetData();
    unsigned int count = rooms.Size();
    if (!count)
        return;

    for (unsigned int i = 0; i < count; ++i)
    {
        IRoomLayout *room = roomList[i];
        if (room)
            room->Update(dt, this);
    }

    if (f508)
    {
        int state;
        for (unsigned int i = 0; i < count; ++i)
        {
            IRoomLayout *room = roomList[i];
            if (room && room->loadState != 3)
            {
                f508->Decide(reinterpret_cast<Layout *>(this), 0, reinterpret_cast<Chunk *>(room), &state);
                room->SetState(state, this, 0);
            }
        }
    }
    else if (f50C)
    {
        int state = 0;
        for (unsigned int i = 0; i < count; ++i)
        {
            IRoomLayout *room = roomList[i];
            if (room && room->loadState != 3)
            {
                f50C->Update(this);
                f50C->DecideRoomState(this, room, &state);
                if (state)
                    room->SetState(state, this, 0);
            }
        }
    }
    else
    {
        UpdateRoomStates();
    }

    if (f581)
    {
        if (!f584)
        {
            g_lodManager.Update(1000.0f);
            f584 = true;
        }
        const unsigned char lodPending = static_cast<unsigned char>(g_lodManager.updatePending);
        const int pending = lodPending > CountPendingRooms() ? static_cast<unsigned char>(g_lodManager.updatePending)
                                                             : CountPendingRooms();
        if (!f583 && pending > 0)
        {
            g_clientExoApp->guiSystem->ShowScene(0x21);
            f583 = true;
        }
        if (!pending)
        {
            f581 = false;
            g_chunkTeleportLoading = 0;
            if (f583)
            {
                g_clientExoApp->guiSystem->CloseScene(0x21);
                f583 = false;
            }
            if (!f582)
                g_clientExoApp->SetPaused(false, false);
        }
    }
}

// FUNCTION: 0x005CA590
void EC::ChunkManager::LoadStatic(const Math::Vector4f &viewPoint)
{
    if (flag510 == 1)
    {
        LoadSkydome();
        LoadWind();
        if (layoutType == 1)
        {
            LoadTrees();
            LoadLayoutChunk();
            unsigned int i;
            memset(&i, 0, sizeof(i));
            while (i < rooms.count)
            {
                IRoomLayout **slot = &rooms.Data()[i];
                if (*slot != 0)
                {
                    static_cast<CExteriorChunk *>(*slot)->BuildTreeForests(this);
                }
                ++i;
            }
        }
        streamPoint.v = viewPoint.v;
        Update();
    }
}

// FUNCTION: 0x005CF920
void *EC::ChunkManager::GetTreeController(int index)
{
    if (index <= i84 && arr80 != 0)
    {
        return arr80 + index;
    }
    return &g_emptyString;
}

// FUNCTION: 0x005CF950
void __thiscall EC::ChunkManager::SetChunkSize(float width, float height)
{
    static float s_minChunkExtent = 32.0f;
    fa8 = width;
    fac = height;
    float r = (height < width) ? width : height;
    width = r;
    float m = (width > s_minChunkExtent) ? width : s_minChunkExtent;
    width = m;
    fb0 = width * DAT_00AFFF78;
}

// FUNCTION: 0x005CFB70
void EC::ChunkManager::SetAtmosphere(void *src)
{
    liveAtmosphere.AtmosphereConstants::operator=(*static_cast<AtmosphereConstants *>(src));
    liveAtmosphere.dirty = 1;
    reinterpret_cast<AtmosphereSky &>(liveAtmosphere).Recompute(this, 0.0f, 1.0003f, 2.545e25f, 0.0035f);
}

// From src/World/0x005CFBD0_EC_ChunkManager_ResetAtmosphere.cpp
// FUNCTION: 0x005CFBD0
void EC::ChunkManager::ResetAtmosphere()
{
    SetAtmosphere(&this->areaAtmosphere);
}

// FUNCTION: 0x005CFD60
void EC::ChunkManager::ReadGlobalWindName(Gff4::StructReader *gff)
{
    typedef ECBase::ECString (Gff4::StructReader::*ReadString)(unsigned int, const ECBase::ECString &);
    ReadString read = reinterpret_cast<ReadString>(&Gff4::StructReader::ReadWStringById);
    s2c = (gff->*read)(0xbd3, ECBase::ECString());
}

// FUNCTION: 0x005CFED0
void EC::ChunkManager::ReadTreeControllers(Gff4::StructReader *reader)
{
    struct __declspec(align(16)) Workspace
    {
        Math::Vector4f out;
        union Storage {
            unsigned int readerStorage[sizeof(Gff4::StructReader) / sizeof(unsigned int)];
            struct
            {
                float x, y, z, w;
            } defaults;
        } storage;
        Gff4::ListReader list;
        Gff4::TemplateView view;
    } work;

    reader->ReadList(&work.list, reader->GetTemplateView(work.storage.readerStorage)->FindFieldById(0xd1b));
    unsigned int *listData = work.list.first;
    if (listData != 0)
    {
        unsigned int count = *listData;
        if (count != 0)
        {
            i84 = count;
            ECBase::ECString *controllers = new ECBase::ECString[count];
            arr80 = controllers;
            int i = 0;
            if (i < i84)
            {
                const wchar_t *empty = 0;
                int offset = 0;
                do
                {
                    typedef Gff4::StructReader *(Gff4::ListReader::*ReadElement)(void *, unsigned int);
                    ReadElement read = reinterpret_cast<ReadElement>(&Gff4::ListReader::GetStructElement);
                    (work.list.*read)(work.storage.readerStorage, i);
                    Gff4::StructReader *element = reinterpret_cast<Gff4::StructReader *>(work.storage.readerStorage);
                    Gff4::Field *field = element->GetTemplateView(&work.out)->FindFieldById(0xd19);
                    const wchar_t *name = static_cast<const wchar_t *>(element->ReadStringPtr(field, &empty));
                    arr80[offset].Assign(name);
                    ++offset;
                    ++i;
                } while (i < i84);
            }
        }
    }
    if (reader->GetTemplateView(work.storage.readerStorage)->FindFieldById(0xd31) != 0)
    {
        work.storage.defaults.x = 0.0f;
        work.storage.defaults.y = 0.0f;
        work.storage.defaults.z = 0.0f;
        work.storage.defaults.w = 1.0f;
        reader->ReadFloatVector4(&work.out, reader->GetTemplateView(&work.view)->FindFieldById(0xd31),
                                 &work.storage.defaults);
        v90 = work.out;
    }
}

// Reuse aligned storage across the reader, vector, and fallback-color phases.
struct __declspec(align(16)) AtmosphereReadWorkspace
{
    union {
        unsigned int readerStorage[sizeof(Gff4::StructReader) / sizeof(unsigned int)];
        struct
        {
            float x, y, z, w;
        } defaultColor;
    };
    Math::Float4 a;
    Math::Float4 b;
    int view[4];
};

// FUNCTION: 0x005D00B0
void EC::ChunkManager::ReadAtmosphere(Gff4::StructReader *gff)
{
    // The live constants start with the sky fields used by SetDefaults.
    reinterpret_cast<AtmosphereSky &>(liveAtmosphere).SetDefaults(0);
    AtmosphereReadWorkspace work;
    bool needsFallbackColor = true;
    Gff4::Field *field;
    field = gff->GetTemplateView(&work.b)->FindFieldById(0x57e4);
    float zero;
    if (field)
    {
        typedef void (Gff4::StructReader::*GetStructFieldVoidFn)(void *, void *);
        (gff->*reinterpret_cast<GetStructFieldVoidFn>(
                   static_cast<Gff4::StructReader (Gff4::StructReader::*)(Gff4::Field *)>(
                       &Gff4::StructReader::GetStructField)))(work.readerStorage, field);
        Gff4::StructReader &reader = *reinterpret_cast<Gff4::StructReader *>(work.readerStorage);
        zero = 0.0f;
        liveAtmosphere.m34 =
            (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57f8), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m38 =
            (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57f9), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m3c =
            (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fa), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m40 =
            (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fb), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m44 =
            (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fc), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m48 =
            (field = reader.GetTemplateView(&work.b)->FindFieldById(0x57fe), reader.ReadFloat(field, &zero));
        Math::Float4 &a = work.a;
        Math::Float4 &b = work.b;
        if (reader.GetTemplateView(&work.b)->FindFieldById(0x57f7))
        {
            a.x = 0;
            a.y = 0;
            a.z = 0;
            reader.ReadFloatVector3(&b, reader.GetTemplateView(work.view)->FindFieldById(0x57f7), &a.x);
            liveAtmosphere.m28 = b.x;
            liveAtmosphere.m2c = b.y;
            liveAtmosphere.m30 = b.z;
            needsFallbackColor = false;
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5800))
        {
            zero = 0;
            liveAtmosphere.m4c =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5800), reader.ReadFloat(field, &zero));
        }
        else
            liveAtmosphere.m4c = 1.0f;
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5801))
        {
            Math::Float4 &a = work.b;
            Math::Float4 &b = work.a;
            a.x = 0;
            a.y = 0;
            a.z = 0;
            reader.ReadFloatVector3(&b, reader.GetTemplateView(work.view)->FindFieldById(0x5801), &a.x);
            liveAtmosphere.m00 = b.x;
            liveAtmosphere.m04 = b.y;
            liveAtmosphere.m08 = b.z;
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5802))
        {
            zero = 0.0f;
            liveAtmosphere.m0c =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5802), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5803))
        {
            zero = 0.0f;
            liveAtmosphere.m10 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5803), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5805))
        {
            zero = 0;
            liveAtmosphere.m1c =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5805), reader.ReadFloat(field, &zero));
        }
        else
            liveAtmosphere.m1c = liveAtmosphere.m0c;
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5806))
        {
            zero = 0;
            liveAtmosphere.m20 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5806), reader.ReadFloat(field, &zero));
        }
        else
            liveAtmosphere.m20 = liveAtmosphere.m10;
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5807))
        {
            zero = 0.0f;
            liveAtmosphere.m24 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5807), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x5804))
        {
            zero = 0.0f;
            liveAtmosphere.m14 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x5804), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58ac))
        {
            zero = 0.0f;
            liveAtmosphere.m74 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x58ac), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58ad))
        {
            zero = 0.0f;
            liveAtmosphere.m78 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x58ad), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58ae))
        {
            zero = 0.0f;
            liveAtmosphere.m80 =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x58ae), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(work.view)->FindFieldById(0x58af))
        {
            zero = 0.0f;
            liveAtmosphere.m7c =
                (field = reader.GetTemplateView(work.view)->FindFieldById(0x58af), reader.ReadFloat(field, &zero));
        }
    }
    if (needsFallbackColor)
    {
        Math::Float4 &color = work.b;
        work.defaultColor.x = 0;
        work.defaultColor.y = 0;
        work.defaultColor.z = 0;
        work.defaultColor.w = 0;
        gff->ReadVector4ById(&color, 0xc50, &work.defaultColor);
        zero = (float)fabs(color.x) * 0.29899999499320984 + (float)fabs(color.y) * 0.5870000123977661 +
               (float)fabs(color.z) * 0.11400000005960464;
        if (zero > 0.10000000149011612)
        {
            liveAtmosphere.m28 = color.x;
            liveAtmosphere.m2c = color.y;
            liveAtmosphere.m30 = color.z;
        }
        else
        {
            liveAtmosphere.m28 = 1.0f;
            liveAtmosphere.m2c = 1.0f;
            liveAtmosphere.m30 = 1.0f;
        }
    }
    field = gff->GetTemplateView(work.view)->FindFieldById(0x5848);
    if (field)
    {
        Math::Float4 &a = work.b;
        Math::Float4 &b = work.a;
        typedef void (Gff4::StructReader::*GetStructFieldVoidFn)(void *, void *);
        (gff->*reinterpret_cast<GetStructFieldVoidFn>(
                   static_cast<Gff4::StructReader (Gff4::StructReader::*)(Gff4::Field *)>(
                       &Gff4::StructReader::GetStructField)))(work.readerStorage, field);
        Gff4::StructReader &reader = *reinterpret_cast<Gff4::StructReader *>(work.readerStorage);
        zero = 0.0f;
        liveAtmosphere.m54 =
            (field = reader.GetTemplateView(work.view)->FindFieldById(0x585c), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m58 =
            (field = reader.GetTemplateView(work.view)->FindFieldById(0x585d), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m5c =
            (field = reader.GetTemplateView(work.view)->FindFieldById(0x585e), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m60 =
            (field = reader.GetTemplateView(work.view)->FindFieldById(0x585f), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m64 =
            (field = reader.GetTemplateView(work.view)->FindFieldById(0x5860), reader.ReadFloat(field, &zero));
        a.x = 0;
        a.y = 0;
        a.z = 0;
        reader.ReadFloatVector3(&b, reader.GetTemplateView(work.view)->FindFieldById(0x5861), &a.x);
        liveAtmosphere.m68 = b.x;
        liveAtmosphere.m6c = b.y;
        liveAtmosphere.m70 = b.z;
    }
    liveAtmosphere.dirty = 1;
    areaAtmosphere.operator=(liveAtmosphere);
}

// FUNCTION: 0x005D0950
void EC::ChunkManager::ReadLightSubsets(Gff4::StructReader *reader)
{
    typedef FixedArray<unsigned int> Subset;
    Gff4::ListReader list;
    {
        Gff4::TemplateView view;
        reader->ReadList(&list, reader->GetTemplateView(&view)->FindFieldById(0xed8));
    }
    if (!list.first)
        return;
    const unsigned int subsetCount = *list.first;
    if (!subsetCount)
        return;

    unsigned int indexCount;
    {
        unsigned int fallback = 0;
        Gff4::TemplateView view;
        Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0xeda);
        indexCount = reader->ReadDword(field, &fallback);
    }
    // The subset table and all its light indices share one allocation.
    const unsigned int bytes = subsetCount * sizeof(Subset) + indexCount * sizeof(unsigned int);
    // VC8 reuses the incoming pointer slot for the allocation after the last root read.
    reader = static_cast<Gff4::StructReader *>(::operator new(bytes));
    Subset *subsets = reinterpret_cast<Subset *>(reader);
    unsigned int *nextIndex = reinterpret_cast<unsigned int *>(subsets + subsetCount);
    for (unsigned int i = 0; i < subsetCount; ++i)
    {
        Gff4::StructReader element = list.GetStructElement(i);
        Gff4::TemplateView view;
        Gff4::StructReader::ListPointer listRef;
        element.MakeListReader(&listRef, element.GetTemplateView(&view)->FindFieldById(0xed9));
        const char *base = listRef.data;
        const unsigned int offset = listRef.offset;
        const unsigned int count =
            base && offset != 0xffffffffu ? *reinterpret_cast<const unsigned int *>(offset + base) : 0;
        Subset &subset = subsets[i];
        subset.count = count;
        if (count == 0)
        {
            subset.data = 0;
            continue;
        }
        subset.data = nextIndex;
        // The values follow the list's own count word.
        for (unsigned int j = 0; j < count; ++j)
        {
            *nextIndex++ = Gff4::ReadDwordAt(listRef.data, offset + sizeof(unsigned int) + j * sizeof(unsigned int));
        }
    }
    p4a0 = reader;
    p4a4 = subsetCount;
}

// FUNCTION: 0x005D0C80
void *EC::ChunkManager::GetRoomBoundsMin(void *outVec3, int roomId)
{
    RoomBounds rb = roomBounds.MapFindValue(roomId);
    ((Vector3 *)outVec3)->CopyXYZ(&rb.minX);
    return outVec3;
}

// FUNCTION: 0x005D0D40
void *EC::ChunkManager::GetRoomBoundsMax(void *outVec3, int roomId)
{
    RoomBounds rb = roomBounds.MapFindValue(roomId);
    ((Vector3 *)outVec3)->CopyXYZ(&rb.maxX);
    return outVec3;
}

// FUNCTION: 0x005D0E00
ECBase::ECString &EC::ChunkManager::GetRoomName(int roomId)
{
    return roomBounds.MapFindValue(roomId).name;
}

// From src/World/0x005D0E20_EC_ChunkManager_GetRoomIdOfCell.cpp
// FUNCTION: 0x005D0E20
int EC::ChunkManager::GetRoomIdOfCell(int key)
{
    return roomIdOfCell.FindValue(key);
}

// FUNCTION: 0x005CFCF0 std::vector<Math::CollisionOutputParameter>::size
template std::vector<Math::CollisionOutputParameter>::size_type std::vector<Math::CollisionOutputParameter>::size()
    const;

// folded in the exe with Stub::GetDword_0x84 (0x005CF910)
unsigned int EC::ChunkManager::GetTreeControllerCount()
{
    return i84;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"

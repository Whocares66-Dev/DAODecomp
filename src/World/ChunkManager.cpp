// The original translation unit of the object 0x005C81D0..0x005CA610 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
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
#include "AtmosphereSky.h"
#include "Math/Float4.h"
#include "CRoom.h"
#include "ECMemory/Pools.h"
#include "IGUISystem.h"
#include "LodManager.h"
#include "Graphics/ICamera.h"
#include <math.h>
#include "Renderer/FrameBufferStage.h"
#include "ECBase/ECDynArray.h"
#include "CCameraFixedPolicy.h"
#include "EC/IndoorStreamPolicy.h"
#include "IAreaLayout.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Physics/IPhysicsScene.h"
#include "Core/PointerArrayOps.h"
#include "IRoomLayout.h"
#include <vector>
#include "Map.h"
#include <string>
#include "WorldDatabase.h"
#include "CCArea.h"
#include "Renderer/LightManagerDefault.h"
#include "SpeedTree.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "EC/RoomBounds.h"
#include <new>
#include "EC/RoomBoundsMap.h"
#include "Diagnostics.h"
#include "TickCount.h"
#include "Game/ScriptConstants.h"

extern ECBase::ECString g_emptyString;

int g_chunkTeleportLoading;

EC::ChunkManager *EC::ChunkManager::s_instance;

unsigned int EC::ChunkManager::s_globalFlags;

const double EC::ChunkManager::s_viewerJumpDistanceSquared = 900.0;

static inline Graphics::IBaseObject *CreateSkydome(const ECBase::ECString &modelName,
                                                   const ECBase::ECString &objectName)
{
    GraphicsStructures::GraphicsStructuresManager *manager = GraphicsStructures::GetManager();
    return manager->CreateObjectFromArgs(&modelName, &objectName, -1, -1, 0, &g_emptyString, &g_emptyString);
}

// From src/World/0x005C89B0_EC_ChunkManager_LoadTrees.cpp
// (not in ChunkManager.cpp: there the compiler sees GetTreeController's body,
// which the original's unit did not)

// From src/World/0x005C81D0_IAreaLayout_UnloadRooms.cpp
// FUNCTION: 0x005C81D0
void IAreaLayout::UnloadRooms()
{
    int index = 0;
    int count = GetRoomCount();
    if (count > 0)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(index);
            if (room != 0)
                room->Unload(this, 1);
            index = index + 1;
            count = GetRoomCount();
        } while (index < count);
    }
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
    const ECBase::ECString &name = layoutName;
    CExteriorChunk *chunk = NewExteriorChunk(-3, -1, name);
    if (chunk != 0)
    {
        ECBase::ECString rimName = name + L".rim";
        bool loaded = true;
        if (ECResMan::Manager()->GetRimLoadState(rimName) != 2)
        {
            const int gpuPool = chunk->poolIds[2];
            const int pool = chunk->poolIds[0];
            loaded = ECResMan::Manager()->LoadRim(rimName, true, 0, 0, -1, pool, gpuPool);
        }
        if (loaded)
        {
            chunk->LoadRml(this);
            chunk->BuildTreeForests(this);
            if (chunk->loadState != 3)
            {
                layoutChunk = chunk;
                chunk->BuildVisibilityMasks(0);
            }
            else
            {
                delete chunk;
                return;
            }
        }
        else
        {
            delete chunk;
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
    if (layoutPolicy != 0)
    {
        layoutPolicy->Decide(this, 0, room, &state);
    }
    room->SetState(state, this, 0);
}

// From src/Camera/0x005C8480_CCameraFixedPolicy_DistanceXY.cpp
// FUNCTION: 0x005C8480
float EC::ChunkManager::DistanceXY(const Math::Vector4f *pos, IRoomLayout *chunk)
{
    Math::Vector4f p(pos->x, pos->y, 0.0f);
    return sqrt(chunk->bounds.DistanceSquared(&p));
}

// From src/World/0x005C84D0_IAreaLayout_CountPendingRooms.cpp
// FUNCTION: 0x005C84D0
int IAreaLayout::CountPendingRooms()
{
    int pending = 0;
    for (int i = 0; i < GetRoomCount(); ++i)
    {
        IRoomLayout *room = GetRoomAtIndex(i);
        if (room && room->IsLoadPending())
            ++pending;
    }
    return pending;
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

// FUNCTION: 0x005C8600
void Core::PointerArray::DeleteAll()
{
    // All four callers pass IAreaLayout::rooms. The destructor can change the data pointer.
    FixedArray<IRoomLayout *> &rooms = static_cast<FixedArray<IRoomLayout *> &>(*this);
    for (unsigned int index = 0; index < count; ++index)
    {
        delete rooms.Data()[index];
        rooms.Data()[index] = 0;
    }
}

// FUNCTION: 0x005C8650 Core::PointerArray::Free

// FUNCTION: 0x005C8670
void EC::ChunkManager::Unload()
{
    if (initialized)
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
        Graphics::IBaseObject *skydome = skydomeObject;
        if (skydome != 0)
        {
            scene->RemoveObject(skydome, false);
            skydome = skydomeObject;
            if (skydome != 0)
            {
                delete skydome;
            }
            skydomeObject = 0;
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
            if (rooms[i] != 0)
            {
                // Reload the array bounds before invoking the room callback.
                rooms[i]->Unload(this, false);
                scene->RemoveLayoutObjects(rooms[i]);
            }
        }
        rooms.DeleteAll();
        if (speedTreeLibrary != 0)
        {
            delete speedTreeLibrary;
            speedTreeLibrary = 0;
        }
        if (layoutPolicy != 0)
        {
            delete layoutPolicy;
            layoutPolicy = 0;
        }
        initialized = false;
    }
}

// From src/World/0x005C87F0_EC_ChunkManager_BuildRoomMasks.cpp
// FUNCTION: 0x005C87F0
void EC::ChunkManager::BuildRoomMasks()
{
    const int count = rooms.count;
    for (int i = 0; i < count; ++i)
    {
        IRoomLayout *room = rooms[i];
        if (room)
            room->BuildVisibilityMasks(this);
    }
}

// From src/World/0x005C8830_EC_ChunkManager_LoadWind.cpp
// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    if (!globalWindName.empty())
    {
        scene->EnableSpeedTreeWorld(true);
        GraphicsStructures::SpeedTreeWorld *world = scene->speedTreeWorld;
        if (speedTreeWind != 0)
        {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind *w = GraphicsStructures::CSpeedTreeWind::Create(5);
        bool ok = w->LoadWnd(&globalWindName);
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
    if (skydomeObject == 0)
    {
        const ECBase::ECString &modelName = skydomeModel;
        if (modelName.empty())
            return;
        skydomeObject = CreateSkydome(modelName, L"Skydome");
        if (skydomeObject != 0)
        {
            skydomeObject->SetFlagBits(0x1000);
            scene->AddObject(skydomeObject, true);
        }
    }
}

// FUNCTION: 0x005C89B0
void EC::ChunkManager::LoadTrees()
{
    if (!speedTreeLibrary->IsAcceptingTrees())
    {
        return;
    }
    const int count = GetTreeControllerCount();
    if (speedTreeLibrary == 0)
    {
        speedTreeLibrary = new GraphicsStructures::SpeedTreeLibrary();
    }
    GraphicsStructures::CSpeedTreeWind *wind = speedTreeWind;
    GraphicsStructures::WindSettings settings;
    Math::Vector4f &dir = settings.direction;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    settings.gustFrequency = 0.0f;
    settings.gustDurationMax = 0.0f;
    settings.gustDurationMin = 0.0f;
    settings.gustStrengthMax = 0.0f;
    settings.gustStrengthMin = 0.0f;
    if (wind != 0)
    {
        wind->GetStrengthAndDirection(&settings.strength, &dir);
        Math::Vector4f tmp;
        dir.v = Vector3::Normalized(&tmp, &dir)->v;
        wind->GetGustDurationMinMax(&settings.gustDurationMin, &settings.gustDurationMax);
        wind->GetGustStrengthMinMax(&settings.gustStrengthMin, &settings.gustStrengthMax);
        settings.gustFrequency = wind->GetGustFrequency();
    }
    speedTreeLibrary->LoadWinds(&settings);
    ProfileLoadTag(10);
    int i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString *tree = GetTreeController(i);
            speedTreeLibrary->AddTree(*tree, -1.0f, -1.0f);
            ++i;
        } while (i < count);
    }
    ProfileLoadTag(10);
    speedTreeLibrary->FinishLoading();
    float sun[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float diffuseColor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float figure[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned char sunFlag;
    Graphics::ISceneSubManager *mgr = scene->GetManager(1);
    bool sunOk = false;
    if (mgr != 0)
    {
        sunOk = static_cast<Renderer::LightManagerDefault *>(mgr)->GetSun(&sun[0], diffuseColor, figure, &sunFlag);
    }
    Math::VectorUA4f light;
    if (sunOk)
    {
        light.Set(-sun[0], -sun[1], -sun[2], 1.0f);
    }
    else
    {
        light.Set(0.5773502f, 0.5773502f, 0.5773502f, 0.0f);
    }
    SpeedTree::SetLightDirection(&light.x);
    Math::VectorUA4f diffuse(diffuseColor[0], diffuseColor[1], diffuseColor[2], diffuseColor[3]);
    SpeedTree::LightDiffuse = diffuse;
}

// From src/World/0x005C8C50_IAreaLayout_FindRoomById.cpp
// FUNCTION: 0x005C8C50
IRoomLayout *IAreaLayout::FindRoomById(int id)
{
    unsigned int count = rooms.count;
    IRoomLayout **table = rooms.GetData();
    unsigned int i;
    for (i = 0; i < count; ++i)
    {
        if (table[i] != 0 && table[i]->roomId == id)
            return table[i];
    }
    return 0;
}

// The fixed array's destructor (a jump to Core::PointerArray::Free); the linker folds every instantiation's copy into
// this one.
// FUNCTION: 0x005C8CA0 FixedArray<IRoomLayout *>::~FixedArray
// FUNCTION: 0x005C8CB0 ECBase::ECDynArray<EC::ChunkViewer *>::At
template FixedArray<IRoomLayout *>::~FixedArray();

// From src/World/0x005C8CE0_EC_RoomBounds_RoomBounds.cpp
// FUNCTION: 0x005C8CE0 EC::RoomBounds::RoomBounds

// FUNCTION: 0x005C8D10
IRoomLayout *EC::ChunkManager::NewRoom(int index, int roomId)
{
    ECBase::ECString name;
    // Exe quirk (0x005C8D4D): passes index (the room's place key) rather than roomId to GetRoomName,
    // whereas LoadInteriorRooms queries the room name by roomId.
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
    if (layoutPolicy)
    {
        delete layoutPolicy;
    }
    layoutPolicy = 0;
    const int columns = chunkColumnCount;
    const int rows = chunkRowCount;
    if (columns <= 0 || rows <= 0)
        return;
    rooms.Resize(rows * columns);
    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < columns; ++x)
        {
            const unsigned int key = y * columns + x;
            const int roomId = GetRoomIdOfCell(key);
            if (roomId < 0)
                continue;
            const ECBase::ECString &name = GetRoomName(roomId);
            CExteriorChunk *chunk = NewExteriorChunk(roomId, key, name);
            if (!chunk)
                break;
            chunk->BuildVisibilityMasks(0);
            chunk->LoadTiles(this);
            if (chunk->loadState != 3)
                rooms[key] = chunk;
            else
            {
                delete chunk;
                rooms[key] = 0;
            }
        }
    }
}

// From src/World/0x005C8F90_EC_ChunkManager_LoadInteriorRooms.cpp
// FUNCTION: 0x005C8F90
void EC::ChunkManager::LoadInteriorRooms()
{
    if (layoutPolicy != 0)
    {
        delete layoutPolicy;
    }
    layoutPolicy = ILayoutPolicy::Create(4, 20.0, 120.0);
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
                    rooms[key] = room;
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
    pendingRoomsMutex.Lock(-1);
    bool result = !pendingRoomIds.IsEmpty();
    pendingRoomsMutex.Unlock();
    return result;
}

// FUNCTION: 0x005C91F0
template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull()
{
    return Begin();
}

// FUNCTION: 0x005C92B0
void EC::ChunkManager::RemovePendingRoom(IRoomLayout *room)
{
    pendingRoomsMutex.Lock(-1);
    pendingRoomIds.RemoveValue(room->roomId);
    pendingRoomsMutex.Unlock();
}

// FUNCTION: 0x005C9690
void EC::ChunkManager::Initialize(Graphics::ISceneInstance *scene)
{
    EclipseGame *game = GetEclipseGame();
    unsigned char enabled = game->forceFullDetail;
    forceFullDetail = enabled;
    this->scene = scene;
    s_instance = this;
    viewers.ReserveIfAboveSize(3);
    activeViewers.ReserveIfAboveSize(2);
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&field520.x, zero.v);
    layoutPolicy = 0;
    this->scene->SetLayout(this);
    int type = layoutType;
    if (type == 1)
    {
        SpeedTree::SetAllocator();
        speedTreeLibrary = new GraphicsStructures::SpeedTreeLibrary();
        LoadExteriorChunks();
    }
    else
    {
        LoadInteriorRooms();
    }
    this->scene->umbraScene->cutoffEnabled = cutoffSystemEnabled;
    initialized = true;
}

// FUNCTION: 0x005C97F0
void EC::ChunkManager::SetViewer(ChunkViewer *viewer)
{
    if (!teleportLoading && g_clientExoApp->GetGameMode() == ScriptConst::GM_EXPLORE && !viewers.IsEmpty())
    {
        Math::Vector4f next;
        Math::Vector4f previous;
        next.x = viewer->position.x;
        next.y = viewer->position.y;
        next.z = viewer->position.z;
        const Math::Vector4f *oldPosition = &(*viewers.At(0))->position;
        previous.x = oldPosition->x;
        previous.y = oldPosition->y;
        previous.z = oldPosition->z;
        float distanceSquared = Math::Vector4f::DistanceSquared(&next, &previous);
        if (s_viewerJumpDistanceSquared < distanceSquared)
        {
            loadingSceneShown = false;
            teleportLoading = true;
            g_chunkTeleportLoading = 1;
            lodUpdateDone = false;
            pausedBeforeTeleport = g_clientExoApp->pausedFlag.Get();
            g_clientExoApp->SetPaused(true, false);
        }
    }
    viewers.Clear(false);
    viewers.push_back(viewer);
}

static inline EC::ChunkViewer **FirstViewer(ECBase::ECDynArray<EC::ChunkViewer *> &viewers)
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
    activeViewers.Clear(false);
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::ChunkViewer *viewer = viewerData[i];
        if (viewer->active)
        {
            activeViewers.push_back(viewer);
            viewer->Update(this);
        }
    }

    count = activeViewers.size();
    unsigned int roomCount = rooms.Size();
    unsigned int j = 0;
    IRoomLayout **roomData = rooms.GetData();
    EC::ChunkViewer **activeData = FirstViewer(activeViewers);
    for (; j < roomCount; ++j)
    {
        IRoomLayout *room = roomData[j];
        if (room != 0 && room->loadState != 3)
        {
            UpdateRoomState(room, activeData, count);
        }
    }
}

// FUNCTION: 0x005C9A50
void EC::ChunkManager::AddPendingRoom(IRoomLayout *room)
{
    pendingRoomsMutex.Lock(-1);
    unsigned int roomId = room->roomId;
    if (pendingRoomIds.IndexOf(roomId) == -1)
        pendingRoomIds.push_back(roomId);
    pendingRoomsMutex.Unlock();
}

// FUNCTION: 0x005C9AA0
EC::RoomBoundsMap::RoomBoundsMap(RoomBounds value)
{
    defaultValue = value;
}

// FUNCTION: 0x005C9B80 EC::RoomBoundsMap::~RoomBoundsMap
EC::RoomBoundsMap::~RoomBoundsMap()
{
}

// From src/World/0x005C9C10_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9C10
IAreaLayout::IAreaLayout()
    : minimapLowerLeft(0, 0, 0), minimapUpperRight(0, 0, 0), cutoffSystemEnabled(1), cutoffHeight(0), layoutType(0),
      treeControllers(0), treeControllerCount(0), treeColorLevelTint(0, 0, 0, 1), chunkRowCount(0), chunkColumnCount(0),
      chunkWidth(0), chunkHeight(0), chunkDiagonal(0), sunlightColor(Math::PointUA4f::GetOrigin()),
      sunlightCharacterColor(Math::PointUA4f::GetOrigin()), sunlightDirection(0, 0, 1), sunlightCanBeOccluded(0),
      fogColor(1, 1, 1), fogParameters(500, 0.1f, 0), liveAtmosphere(0), areaAtmosphere(0), rooms(0),
      roomBounds(EC::RoomBounds()), lightSubsets(0), lightSubsetCount(0)
{
}

// From src/World/0x005C9EB0_IAreaLayout_GetRoomCount.cpp
// FUNCTION: 0x005C9EB0
inline int IAreaLayout::GetRoomCount()
{
    return rooms.count;
}

// From src/World/0x005C9EC0_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9EC0
inline IAreaLayout::~IAreaLayout()
{
    Clear();
}

// From src/World/0x005C9FD0_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005C9FD0
EC::ChunkManager::ChunkManager()
    : pendingRoomsMutex(true, 0), pendingRoomIds(0), scene(0), layoutPolicy(0), viewers(0), activeViewers(0), f508(0),
      f50C(0), initialized(false), field520(0, 0, 0), layoutChunk(0), speedTreeLibrary(0), skydomeObject(0),
      speedTreeWind(0), lastUpdateTicks(0), streamPoint(0, 0, 0), useViewers(true), forceFullDetail(false),
      lodPosition(0, 0, 0), useLodPosition(false), teleportLoading(false), pausedBeforeTeleport(0),
      loadingSceneShown(false), lodUpdateDone(false)
{
}

// FUNCTION: 0x005CA100
inline IRoomLayout *EC::ChunkManager::GetLayoutChunk()
{
    return layoutChunk;
}

// From src/World/0x005CA110_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005CA110
inline EC::ChunkManager::~ChunkManager()
{
    bool loaded = initialized;
    if (loaded)
    {
        Unload();
    }
}

extern LodManager g_lodManager;

namespace AreaLayout
{
namespace Update
{
bool s_treeUpdateEnabled = true;

}

} // namespace AreaLayout

static inline EC::ITimer *GetGameTimer(EclipseGame *game)
{
    return game->timerB4;
}

template <> inline EC::ChunkViewer **ECBase::ECDynArray<EC::ChunkViewer *>::Begin()
{
    if (this->size() != 0)
        return &this->front();
    return 0;
}

// FUNCTION: 0x005CA1B0
void EC::ChunkManager::Update()
{
    s_instance = this;
    const unsigned int now = GetTickCount();
    const unsigned int elapsedMs = now - lastUpdateTicks;
    const float dt = (elapsedMs * 0.001f) > 0.1f ? 0.1f : (elapsedMs * 0.001f);
    lastUpdateTicks = now;
    if (!initialized || !AreaLayout::Update::s_treeUpdateEnabled)
        return;

    if (speedTreeLibrary)
    {
        speedTreeLibrary->UpdateModels();
        if (!g_clientExoApp->pausedFlag.Get())
        {
            if (GetEclipseGame())
            {
                speedTreeLibrary->UpdateWinds(GetGameTimer(GetEclipseGame())->GetDeltaSeconds());
            }
            else
            {
                speedTreeLibrary->UpdateWinds(dt);
            }
        }
    }

    if (!useLodPosition)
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
            Graphics::ICamera *camera = scene->GetCamera();
            if (camera)
                camera->GetPosition(&streamPoint.x);
        }
        if (!teleportLoading && !g_clientExoApp->GetGameMode() &&
            Math::Vector4f::DistanceSquared(&previousPosition, &streamPoint) > s_viewerJumpDistanceSquared)
        {
            loadingSceneShown = false;
            teleportLoading = true;
            g_chunkTeleportLoading = 1;
            lodUpdateDone = false;
            pausedBeforeTeleport = g_clientExoApp->pausedFlag.Get();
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
                f508->Decide(this, 0, room, &state);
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

    if (teleportLoading)
    {
        if (!lodUpdateDone)
        {
            g_lodManager.Update(1000.0f);
            lodUpdateDone = true;
        }
        // CountPendingRooms calls virtuals, so read the selected value again.
        const unsigned char lodPending = g_lodManager.updatePending;
        int pending;
        if (lodPending > CountPendingRooms())
        {
            const unsigned char current = g_lodManager.updatePending;
            pending = current;
        }
        else
            pending = CountPendingRooms();
        if (!loadingSceneShown && pending > 0)
        {
            g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_LIGHT_LOADING);
            loadingSceneShown = true;
        }
        if (!pending)
        {
            teleportLoading = false;
            g_chunkTeleportLoading = 0;
            if (loadingSceneShown)
            {
                g_clientExoApp->guiSystem->CloseScene(ScriptConst::GUI_LIGHT_LOADING);
                loadingSceneShown = false;
            }
            if (!pausedBeforeTeleport)
                g_clientExoApp->SetPaused(false, false);
        }
    }
}

// FUNCTION: 0x005CA590
void EC::ChunkManager::LoadStatic(const Math::Vector4f &viewPoint)
{
    if (initialized == 1)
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

// folded in the exe with Stub::GetDword_0x84 (0x005CF910)
unsigned int EC::ChunkManager::GetTreeControllerCount()
{
    return treeControllerCount;
}

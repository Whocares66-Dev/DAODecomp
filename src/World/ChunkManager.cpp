#include "EC/ChunkManager.h"
#include "EC/CExteriorChunk.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "ILayoutPolicy.h"
#include "CResRef.h"
#include "EC/ChunkViewer.h"

#define Vector3 WindVector3

#undef Vector3

__forceinline IRoomLayout*& RoomRef(FixedArray<IRoomLayout*>& rooms, unsigned int i)
{
    if (i >= rooms.count) return ECBase::ECStaticArray<IRoomLayout*>::s_default;
    return static_cast<IRoomLayout**>(rooms.data)[i];
}

template<> inline __declspec(noinline) void std::vector<EC::ChunkViewer*>::push_back(EC::ChunkViewer* const& val)
{
    this->insert(this->end(), val);
}

// From src/World/0x005C82C0_EC_ChunkManager_LoadLayoutChunk.cpp
// FUNCTION: 0x005C82C0
void EC::ChunkManager::LoadLayoutChunk()
{
    if (layoutChunk != 0) {
        layoutChunk->Unload(this, false);
        scene->RemoveLayoutObjects(layoutChunk);
        if (layoutChunk != 0) {
            delete layoutChunk;
        }
        layoutChunk = 0;
    }
    ECBase::ECString* name = &layoutName;
    CExteriorChunk* p = NewExteriorChunk(-3, -1, *name);
    if (p != 0) {
        ECBase::ECString s = *name + L".rim";
        int st = ECResMan::Manager()->GetRimLoadState(&s);
        int c, d;
        if (st == 2 ? true : (d = p->poolIds[2], c = p->poolIds[0], ECResMan::Manager()->LoadRim(&s, true, 0, 0, -1, c, d))) {
            p->LoadRml(this);
            p->BuildTreeForests(this);
            if (p->loadState != 3) {
                layoutChunk = p;
                p->BuildVisibilityMasks(0);
            } else {
                delete p;
                return;
            }
        } else {
            delete p;
            return;
        }
    }
}

// From src/World/0x005C8830_EC_ChunkManager_LoadWind.cpp
// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    if (!s2c.empty()) {
        scene->EnableSpeedTreeWorld(true);
        GraphicsStructures::SpeedTreeWorld* world = scene->speedTreeWorld;
        if (speedTreeWind != 0) {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind* w =
            (GraphicsStructures::CSpeedTreeWind*)GraphicsStructures::CSpeedTreeWind::Create((void*)5);
        bool ok = w->LoadWnd(&s2c);
        if (ok) {
            speedTreeWind = w;
            world->SetWind(w);
            return;
        }
        scene->EnableSpeedTreeWorld(false);
        if (w != 0) {
            delete w;
        }
        return;
    }
    scene->EnableSpeedTreeWorld(false);
}

// From src/World/0x005C8E50_EC_ChunkManager_LoadExteriorChunks.cpp
// FUNCTION: 0x005C8E50
void EC::ChunkManager::LoadExteriorChunks()
{
    if (listener4E4) {
        delete listener4E4;
    }
    listener4E4 = 0;
    int iVar2 = ia4;
    int iStack_4 = ia0;
    if (iVar2 > 0 && iStack_4 > 0) {
        FixedArray<IRoomLayout*>* roomSlots = &this->rooms;
        roomSlots->Resize(iStack_4 * iVar2);
        if (iStack_4 > 0) {
            for (int y = 0; y < iStack_4; ++y) {
                for (int iStack_c = 0; iStack_c < iVar2; ++iStack_c) {
                        unsigned int key = y * iVar2 + iStack_c;
                        int roomId = GetRoomIdOfCell(key);
                        if (roomId >= 0) {
                            const ECBase::ECString& name = GetRoomName(roomId);
                            EC::CExteriorChunk* ch = NewExteriorChunk(roomId, key, name);
                            if (ch == 0) break;
                            ch->BuildVisibilityMasks(0);
                            ch->LoadTiles(this);
                            if (ch->loadState != 3) {
                                IRoomLayout** slot = key >= roomSlots->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : roomSlots->Data() + key;
                                *slot = ch;
                            } else {
                                delete ch;
                                IRoomLayout** slot = key >= roomSlots->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : roomSlots->Data() + key;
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
    if (listener4E4 != 0) {
        delete listener4E4;
    }
    listener4E4 = (ILayoutPolicy*)ILayoutPolicy::Create(4, 20.0, 120.0);
    unsigned int count = this->GetRoomCount();
    if (count > 0) {
        if (rooms.count > 0) {
            rooms.DeleteAll();
        }
        rooms.Resize(count);
        for (unsigned int key = 0; key < count; ++key) {
            int roomId = GetRoomIdOfCell(key);
            IRoomLayout* room = NewRoom(key, roomId);
            if (room != 0) {

                struct {
                    short pad;
                    CResRef filename;
                    CResRef lowered;
                } refs;

                CResRef roomName(GetRoomName(roomId));
                room->name.CopyLowered(&refs.lowered, &roomName);
                ECBase::ECString filename = GetRoomName(roomId) + L".rml";
                refs.filename.CResRef::CResRef(filename);
                room->LoadRml(&refs.filename, this);
                if (room->loadState != 3) {
                    RoomRef(rooms, key) = room;
                } else {
                    delete room;
                }
            }
        }
        BuildRoomMasks();
        layoutChunk = 0;
    } else {
        layoutChunk = 0;
    }
}

// FUNCTION: 0x005C9900
void EC::ChunkManager::UpdateRoomStates()
{
    unsigned int count = viewers.size();
    EC::ChunkViewer** viewerData = viewers.Begin();
    field4F8.Clear(false);
    for (unsigned int i = 0; i < count; ++i) {
        EC::ChunkViewer* viewer = viewerData[i];
        if (viewer->active) {
            field4F8.push_back(viewer);
            viewer->Update(this);
        }
    }

    count = field4F8.size();
    unsigned int roomCount = rooms.Size();
    unsigned int j = 0;
    IRoomLayout** roomData = rooms.GetData();
    EC::ChunkViewer** activeData = field4F8.Begin();
    for (; j < roomCount; ++j) {
        IRoomLayout* room = roomData[j];
        if (room != 0 && room->loadState != 3) {
            UpdateRoomState(room, activeData, count);
        }
    }
}

// From src/World/0x005C9FD0_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005C9FD0
EC::ChunkManager::ChunkManager()
    : mutex4B0(true, 0), field4D0(0), scene(0), listener4E4(0), viewers(0), field4F8(0),
      f508(0), f50C(0), flag510(false), field520(0, 0, 0), layoutChunk(0), f534(0), scene538(0), speedTreeWind(0),
      f540(0), streamPoint(0, 0, 0), useViewers(true), f561(false), field570(0, 0, 0), f580(false), f581(false),
      f582(0), f583(false), f584(false)
{
}

// From src/World/0x005CA110_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005CA110
EC::ChunkManager::~ChunkManager()
{
    bool loaded = flag510;
    if (loaded) {
        Unload();
    }
}

// FUNCTION: 0x005CF950
void __thiscall EC::ChunkManager::SetChunkSize(float width, float height)
{
    static float s_minChunkExtent;
    static double s_chunkDiagonalFactor;
    fa8 = width;
    fac = height;
    float r = (height < width) ? width : height;
    width = r;
    float m = (width > s_minChunkExtent) ? width : s_minChunkExtent;
    width = m;
    fb0 = width * s_chunkDiagonalFactor;
}

// From src/World/0x005CFBD0_EC_ChunkManager_ResetAtmosphere.cpp
// FUNCTION: 0x005CFBD0
void EC::ChunkManager::ResetAtmosphere()
{
    SetAtmosphere(&this->areaAtmosphere);
}

// From src/World/0x005D0E20_EC_ChunkManager_GetRoomIdOfCell.cpp
// FUNCTION: 0x005D0E20
int EC::ChunkManager::GetRoomIdOfCell(int key)
{
    return roomIdOfCell.FindValue(key);
}

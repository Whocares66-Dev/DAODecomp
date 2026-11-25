#pragma once
// Drafted by tools/gen_headers.py for EC::ChunkManager: verify and fix; every line is from what matched files prove.
// sizeof 0x590 (structs.csv / matched files), 0 virtual slots own, 2 overrides.
#include "Math/Vector4f.h"
#include "Math/CollisionOutputParameter.h"
#include "EC/IndoorStreamPolicy.h"
#include "Multithreading/Mutex.h"
#include "CameraRigShake.h"
#include "IAreaLayout.h"
#include <stddef.h>
class RoomStateListener;
namespace Core { class MapHolder; }
namespace EC { class CExteriorChunk; }
namespace Gff4 { class StructReader; }
namespace Graphics { class ISceneInstance; }
namespace GraphicsStructures { class CSpeedTreeWind; }
namespace Math { class Vector4f; }

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    virtual ~ChunkManager();  // override slot 0, 0x005CA570
    virtual void* GetLayoutChunk();  // override slot 5, 0x005CA100
    void AddPendingRoom(void* room);  // 0x005C9A50
    void BuildRoomMasks();  // 0x005C87F0
    ChunkManager();  // 0x005C9FD0
    static void __cdecl ClearGlobalFlags(unsigned int bits);  // 0x005C8420
    void* GetRoomBoundsMax(void* outVec3, int roomId);  // 0x005D0D40
    void* GetRoomBoundsMin(void* outVec3, int roomId);  // 0x005D0C80
    int GetRoomIdOfCell(int key);  // 0x005D0E20
    void* GetRoomName(int roomId);  // 0x005D0E00
    void* GetTreeController(int index);  // 0x005CF920
    bool HasPendingRooms();  // 0x005C9170
    void Initialize(Graphics::ISceneInstance* scene);  // 0x005C9690
    void LoadExteriorChunks();  // 0x005C8E50
    void LoadInteriorRooms();  // 0x005C8F90
    void LoadLayoutChunk();  // 0x005C82C0
    void LoadSkydome();  // 0x005C88E0
    void LoadStatic(const Math::Vector4f& viewPoint);  // 0x005CA590
    void LoadTrees();  // 0x005C89B0
    void LoadWind();  // 0x005C8830
    EC::CExteriorChunk* NewExteriorChunk(int id, int cellIndex, void* name);  // 0x005C8210
    void* NewRoom(int index, int roomId);  // 0x005C8D10
    void ReadAtmosphere(Gff4::StructReader* gff);  // 0x005D00B0
    void ReadGlobalWindName(Gff4::StructReader* gff);  // 0x005CFD60
    void ReadTreeControllers(void* gff);  // 0x005CFED0
    void RemakeTreeBounds();  // 0x005C8520
    void RemovePendingRoom(void* room);  // 0x005C92B0
    void ResetAtmosphere();  // 0x005CFBD0
    void SetAtmosphere(void* src);  // 0x005CFB70
    void SetChunkSize(float width, float height);  // 0x005CF950
    static void __cdecl SetGlobalFlags(unsigned int bits);  // 0x005C8410
    void SetViewer(void* viewer);  // 0x005C97F0
    void Unload();  // 0x005C8670
    void UpdateRoomState(void* room, void* unused1, int unused2);  // 0x005C8430

    Multithreading::Mutex mutex4B0;  // +0x4B0
    char pad_04D0[0x10];  // +0x4D0 nothing proves a field here
    Graphics::ISceneInstance* scene;  // +0x4E0
    RoomStateListener* listener4E4;  // +0x4E4
    char viewers[16];  // +0x4E8 (container of viewers, element type unproven)
    char pad_04F8[0x10];  // +0x4F8 nothing proves a field here
    int f508;  // +0x508
    int f50C;  // +0x50C
    bool flag510;  // +0x510
    char pad_0511[0xF];  // +0x511 nothing proves a field here
    Math::Vec4 field520;  // +0x520 structs.csv
    IRoomLayout* layoutChunk;  // +0x530 structs.csv
    int f534;  // +0x534 structs.csv
    Graphics::ISceneInstance* scene538;  // +0x538 structs.csv
    GraphicsStructures::CSpeedTreeWind* speedTreeWind;  // +0x53C structs.csv
    int f540;  // +0x540 structs.csv
    char pad_0544[0xC];  // +0x544 nothing proves a field here
    Math::Vector4f streamPoint;  // +0x550 structs.csv
    bool useViewers;  // +0x560 structs.csv
    bool f561;  // +0x561 structs.csv
    char pad_0562[0xE];  // +0x562 nothing proves a field here
    Math::Vec4 field570;  // +0x570
    bool f580;  // +0x580 structs.csv
    bool f581;  // +0x581 structs.csv
    unsigned char f582;  // +0x582 structs.csv
    bool f583;  // +0x583 structs.csv
    bool f584;  // +0x584 structs.csv
    char pad_0585[0xB];  // +0x585 to the end, nothing proves a field
};
}
typedef char EC__ChunkManager_off_field520[offsetof(EC::ChunkManager, field520) == 0x520 ? 1 : -1];
typedef char EC__ChunkManager_off_layoutChunk[offsetof(EC::ChunkManager, layoutChunk) == 0x530 ? 1 : -1];
typedef char EC__ChunkManager_off_f534[offsetof(EC::ChunkManager, f534) == 0x534 ? 1 : -1];
typedef char EC__ChunkManager_off_scene538[offsetof(EC::ChunkManager, scene538) == 0x538 ? 1 : -1];
typedef char EC__ChunkManager_off_speedTreeWind[offsetof(EC::ChunkManager, speedTreeWind) == 0x53C ? 1 : -1];
typedef char EC__ChunkManager_off_f540[offsetof(EC::ChunkManager, f540) == 0x540 ? 1 : -1];
typedef char EC__ChunkManager_off_streamPoint[offsetof(EC::ChunkManager, streamPoint) == 0x550 ? 1 : -1];
typedef char EC__ChunkManager_off_useViewers[offsetof(EC::ChunkManager, useViewers) == 0x560 ? 1 : -1];
typedef char EC__ChunkManager_off_f561[offsetof(EC::ChunkManager, f561) == 0x561 ? 1 : -1];
typedef char EC__ChunkManager_off_field570[offsetof(EC::ChunkManager, field570) == 0x570 ? 1 : -1];
typedef char EC__ChunkManager_off_f580[offsetof(EC::ChunkManager, f580) == 0x580 ? 1 : -1];
typedef char EC__ChunkManager_off_f581[offsetof(EC::ChunkManager, f581) == 0x581 ? 1 : -1];
typedef char EC__ChunkManager_off_f582[offsetof(EC::ChunkManager, f582) == 0x582 ? 1 : -1];
typedef char EC__ChunkManager_off_f583[offsetof(EC::ChunkManager, f583) == 0x583 ? 1 : -1];
typedef char EC__ChunkManager_off_f584[offsetof(EC::ChunkManager, f584) == 0x584 ? 1 : -1];
typedef char EC__ChunkManager_size[sizeof(EC::ChunkManager) == 0x590 ? 1 : -1];

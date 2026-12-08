#pragma once
// Drafted by tools/gen_headers.py for EC::ChunkManager: verify and fix; every
// line is from what matched files prove. sizeof 0x590 (structs.csv / matched
// files), 0 virtual slots own, 2 overrides.
#include "Math/Vector4f.h"
#include "Math/CollisionOutputParameter.h"
#include "EC/IndoorStreamPolicy.h"
#include "Multithreading/Mutex.h"
#include "CameraRigShake.h"
#include "IAreaLayout.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
class AtmosphereConstants;
struct Vector3;
class ILayoutPolicy;
namespace EC
{
class CExteriorChunk;
class ChunkViewer;
} // namespace EC
namespace Gff4
{
class StructReader;
}
namespace Graphics
{
class IBaseObject;
class ISceneInstance;
} // namespace Graphics
namespace GraphicsStructures
{
class CSpeedTreeWind;
class SpeedTreeLibrary;
} // namespace GraphicsStructures
namespace Math
{
class Vector4f;
}

namespace EC
{
class ChunkManager : public IAreaLayout
{
  public:
    virtual ~ChunkManager();                                 // override slot 0, 0x005CA570
    virtual IRoomLayout *GetLayoutChunk();                          // override slot 5, 0x005CA100
    void AddPendingRoom(IRoomLayout *room);                         // 0x005C9A50
    void BuildRoomMasks();                                   // 0x005C87F0
    ChunkManager();                                          // 0x005C9FD0
    static void __cdecl ClearGlobalFlags(unsigned int bits); // 0x005C8420
    Math::Vector4f *GetRoomBoundsMax(Math::Vector4f *outVec3, int roomId);       // 0x005D0D40
    Math::Vector4f *GetRoomBoundsMin(Math::Vector4f *outVec3, int roomId);       // 0x005D0C80
    int GetRoomIdOfCell(int key);                            // 0x005D0E20
    ECBase::ECString &GetRoomName(int roomId);               // 0x005D0E00
    ECBase::ECString *GetTreeController(int index);                      // 0x005CF920
    unsigned int GetTreeControllerCount();                   // 0x005CF910 (folded Stub::GetDword_0x84: mov
                                                             // eax,[ecx+0x84]; ret)
    bool HasPendingRooms();                                  // 0x005C9170
    void Initialize(Graphics::ISceneInstance *scene);        // 0x005C9690
    void LoadExteriorChunks();                               // 0x005C8E50
    void LoadInteriorRooms();                                // 0x005C8F90
    void LoadLayoutChunk();                                  // 0x005C82C0
    void LoadSkydome();                                      // 0x005C88E0
    void LoadStatic(const Math::Vector4f &viewPoint);        // 0x005CA590
    void LoadTrees();                                        // 0x005C89B0
    void LoadWind();                                         // 0x005C8830
    EC::CExteriorChunk *NewExteriorChunk(int id, int cellIndex,
                                         const ECBase::ECString &name); // 0x005C8210
    IRoomLayout *NewRoom(int index,
                         int roomId);                      // 0x005C8D10 (a CRoom: operator new(0x380), CRoom::CRoom)
    void ReadAtmosphere(Gff4::StructReader *gff);          // 0x005D00B0
    void ReadGlobalWindName(Gff4::StructReader *gff);      // 0x005CFD60
    void ReadLightSubsets(Gff4::StructReader *gff);        // 0x005D0950
    void ReadTreeControllers(Gff4::StructReader *gff);     // 0x005CFED0
    void RemakeTreeBounds();                               // 0x005C8520
    void RemovePendingRoom(IRoomLayout *room);                    // 0x005C92B0
    void ResetAtmosphere();                                // 0x005CFBD0
    void SetAtmosphere(AtmosphereConstants *src);                         // 0x005CFB70
    void SetChunkSize(float width, float height);          // 0x005CF950
    static void __cdecl SetGlobalFlags(unsigned int bits); // 0x005C8410
    void SetViewer(ChunkViewer *viewer);                   // 0x005C97F0
    __forceinline void SetViewer(void *viewer)
    {
        SetViewer(static_cast<ChunkViewer *>(viewer));
    }
    void Unload(); // 0x005C8670
    void UpdateRoomState(IRoomLayout *room, ChunkViewer **viewers,
                         int viewerCount); // 0x005C8430
    void UpdateRoomStates();               // 0x005C9900
    // 0x005C8480: never reads this; CCameraFixedPolicy::Decide calls it on its ChunkManager argument.
    float DistanceXY(const Math::Vector4f *pos, IRoomLayout *chunk);
    void Update();                         // 0x005CA1B0 (the layout update: the streaming point from the
                                           // viewers or the camera)

    static ChunkManager *s_instance;
    static unsigned int s_globalFlags;
    static const double s_viewerJumpDistanceSquared;

    Multithreading::Mutex mutex4B0; // +0x4B0
    // +0x4D0: the ids of the rooms waiting to load (AddPendingRoom 0x005C9A50:
    // IndexOf, then push_back of room+0x14, under mutex4B0); ECDynArray<unsigned
    // int>(0) 0x0040D610 in the constructor
    ECBase::ECDynArray<unsigned int> field4D0;
    Graphics::ISceneInstance *scene; // +0x4E0
    // +0x4E4: the streaming policy, ILayoutPolicy::Create(4, 20.0, 120.0) in
    // LoadInteriorRooms (0x005C8FF9, stored at 0x005C8FFE), deleted through its
    // slot 0 there and in LoadExteriorChunks (0x005C8E68); UpdateRoomState
    // 0x005C8430 calls its slot 1 (Decide)
    ILayoutPolicy *listener4E4;
    // +0x4E8: the viewers (structs.csv); the layout update reads each one's
    // active flag (+0x20) and position (+0x10), EC::ChunkViewer's
    ECBase::ECDynArray<EC::ChunkViewer *> viewers;
    // +0x4F8: the active viewers, refilled from viewers by SetViewer (0x005C9968
    // Clear, 0x005C998B push_back of each one whose +0x20 is set)
    ECBase::ECDynArray<EC::ChunkViewer *> field4F8;
    ILayoutPolicy *f508;                               // +0x508
    EC::ChunkViewer *f50C;                             // +0x50C
    bool flag510;                                      // +0x510
    char pad_0511[0xF];                                // +0x511 nothing proves a field here
    Math::Vector4f field520;                           // +0x520 structs.csv (movaps [esi+0x520] in
                                                       // Initialize, 0x005C970A)
    IRoomLayout *layoutChunk;                          // +0x530 structs.csv
    GraphicsStructures::SpeedTreeLibrary *f534;        // +0x534 structs.csv
    Graphics::IBaseObject *scene538;                   // +0x538: the skydome (LoadSkydome calls
                                                       // IBaseObject::SetFlagBits)
    GraphicsStructures::CSpeedTreeWind *speedTreeWind; // +0x53C structs.csv
    int f540;                                          // +0x540 structs.csv
    char pad_0544[0xC];                                // +0x544 nothing proves a field here
    Math::Vector4f streamPoint;                        // +0x550 structs.csv
    bool useViewers;                                   // +0x560 structs.csv
    unsigned char f561;         // +0x561: copied from EclipseGame::f258 without a bool conversion
    char pad_0562[0xE];         // +0x562 nothing proves a field here
    Math::Vector4f lodPosition; // +0x570
    bool f580;                  // +0x580 structs.csv
    bool f581;                  // +0x581 structs.csv
    unsigned char f582;         // +0x582 structs.csv
    bool f583;                  // +0x583 structs.csv
    bool f584;                  // +0x584 structs.csv
    char pad_0585[0xB];         // +0x585 to the end, nothing proves a field
};
} // namespace EC
typedef char EC__ChunkManager_off_field520[offsetof(EC::ChunkManager, field520) == 0x520 ? 1 : -1];
typedef char EC__ChunkManager_off_layoutChunk[offsetof(EC::ChunkManager, layoutChunk) == 0x530 ? 1 : -1];
typedef char EC__ChunkManager_off_f534[offsetof(EC::ChunkManager, f534) == 0x534 ? 1 : -1];
typedef char EC__ChunkManager_off_scene538[offsetof(EC::ChunkManager, scene538) == 0x538 ? 1 : -1];
typedef char EC__ChunkManager_off_speedTreeWind[offsetof(EC::ChunkManager, speedTreeWind) == 0x53C ? 1 : -1];
typedef char EC__ChunkManager_off_f540[offsetof(EC::ChunkManager, f540) == 0x540 ? 1 : -1];
typedef char EC__ChunkManager_off_streamPoint[offsetof(EC::ChunkManager, streamPoint) == 0x550 ? 1 : -1];
typedef char EC__ChunkManager_off_useViewers[offsetof(EC::ChunkManager, useViewers) == 0x560 ? 1 : -1];
typedef char EC__ChunkManager_off_f561[offsetof(EC::ChunkManager, f561) == 0x561 ? 1 : -1];
typedef char EC__ChunkManager_off_lodPosition[offsetof(EC::ChunkManager, lodPosition) == 0x570 ? 1 : -1];
typedef char EC__ChunkManager_off_f580[offsetof(EC::ChunkManager, f580) == 0x580 ? 1 : -1];
typedef char EC__ChunkManager_off_f581[offsetof(EC::ChunkManager, f581) == 0x581 ? 1 : -1];
typedef char EC__ChunkManager_off_f582[offsetof(EC::ChunkManager, f582) == 0x582 ? 1 : -1];
typedef char EC__ChunkManager_off_f583[offsetof(EC::ChunkManager, f583) == 0x583 ? 1 : -1];
typedef char EC__ChunkManager_off_f584[offsetof(EC::ChunkManager, f584) == 0x584 ? 1 : -1];
typedef char EC__ChunkManager_size[sizeof(EC::ChunkManager) == 0x590 ? 1 : -1];

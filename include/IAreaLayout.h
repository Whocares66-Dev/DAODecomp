#pragma once
// IAreaLayout: the abstract room layout of an area (EC::ChunkManager derives
// from it at +0, ChunkManager.h).
// - vftable 0x00AFFE00, 8 slots: the deleting destructor 0x005C9FB0,
// GetRoomCount 0x005C9EB0, RoomAt 0x005D1E00,
//   GetRoomAtIndex 0x005CFAC0, GetRoomById 0x005CFAF0, GetLayoutChunk (folded
//   Stub::ReturnZero 0x004137B0; ChunkManager overrides it, 0x005CA100), Load
//   0x005D1290, Clear 0x005CFA40.
// - The constructor 0x005C9C10 builds the members in the order below; the
// destructor 0x005C9EC0 calls Clear, then
//   destroys them in reverse (RoomBoundsMap 0x005C9B80, the map's tree, the
//   layout name, Core::PointerArray::Free 0x005C8CA0 on the rooms,
//   Resources::Release 0x004D5890 on +0x420, the two strings).
// - Size 0x4B0: EC::ChunkManager's own members start at +0x4B0 (its mutex,
// 0x005C92B4 lea edi,[esi+0x4b0]); the last
//   member ends at +0x4A8 and the Math::Vector4f at +0xE0 aligns the class
//   to 16.
#include "Math/Vector4f.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3.h"
#include "ECBase/ECString.h"
#include "FixedArray.h"
#include "Map.h"
#include "EC/RoomBoundsMap.h"
#include "Resources.h"
#include "AtmosphereConstants.h"
#include "IRoomLayout.h"
#include <stddef.h>

namespace Graphics
{
class ISceneInstance;
}

class IAreaLayout
{
  public:
    IAreaLayout();              // 0x005C9C10
    virtual ~IAreaLayout();     // slot 0, 0x005C9EC0
    virtual int GetRoomCount(); // slot 1, 0x005C9EB0
    // slot 2, 0x005D1E00 (ret 8): the room under the point (x, y, z read), else
    // the layout chunk
    virtual IRoomLayout *RoomAt(Graphics::ISceneInstance *scene, const Math::Vector4f *point);
    virtual IRoomLayout *GetRoomAtIndex(int index); // slot 3, 0x005CFAC0
    virtual IRoomLayout *GetRoomById(int id);              // slot 4, 0x005CFAF0
    virtual IRoomLayout *GetLayoutChunk();                 // slot 5 (folded Stub::ReturnZero)
    virtual bool Load(ECBase::ECString *name, int arg2);        // slot 6, 0x005D1290
    virtual void Clear();                           // slot 7, 0x005CFA40
    void UnloadRooms();                             // 0x005C81D0
    int CountPendingRooms();                        // 0x005C84D0
    IRoomLayout *FindRoomById(int id);                     // 0x005C8C50

    // +0x04..+0x0F: the vfptr's slot is 16 bytes, the class being 16-aligned
    // (MSVC pads after the vfptr)
    ECBase::ECString s10; // +0x10 (ECString() 0x005C9C45)
    ECBase::ECString s2c; // +0x2C (0x005C9C53; EC::ChunkManager::LoadWind loads
                          // the wind file it names)
    char pad48[8];
    Math::Vector4f v50;      // +0x50 (0, 0, 0): x, y, z stored, w not (0x005C9C5A..)
    Math::Vector4f v60;      // +0x60 (0, 0, 0)
    int i70;                 // +0x70 (Load stores its second argument, 0x005D12E5)
    unsigned char b74;       // +0x74 (1, 0x005C9C71)
    int i78;                 // +0x78
    int layoutType;          // +0x7C (structs.csv: CCArea::IsChunkedLayout 0x0067B4DA
                             // compares 1, IsCurrentAreaRoomLevel 2)
    ECBase::ECString *arr80; // +0x80: freed with delete[] by Clear (0x005CFA57)
    int i84;                 // +0x84
    char pad88[8];
    Math::Vector4f v90;                     // +0x90 (0, 0, 0, 1)
    int ia0, ia4;                           // +0xA0: the chunk grid's two counts
                                            // (EC::ChunkManager::LoadExteriorChunks)
    float fa8, fac, fb0;                    // +0xA8 (0, 0, 0)
    Math::PointUA4f sunlightColor;          // +0xB4 (structs.csv; GetOrigin inline, 0x005C9CFF)
    Math::PointUA4f sunlightCharacterColor; // +0xC4 (0x005C9D67)
    char padd4[0xC];
    Math::Vector4f sunlightDirection; // +0xE0 (structs.csv: movaps in Load
                                      // 0x005D14E4; (0, 0, 1) here)
    unsigned char bf0;                // +0xF0
    char padf1[0xF];
    Math::Vector4f v100;                // +0x100 (1, 1, 1)
    Math::Vector4f v110;                // +0x110 (500, 0.1, 0)
    AtmosphereConstants liveAtmosphere; // +0x120 (structs.csv; AtmosphereConstants(0) 0x005C9DE1)
    AtmosphereConstants areaAtmosphere; // +0x2A0 (structs.csv; 0x005C9DED)
    Resources res420;                   // +0x420 (cleared 0x005C9DF8, released 0x005C9F71)
    FixedArray<IRoomLayout *> rooms;    // +0x424 (FixedArray(0) 0x005C9E09; the
                                        // count at +0x428 is GetRoomCount)
    // +0x42C: the layout's name (CCArea::LoadStaticPhysicsFile 0x0067B210 opens
    // <name>.bin)
    ECBase::ECString layoutName;
    // +0x448: room id by cell (EC::ChunkManager::GetRoomIdOfCell 0x005D0E20 calls
    // Map<int,?>::FindValue 0x005D0AB0 on it); a std::map of 0x18-byte nodes
    // (_Buynode 0x0051F0D0), the default value zeroed by the constructor
    Map<int, int> roomIdOfCell;
    EC::RoomBoundsMap roomBounds; // +0x45C (RoomBoundsMap(RoomBounds()) 0x005C9E82)
    FixedArray<int> *lightSubsets; // +0x4A0: freed with operator delete by Clear (0x005CFA8A)
    int lightSubsetCount;          // +0x4A4
};

typedef char IAreaLayout_off_s2c[offsetof(IAreaLayout, s2c) == 0x2C ? 1 : -1];
typedef char IAreaLayout_off_arr80[offsetof(IAreaLayout, arr80) == 0x80 ? 1 : -1];
typedef char IAreaLayout_off_sunlightColor[offsetof(IAreaLayout, sunlightColor) == 0xB4 ? 1 : -1];
typedef char IAreaLayout_off_sunlightDirection[offsetof(IAreaLayout, sunlightDirection) == 0xE0 ? 1 : -1];
typedef char IAreaLayout_off_liveAtmosphere[offsetof(IAreaLayout, liveAtmosphere) == 0x120 ? 1 : -1];
typedef char IAreaLayout_off_areaAtmosphere[offsetof(IAreaLayout, areaAtmosphere) == 0x2A0 ? 1 : -1];
typedef char IAreaLayout_off_rooms[offsetof(IAreaLayout, rooms) == 0x424 ? 1 : -1];
typedef char IAreaLayout_off_layoutName[offsetof(IAreaLayout, layoutName) == 0x42C ? 1 : -1];
typedef char IAreaLayout_off_roomIdOfCell[offsetof(IAreaLayout, roomIdOfCell) == 0x448 ? 1 : -1];
typedef char IAreaLayout_off_roomBounds[offsetof(IAreaLayout, roomBounds) == 0x45C ? 1 : -1];
typedef char IAreaLayout_off_lightSubsetCount[offsetof(IAreaLayout, lightSubsetCount) == 0x4A4 ? 1 : -1];
typedef char IAreaLayout_size[sizeof(IAreaLayout) == 0x4B0 ? 1 : -1];

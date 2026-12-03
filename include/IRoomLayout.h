#pragma once
// IRoomLayout: the base of CRoom and EC::CExteriorChunk (a room or chunk of the
// level layout). RTTI vftable 0x00B5875C (COL 0x00B8E450), type descriptor
// 0x00BF9C8C. Constructor 0x00A29400 (stores the vftable at 0x00A2942E).
//
// Size 0x2E0: CRoom is 0x380 (`push 0x380` before operator new at 0x005C8DBC,
// constructor 0x005D35C0 called at 0x005C8DDA) and its own members begin at
// +0x2E0 (0x005D35F5 lea ecx,[esi+0x2E0]); the last member here is the byte at
// +0x2D4 (0x00A29651 mov byte [esi+0x2D4],bl), the rest up to 0x2E0 is padding.
//
// Alignment: the object at +0x120 is a Math::AABB (sizeof 0x140, alignof 16:
// min at +0x110 = 0x230, max at +0x120 = 0x240, center at +0x130 = 0x250, which
// are the 16-byte movaps stores of SetBounds 0x00A28714/0x00A28720 and the
// constructor's stores at 0x00A29590..0x00A295CA), and the vector at +0x40 is a
// Math::Vector4f (16-aligned). A class with a 16-aligned member starts its
// first member at +0x10 after the vptr (checked with this compiler), which is
// where the exe's first store goes (0x00A29436 mov [esi+0x10],ebx); +0x4..+0xF
// are alignment padding.
//
// Virtual slots, from the vftable (31 slots):
//   0 0x00A29290 `scalar deleting destructor'        16 0x005CE3A0
//   folded set vector4 0x50 1 purecall                                       17
//   0x005CE320 SetFogMaxDistance 2 0x00A28550 EnsureFrameBufferEffects 18
//   0x005CE330 SetFogMinDistance 3 purecall 19 0x005CE340 SetFogMaxIntensity 4
//   0x00A28880 GetSceneObject                      20 0x005D33B0 GetState 5
//   0x00A28B30 GetSceneObjectCount                 21 purecall 6..11 purecall
//   22 0x00A29220 SetSeen
//  12 0x00423E70 GetName                             23 0x00455850 folded no-op (ret 4)
//  13 0x005CE2F0 GetFogMaxDistance                   24 0x00738C90 folded no op 8
//  14 0x005CE300 GetFogMinDistance                   25 0x005CE350
//  GetCollisionTreeForest 15 0x005CE310 GetFogMaxIntensity                  26
//  0x005CE360 GetPlainTreeForest
//                                                    27 0x0083A430
//                                                    folded return zero float 28
//                                                    0x00455850 folded no-op (ret 4) 29
//                                                    0x005D33C0 IsLoadPending
//                                                    30 0x00455850 folded no-op (ret 4)
// Slots whose target is a shared stub or a purecall keep their slot name
// (vfNN): the exe does not name them.
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Math/AABB.h"
#include "CResRef.h"
#include "RoomMask.h"
#include "TreeInstanceArray.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>

namespace GraphicsStructures
{
class SpeedTreeForest;
class Object;
} // namespace GraphicsStructures
class IAreaLayout;
namespace Renderer
{
class FrameBufferEffects;
}
namespace EC
{
class ChunkManager;
class ModelPlacement;
}
namespace Gff4
{
class StructReader;
}

class IRoomLayout
{
  public:
    IRoomLayout();                                    // 0x00A29400
    // The name setter, inline: its by-value parameter is a CResRef of the
    // caller, made from the room name and passed to CopyLowered
    // (EC::ChunkManager::LoadInteriorRooms 0x005C8F90, at esp+0x18).
    void SetName(CResRef value)
    {
        name.CopyLowered(value);
    }
    virtual ~IRoomLayout();                           // slot 0, 0x00A29290 (body 0x00A290xx)
    virtual bool IsLoaded() = 0;                      // slot 1 (CRoom: folded return true 0x004137C0)
    virtual void EnsureFrameBufferEffects();          // slot 2, 0x00A28550
    virtual bool LoadRml(const CResRef &filename, void *owner) = 0; // slot 3 (CRoom 0x005D3750)
    virtual void *GetSceneObject(unsigned int index); // slot 4, 0x00A28880
    virtual unsigned int GetSceneObjectCount();       // slot 5, 0x00A28B30
    virtual void Load(int index, void *layout,
                      bool background) = 0; // slot 6 (CRoom 0x005D2F00)
    virtual void SetState(int state, EC::ChunkManager *chunks,
                          int unused) = 0;                 // slot 7 (CRoom 0x005D31D0)
    virtual void Unload(void *layout, int arg2) = 0;       // slot 8 (CRoom 0x005D30E0)
    virtual int GetIndex() = 0;                            // slot 9 (CRoom 0x005D33D0)
    virtual int *GetModelPlacements() = 0;                 // slot 10 (CRoom 0x005D33F0)
    virtual int GetModelPlacementCount() = 0;              // slot 11 (CRoom 0x005D3400)
    float *GetLayoutBoundsCenter(float *out); // 0x006C5280 (copies +0xF0, folded getter)
    virtual void *GetName();                               // slot 12, 0x00423E70
    virtual float GetFogMaxDistance();                     // slot 13, 0x005CE2F0
    virtual float GetFogMinDistance();                     // slot 14, 0x005CE300
    virtual float GetFogMaxIntensity();                    // slot 15, 0x005CE310
    virtual void SetFogColor(const Math::Vector4f &value); // slot 16, folded set vector4 0x50 0x005CE3A0
    virtual void SetFogMaxDistance(float);                 // slot 17, 0x005CE320
    virtual void SetFogMinDistance(float);                 // slot 18, 0x005CE330
    virtual void SetFogMaxIntensity(float);                // slot 19, 0x005CE340
    virtual int GetState();                                // slot 20, 0x005D33B0
    virtual bool CanSeeRoom(int roomNumber) = 0;           // slot 21 (CRoom 0x005D22E0)
    virtual void SetSeen(int state, int immediate);        // slot 22, 0x00A29220 (two arguments:
                                                           // CRoom::SetSeen 0x005D2210 overrides it)
    virtual void UpdateDarkness(float seconds);            // slot 23, folded no-op (ret 4) 0x00455850 (CRoom 0x005D2DF0)
    virtual void Update(float seconds,
                        void *layout); // slot 24, folded no op 8 0x00738C90 (CRoom 0x005D2E60)
    virtual GraphicsStructures::SpeedTreeForest *GetCollisionTreeForest(); // slot 25, 0x005CE350
    virtual GraphicsStructures::SpeedTreeForest *GetPlainTreeForest();     // slot 26, 0x005CE360
    virtual float GetDarknessLevel();                                      // slot 27, folded return zero float 0x0083A430
                                                                           // (CRoom 0x005D33E0)
    virtual void SetFadeEnabled(bool lit);                                 // slot 28, folded no-op (ret 4) (CRoom 0x005D2100)
    virtual bool IsLoadPending();                                          // slot 29, 0x005D33C0
    virtual void CountModelUses(void *counts);                             // slot 30, folded no-op (ret 4) (CRoom 0x005D3430)
    virtual void Show(bool shown);                                         // slot 31, folded no-op (ret 4) 0x00455850 (CRoom
                                   // 0x005D2360); vftable 0x00B5875C has 32 slots

    void QueueFreeLevelMemory(int level);                                     // 0x005D2230
    void SetBounds(const void *first, const void *second);                    // 0x00A28650
    void ReadTreeInstances(Gff4::StructReader *reader); // 0x00A28D50
    // Called with the layout in ecx (CExteriorChunk::LoadRml, LoadTileLevel; CRoom::LoadRml
    // 0x005D3750); the bodies do not read it.
    void ReadScatterObject(Gff4::StructReader *reader, EC::ModelPlacement *placement); // 0x00A288E0
    void ReadModelPlacement(Gff4::StructReader *reader, EC::ModelPlacement *record);   // 0x00A29A80
    ECBase::ECDynArray<GraphicsStructures::Object *> *GetSceneObjectVector(); // 0x00A285C0
    // The room's own bit and the bits of the rooms it sees through the layout
    // (none: all bits set).
    void BuildVisibilityMasks(IAreaLayout *layout); // 0x00A28FC0
    void *GetSceneObjectsBegin();                   // 0x00A29230: the scene objects' first element
    // 0x005BDCF0, a folded empty member (folded no op) called on the room after its
    // objects are removed (RemoveLayoutObjects 0x0053A491); its own name is not
    // in the address library
    void NoOp();

    EC::ChunkManager *chunkManager;        // +0x10: assigned by ChunkManager when it creates the room or chunk
    int roomId;                            // +0x14: -1 in the constructor (0x00A2943C); CRoom::CRoom stores
                                           // the room's number (0x005D3699)
    char pad_0018[8];                      // +0x18
    float positionX, positionY, positionZ; // +0x20..0x28: placement position from RML field 4
    char pad_002C[4];                      // +0x2C
    float rotationX, rotationY, rotationZ, rotationW; // +0x30..0x3C: placement quaternion from RML field 5
    Math::Vector4f dynShadowDirection;                // +0x40 (structs.csv: 0x005D3A75 16-byte copy in
                                                      // CRoom::LoadRml; constructor 0x00A294B7..0x00A294CC)
    float fogColorRed, fogColorGreen, fogColorBlue;   // +0x50..0x58: SetFogColor, initially white
    char pad_005C[4];                                 // +0x5C
    float fogMaxDistance;                             // +0x60: stored from 0x00AFFDF8 (0x00A294E2); read by
                                                      // slot 13
    float fogMinDistance;                             // +0x64: SetFogMinDistance 0x005CE334 fstp [ecx+0x64]
    float fogMaxIntensity;                            // +0x68: stored from 0x00AE7BD8 (0x00A294EE)
    unsigned char dynShadowEnabled;                   // +0x6C: 1 in the constructor (0x00A294D8);
                                                      // LoadRml 0x005D3972 stores it
    CResRef name;                                    // +0x6D: 0x41 bytes, constructed by 0x00A29E50 (lea ecx,[esi+0x6D]
                                                     // at 0x00A29488); EC::ChunkManager::LoadInteriorRooms 0x005C9084
                                                     // lowers the room's name into it through CResRef::CopyLowered
    char pad_00AE[2];                                // +0xAE
    ECBase::ECDynArray<unsigned int> visibilityList; // +0xB0: the ids of the rooms this one sees (read from
                                                     // the room file's field 0xBE7, 0x005D3B59; its
                                                     // out-of-range element is ECDynArray<unsigned
                                                     // int>::s_default, CCArea::RoomsSeen 0x0068880A);
                                                     // constructor 0x00519A40 at 0x00A294FD (structs.csv
                                                     // visibilityList)
    ECBase::ECDynArray<int> lightVisList;            // +0xC0: constructor 0x0040D610 at 0x00A2950D
    ECBase::ECDynArray<unsigned int> connectivityList; // +0xD0: constructor 0x00519A40 at 0x00A2951E, the same
                                                       // as visibilityList's (lightVisList's and sceneObjects'
                                                       // are 0x0040D610)
    int treeForestFlags;        // +0xE0: bit 0 is set when the chunk adds the forests to the scene
    char pad_00E4[0xC];         // +0xE4
    Vector3 layoutBoundsCenter; // +0xF0..0xF8: midpoint of the parent layout bounds
    char pad_00FC[4];           // +0xFC
    int seenState;              // +0x100: SetSeen 0x005D2214 mov [ecx+0x100],eax
    GraphicsStructures::SpeedTreeForest *collisionTreeForest; // +0x104: released by ~IRoomLayout (0x00A29110)
    GraphicsStructures::SpeedTreeForest *plainTreeForest;     // +0x108: released by ~IRoomLayout (0x00A29145)
    TreeInstanceArray treeInstances;                          // +0x10C: constructor 0x00A287A0 at 0x00A29589 (8 bytes)
    char pad_0114[0xC];                                       // +0x114: up to the 16-aligned AABB
    Math::AABB bounds;                                        // +0x120, 0x140 bytes: vftable 0x00AE70BC stored at
                                                              // 0x00A29596; SetBounds writes min +0x230, max +0x240
    Renderer::FrameBufferEffects *frameBufferEffects;         // +0x260: 0 in the constructor (0x00A295D2); slot 2
                                                              // creates it (0x00A285A4)
    int loadState;                                            // +0x264: 3 in the constructor (0x00A295D8)
    int requestedState;                                       // +0x268: 0 (0x00A295E2); CRoom::SetState stores it
                                                              // (0x005D3202)
    int unk26C;                                               // +0x26C: 0 (0x00A295E8)
    unsigned char rmlLoaded;                                  // +0x270: 0 (0x00A295EE); LoadRml tests and sets it
    char pad_0271[7];                                         // +0x271
    RoomMask masks;                                           // +0x278: the room's own bit and the bits of the rooms it
                    // sees; zeroed by the constructor (0x00A295F4..0x00A2962A),
                    // BuildVisibilityMasks 0x00A29025
    int poolIds[4]; // +0x298: -1 in the constructor (0x00A29657..0x00A29669)
    ECBase::ECDynArray<GraphicsStructures::Object *> sceneObjects; // +0x2A8: constructor 0x0040D610 at 0x00A29630
                                                                   // (structs.csv sceneObjects)
    char pad_02B8[8];                                              // +0x2B8
    Math::Vector4f boundsCenter;                                   // +0x2C0: 0.0f x3 in the constructor
                                                                   // (0x00A29637..0x00A29645); SetBounds writes the
                                                                   // middle (movaps 0x00A28738)
    float boundsRadius;   // +0x2D0: 0.0f (0x00A2964B); SetBounds writes half the
                          // diagonal (0x00A28788)
    unsigned char unk2D4; // +0x2D4: 0 in the constructor (0x00A29651)
    char pad_02D5[0xB];   // +0x2D5..0x2E0: padding up to CRoom's first member
};
typedef char IRoomLayout_size[sizeof(IRoomLayout) == 0x2E0 ? 1 : -1];
typedef char IRoomLayout_off_roomId[offsetof(IRoomLayout, roomId) == 0x14 ? 1 : -1];
typedef char IRoomLayout_off_dynShadowDirection[offsetof(IRoomLayout, dynShadowDirection) == 0x40 ? 1 : -1];
typedef char IRoomLayout_off_fogMaxDistance[offsetof(IRoomLayout, fogMaxDistance) == 0x60 ? 1 : -1];
typedef char IRoomLayout_off_dynShadowEnabled[offsetof(IRoomLayout, dynShadowEnabled) == 0x6C ? 1 : -1];
typedef char IRoomLayout_off_name[offsetof(IRoomLayout, name) == 0x6D ? 1 : -1];
typedef char IRoomLayout_off_visibilityList[offsetof(IRoomLayout, visibilityList) == 0xB0 ? 1 : -1];
typedef char IRoomLayout_off_seenState[offsetof(IRoomLayout, seenState) == 0x100 ? 1 : -1];
typedef char IRoomLayout_off_treeInstances[offsetof(IRoomLayout, treeInstances) == 0x10C ? 1 : -1];
typedef char IRoomLayout_off_bounds[offsetof(IRoomLayout, bounds) == 0x120 ? 1 : -1];
typedef char IRoomLayout_off_frameBufferEffects[offsetof(IRoomLayout, frameBufferEffects) == 0x260 ? 1 : -1];
typedef char IRoomLayout_off_sceneObjects[offsetof(IRoomLayout, sceneObjects) == 0x2A8 ? 1 : -1];
typedef char IRoomLayout_off_boundsRadius[offsetof(IRoomLayout, boundsRadius) == 0x2D0 ? 1 : -1];

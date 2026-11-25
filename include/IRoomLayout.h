#pragma once
// Drafted by tools/gen_headers.py for IRoomLayout: verify and fix; every line is from what matched files prove.
#include "ECBase/ECDynArray.h"


#include <vector>
#include <stddef.h>
class IAreaLayout;
namespace EC { class ChunkManager; }
namespace Gff4 { class StructReader; }
namespace GraphicsStructures { class Object; class SpeedTreeForest; }
namespace Renderer { class FrameBufferEffects; }

class IRoomLayout {
public:
    virtual ~IRoomLayout();  // new slot 0, 0x00A29290
    virtual bool IsLoaded() = 0;  // new slot 1, 0x008E17D6
    virtual void EnsureFrameBufferEffects();  // new slot 2, 0x00A28550
    virtual bool LoadRml(void* arg1, void* arg2) = 0;  // new slot 3, 0x008E17D6
    virtual GraphicsStructures::Object* GetSceneObject(unsigned int index);  // new slot 4, 0x00A28880
    virtual unsigned int GetSceneObjectCount();  // new slot 5, 0x00A28B30
    virtual void Load(int index, void* layout, bool background) = 0;  // new slot 6, 0x008E17D6
    virtual void SetState(int state, EC::ChunkManager *chunks, int unused) = 0;  // new slot 7, 0x008E17D6
    virtual void Unload(void* layout, int arg2) = 0;  // new slot 8, 0x008E17D6
    virtual int GetIndex() = 0;  // new slot 9, 0x008E17D6
    virtual void* GetModelPlacements() = 0;  // new slot 10, 0x008E17D6
    virtual unsigned int GetModelPlacementCount() = 0;  // new slot 11, 0x008E17D6
    virtual int* GetName();  // new slot 12, 0x00423E70
    virtual float GetFogMaxDistance();  // new slot 13, 0x005CE2F0
    virtual float GetFogMinDistance();  // new slot 14, 0x005CE300
    virtual float GetFogMaxIntensity();  // new slot 15, 0x005CE310
    virtual void vf40();  // new slot 16, 0x005CE3A0
    virtual void SetFogMaxDistance(float value);  // new slot 17, 0x005CE320
    virtual void SetFogMinDistance(float value);  // new slot 18, 0x005CE330
    virtual void SetFogMaxIntensity(float value);  // new slot 19, 0x005CE340
    virtual int GetState();  // new slot 20, 0x005D33B0
    virtual bool CanSeeRoom(int roomNumber) = 0;  // new slot 21, 0x008E17D6
    virtual void SetSeen(int state, int immediate);  // new slot 22, 0x00A29220
    virtual void UpdateDarkness(float seconds);  // new slot 23, 0x00455850
    virtual void Update(float seconds, void* layout);  // new slot 24, 0x00738C90
    virtual int GetCollisionTreeForest();  // new slot 25, 0x005CE350
    virtual int GetPlainTreeForest();  // new slot 26, 0x005CE360
    virtual float GetDarknessLevel();  // new slot 27, 0x0083A430
    virtual void SetFadeEnabled(bool lit);  // new slot 28, 0x00455850
    virtual bool IsLoadPending();  // new slot 29, 0x005D33C0
    virtual void CountModelUses(void* counts);  // new slot 30, 0x00455850
    virtual void Show(bool shown);  // new slot 31, 0x00455850
    void BuildVisibilityMasks(IAreaLayout* param_1);  // 0x00A28FC0
    int* GetSceneObjectVector();  // 0x00A285C0
    void* GetSceneObjectsBegin();  // 0x00A29230
    IRoomLayout();  // 0x00A29400
    void QueueFreeLevelMemory(int level);  // 0x005D2230
    void ReadTreeInstances(Gff4::StructReader* reader);  // 0x00A28D50
    void SetBounds(const void* first, const void* second);  // 0x00A28650

    char pad_0004[0x10];  // +0x4 nothing proves a field here
    char roomId[4];  // +0x14, type int not declarable here
    char pad_0018[0x28];  // +0x18 nothing proves a field here
    char dynShadowDirection[16];  // +0x40 Math::Vector4f
    char f[4];  // +0x50, type int not declarable here
    char pad_0054[0x10];  // +0x54 nothing proves a field here
    char fogMinDistance[4];  // +0x64, type float not declarable here
    char pad_0068[0x4];  // +0x68 nothing proves a field here
    char dynShadowEnabled[1];  // +0x6C, type unsigned char not declarable here
    char pad_006D[0x43];  // +0x6D nothing proves a field here
    char visibilityList[16];  // +0xB0, type ECBase::ECDynArray<int> not declarable here
    char lightVisList[16];  // +0xC0, type std::vector<int> not declarable here
    char connectivityList[16];  // +0xD0, type std::vector<int> not declarable here
    char pad_00E0[0x20];  // +0xE0 nothing proves a field here
    char seenState[4];  // +0x100, type int not declarable here
    GraphicsStructures::SpeedTreeForest* forest104;  // +0x104 structs.csv
    GraphicsStructures::SpeedTreeForest* forest108;  // +0x108 structs.csv
    char pad_010C[0x14];  // +0x10C nothing proves a field here
    char bounds[0x140];  // +0x120 Math::AABB (16-aligned: kept as bytes, an aligned member would move the data after the vftable to +0x10)
    Renderer::FrameBufferEffects* frameBufferEffects;  // +0x260 structs.csv
    int loadState;  // +0x264 structs.csv
    int requestedState;  // +0x268 structs.csv
    char pad_026C[0x4];  // +0x26C nothing proves a field here
    unsigned char rmlLoaded;  // +0x270 structs.csv
    char pad_0271[0x7];  // +0x271 nothing proves a field here
    unsigned int roomBits[4];  // +0x278 structs.csv
    unsigned int visibleBits[4];  // +0x288 structs.csv
    unsigned int poolIds[4];  // +0x298 structs.csv
    char sceneObjects[16];  // +0x2A8 structs.csv
    char pad_02B8[0x8];  // +0x2B8 nothing proves a field here
    char boundsCenter[16];  // +0x2C0 Math::Vector4f (as bounds)
    float boundsRadius;  // +0x2D0 structs.csv
};
typedef char IRoomLayout_off_forest104[offsetof(IRoomLayout, forest104) == 0x104 ? 1 : -1];
typedef char IRoomLayout_off_forest108[offsetof(IRoomLayout, forest108) == 0x108 ? 1 : -1];
typedef char IRoomLayout_off_bounds[offsetof(IRoomLayout, bounds) == 0x120 ? 1 : -1];
typedef char IRoomLayout_off_frameBufferEffects[offsetof(IRoomLayout, frameBufferEffects) == 0x260 ? 1 : -1];
typedef char IRoomLayout_off_loadState[offsetof(IRoomLayout, loadState) == 0x264 ? 1 : -1];
typedef char IRoomLayout_off_requestedState[offsetof(IRoomLayout, requestedState) == 0x268 ? 1 : -1];
typedef char IRoomLayout_off_rmlLoaded[offsetof(IRoomLayout, rmlLoaded) == 0x270 ? 1 : -1];
typedef char IRoomLayout_off_roomBits[offsetof(IRoomLayout, roomBits) == 0x278 ? 1 : -1];
typedef char IRoomLayout_off_visibleBits[offsetof(IRoomLayout, visibleBits) == 0x288 ? 1 : -1];
typedef char IRoomLayout_off_poolIds[offsetof(IRoomLayout, poolIds) == 0x298 ? 1 : -1];
typedef char IRoomLayout_off_sceneObjects[offsetof(IRoomLayout, sceneObjects) == 0x2A8 ? 1 : -1];
typedef char IRoomLayout_off_boundsCenter[offsetof(IRoomLayout, boundsCenter) == 0x2C0 ? 1 : -1];
typedef char IRoomLayout_off_boundsRadius[offsetof(IRoomLayout, boundsRadius) == 0x2D0 ? 1 : -1];

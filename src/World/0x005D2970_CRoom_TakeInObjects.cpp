#include "EC/ModelPlacementArray.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x005D2970 CRoom::TakeInObjects.

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6c(); virtual void vf70();
    virtual void vf74(); virtual void vf78(); virtual void vf7c(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8c(); virtual void vf90();
    virtual void vf94(void* room);
    virtual void vf98();
    virtual void vf9c(int flags);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first; T* last; T* end;
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& Checked(unsigned int i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < Count()) return Checked(i);
        return s_default;
    }
    static T s_default;
};
}

namespace Graphics {
class ISceneInstance {
public:
    void PlaceModelObject(void* object, void* parent, void* placement);
};
}

class Stub {
public:
    void NoOp();
};

namespace EC {


class ChunkManager {
public:
    int pad0[0x4E0 / 4];
    Graphics::ISceneInstance* sceneInstance;
    void RemovePendingRoom(void* room);
};
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2);
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int index, void* layout, bool background);
    virtual void SetState();
    virtual void Unload(void* layout, int arg2);
    virtual int GetIndex();
    virtual void* GetModelPlacements();
    virtual unsigned int GetModelPlacementCount();
    virtual void* GetName();
    virtual float GetFogMaxDistance();
    virtual float GetFogMinDistance();
    virtual float GetFogMaxIntensity();
    virtual void vf40();
    virtual void SetFogMaxDistance(float value);
    virtual void SetFogMinDistance(float value);
    virtual void SetFogMaxIntensity(float value);
    virtual int GetState();
    virtual bool CanSeeRoom(int roomNumber);
    virtual void SetSeen(int state, int immediate);
    virtual void UpdateDarkness(float seconds);
    virtual void Update(float seconds, void* layout);
    virtual void* GetCollisionTreeForest();
    virtual void* GetPlainTreeForest();
    virtual float GetDarknessLevel();
    virtual void SetFadeEnabled(bool lit);
    virtual bool IsLoadPending();
    virtual void CountModelUses(void* counts);
    virtual void Show(bool shown);
    void* GetSceneObjectsBegin();
};

class CRoom : public IRoomLayout {
public:
    virtual ~CRoom();
    virtual void* GetModelPlacements();
    virtual void Show(bool shown);
    void ApplyDarknessLevel(float level);
    void TakeInObjects(EC::ChunkManager* layout);

    int pad0[(0x264 - 4) / 4];
    int loadState;                 // +0x264
    int requestedState;            // +0x268
    int pad1[(0x2F4 - 0x26C) / 4];
    unsigned char fadeEnabled;     // +0x2F4
    unsigned char pad2b[3];
    int pad2[(0x324 - 0x2F8) / 4];
    void** modelHandles;           // +0x324
    int pad3[(0x334 - 0x328) / 4];
    float darknessCurrent;         // +0x334
    int pad4[(0x348 - 0x338) / 4];
    ECBase::ECDynArray<GraphicsStructures::Object*> pendingObjects;
    int pad5[(0x370 - 0x358) / 4];
    bool shown;

};

__forceinline bool TakeObject(CRoom* room, unsigned int i, GraphicsStructures::Object** scene)
{
    bool available = room->pendingObjects[i] != 0;
    if (available == true) {
        if (scene[i]) delete scene[i];
        scene[i] = room->pendingObjects[i];
        scene[i]->vf94(room);
        scene[i]->vf9c(0x8000);
        room->pendingObjects[i] = 0;
    }
    return available;
}

// FUNCTION: 0x005D2970
void CRoom::TakeInObjects(EC::ChunkManager* layout)
{
    EC::ModelPlacementArray* mpa = (EC::ModelPlacementArray*)GetModelPlacements();
    unsigned int count = mpa->count;
    char* placement = (char*)mpa->Data();
    GraphicsStructures::Object** scene = (GraphicsStructures::Object**)GetSceneObjectsBegin();
    int placed = 0;
    unsigned int i = 0;
    if (i < count) {
        char* volatile savedPlacement = placement;
        do {
            if (TakeObject(this, i, scene)) {
                placement = savedPlacement;
                ++placed;
                layout->sceneInstance->PlaceModelObject(scene[i], this, placement);
            }
            ++i;
            placement += 0x140;
            savedPlacement = placement;
        } while (i < count);
    }
    ((Stub*)this)->NoOp();
    if (placed <= 0 && count != 0) {
        loadState = 3;
        layout->RemovePendingRoom(this);
        return;
    }
    ApplyDarknessLevel(darknessCurrent);
    Show(shown);
    loadState = 1;
    layout->RemovePendingRoom(this);
}

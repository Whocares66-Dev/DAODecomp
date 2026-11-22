#include "EC/ModelPlacementArray.h"  // verified class header (tools/adopt.py)
// IRoomLayout also defines GetSceneObjectsBegin in 0x00A29230_IRoomLayout_GetSceneObjectsBegin.cpp.
#define GetSceneObjectVector() GetSceneObjectVector(); void* GetSceneObjectsBegin()
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef GetSceneObjectVector

// Candidate for 0x005D2970 CRoom::TakeInObjects.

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

class CRoom : public IRoomLayout {
public:
    virtual ~CRoom();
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
    ECBase::ECDynArray<Graphics::IBaseObject*> pendingObjects;
    int pad5[(0x370 - 0x358) / 4];
    bool shown;

};

__forceinline bool TakeObject(CRoom* room, unsigned int i, Graphics::IBaseObject** scene)
{
    bool available = room->pendingObjects.At(i) != 0;
    if (available == true) {
        if (scene[i]) delete scene[i];
        scene[i] = room->pendingObjects.At(i);
        scene[i]->SetRoom(room);
        scene[i]->SetFlagBits(0x8000);
        room->pendingObjects.At(i) = 0;
    }
    return available;
}

// FUNCTION: 0x005D2970
void CRoom::TakeInObjects(EC::ChunkManager* layout)
{
    EC::ModelPlacementArray* mpa = (EC::ModelPlacementArray*)GetModelPlacements();
    unsigned int count = mpa->count;
    char* placement = (char*)mpa->Data();
    Graphics::IBaseObject** scene = (Graphics::IBaseObject**)reinterpret_cast<IRoomLayout*>(this)->GetSceneObjectsBegin();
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

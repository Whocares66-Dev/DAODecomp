#include "EC/ModelPlacementArray.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

// Candidate for 0x005D2970 CRoom::TakeInObjects.

#include "Stub.h"

namespace EC {


class ChunkManager {
public:
    int pad0[0x4E0 / 4];
    Graphics::ISceneInstance* sceneInstance;
    void RemovePendingRoom(void* room);
};
}

// CRoom's own members after IRoomLayout's 0x2E0 bytes (CRoom.h does not type pendingObjects yet)
class CRoom : public IRoomLayout {
public:
    void ApplyDarknessLevel(float level);
    void TakeInObjects(EC::ChunkManager* layout);

    char pad2E0[0x14];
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
    bool available = room->pendingObjects[i] != 0;
    if (available == true) {
        if (scene[i]) delete scene[i];
        scene[i] = room->pendingObjects[i];
        scene[i]->SetRoom(room);
        scene[i]->SetFlagBits(0x8000);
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
    Graphics::IBaseObject** scene = (Graphics::IBaseObject**)GetSceneObjectsBegin();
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
    NoOp();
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

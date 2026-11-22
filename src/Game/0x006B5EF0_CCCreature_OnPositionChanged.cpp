#include "CGameObject.h"
#include "Physics/PhysicsControllerCapsule.h"
#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    static float DistanceSquared(const Vector4f* a, const Vector4f* b);
};
}

class ExploredAreaMap {
public:
    void MarkPosition(const float* position);
};

struct Location;

namespace Pathfinding {
class World {
public:
    __declspec(noalias) bool GetCellData(const Location* location, unsigned char* soundRow, int* lightSubset);
};
}

class MovementPath {
public:
    void LiftObstacle();
};

namespace Eclipse {
class IGraphics {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(void* effect);
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void SetCurrentScene(void* scene);
    virtual void* GetCurrentScene();
    virtual void SetPlayerPosition(const Math::Vector4f* position);
};
}

class CRoom {
public:
    char pad0[0x100];
    int unk100;
};

class CCArea : public CGameObject {
public:
    char pad18[0x4F8 - sizeof(CGameObject)];
    ExploredAreaMap* exploredMap;
};

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};

struct Location {
    Math::Vector4f position;
    Math::Vector4f orientation;
    int areaId;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameMode;
    Pathfinding::World* pathfindingWorld;
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;
extern Eclipse::IGraphics* g_graphics;

class CCCreature;

class CCObject : public CGameObject {
public:
    virtual void GetStrikePoint(float* out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(const Math::Vector4f* oldPos, bool flag);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature* other, Math::Vector4f* position);
    virtual void LoadFromStruct(void* gff4Struct);
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float* out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual CCArea* GetArea();
    void UpdateRoom();

    char pad18[0x120 - sizeof(CGameObject)];
    Math::Vector4f position;
    char pad130[0x41C - 0x130];
    CRoom* room;
    unsigned char manualPlacement;
    char pad421[0x440 - 0x421];
};

class CCCreature : public CCObject {
public:
    virtual void OnPositionChanged(const Math::Vector4f* oldPos, bool flag);
    char pad440[0x770 - 0x440];
    Physics::PhysicsControllerCapsule* physicsController;   // 0x770
    bool snappingToGround;                  // 0x774
    char pad4[0x784 - 0x775];
    float controllerCenterY;                // 0x784
    char pad5[0x798 - 0x788];
    int unk798;                           // 0x798
    char pad6[0xB40 - 0x79C];
    unsigned char placementDirty;
    bool applyAtOnce;
    char pad7[0xB6C - 0xB42];
    unsigned char surfaceSoundRow;          // 0xB6C

    void SnapToGround(bool skipOverlapTest);
    MovementPath* Movement();
    void PlaceObstacle();
    void SetLightSubsetIndex(int index);
    void MarkPlacementDirty(bool applyAtOnce);
    void UpdateVegetationSound(const float* position);
    int RefreshTriggerMembership(const Math::Vector4f* oldPos, const Math::Vector4f* newPos);
    void UpdateCoarseSelectionActor();
};

void CCCreature::MarkPlacementDirty(bool applyAtOnce)
{
    placementDirty = 1;
    this->applyAtOnce = applyAtOnce;
}

// FUNCTION: 0x006B5EF0
void CCCreature::OnPositionChanged(const Math::Vector4f* oldPos, bool flag)
{
    struct {
        int placed;
        int creatureId;
    } state;
    __declspec(align(16)) Math::Vector4f controllerPosition;
    Math::Vector4f targetPosition;
    if (physicsController != 0 && !manualPlacement && !snappingToGround) {
        physicsController->GetDebugPosition(&controllerPosition.x);
        controllerPosition.z = controllerPosition.z - controllerCenterY;
        float distanceSquared = Math::Vector4f::DistanceSquared(&position, &controllerPosition);
        if (static_cast<double>(distanceSquared) > static_cast<double>(0.05f) || flag) {
            if (g_clientExoApp == 0 || g_clientExoApp->gameMode->currentMode == 9) {
                targetPosition.x = position.x;
                targetPosition.y = position.y;
                targetPosition.z = position.z + controllerCenterY;
                physicsController->SetPosition(&targetPosition.x);
            } else {
                SnapToGround(false);
            }
        }
    }
    CCObject::OnPositionChanged(oldPos, flag);
    UpdateRoom();
    Math::Vector4f* pos = &position;
    state.placed = 0;
    CCArea* area = GetArea();
    if (area != 0) {
        if (room != 0) {
            state.placed = (room->unk100 == 1);
        }
        state.creatureId = CGameObject_data.Get();
        if (g_clientExoApp->GetControlledCreatureId() == state.creatureId && area->exploredMap != 0) {
            area->exploredMap->MarkPosition(&pos->x);
        }
    }
    unsigned char soundRow = 0;
    int lightSubset = -1;
    if (area != 0) {
        __declspec(align(16)) Location loc;
        loc.orientation.x = 0.0f;
        loc.orientation.y = 0.0f;
        loc.orientation.z = 0.0f;
        loc.areaId = area->CGameObject_data.Get();
        *(__m128*)&loc.position = *(__m128*)pos;
        g_clientExoApp->pathfindingWorld->GetCellData(&loc, &soundRow, &lightSubset);
        surfaceSoundRow = soundRow;
        Movement()->LiftObstacle();
        PlaceObstacle();
    }
    SetLightSubsetIndex(lightSubset);
    if (CGameObject_data.Get() == g_clientExoApp->GetControlledCreatureId()) {
        g_graphics->SetPlayerPosition(pos);
    }
    if (unk798 != state.placed) {
        unk798 = state.placed;
    }
    MarkPlacementDirty(false);
    UpdateVegetationSound(0);
    
    if (!flag) {
        RefreshTriggerMembership(oldPos, pos);
    }
    UpdateCoarseSelectionActor();
}

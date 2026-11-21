// Candidate for 0x006BBFC0 CCCreature::SetGhost.

#include "MovementPath.h"  // verified class header (tools/adopt.py)
namespace Physics { class PhysicsControllerCapsule; }



class CCCreature {
public:
    int pad0[0x770 / 4];
    Physics::PhysicsControllerCapsule* physicsController;  // 0x770
    int pad1[(0xC90 - 0x774) / 4];
    int ghost;                // 0xC90

    static void RemoveItemGhostEffect();
    static void ApplyGhostVfxToItem();
    void ForEachHandSlotItem(void* callback);
    MovementPath* Movement();
    void DestroyPhysicsController();
    void PlaceObstacle();
    void CreatePhysicsController(float unusedA, float unusedB);

    void SetGhost(int ghost);
};

__forceinline bool IsNull(void* p) { return ((unsigned __int64)(unsigned)p << 32) == 0; }

// FUNCTION: 0x006BBFC0
void CCCreature::SetGhost(int ghost)
{
    if (this->ghost != ghost)
    {
        if (ghost == 0)
            ForEachHandSlotItem((void*)&CCCreature::RemoveItemGhostEffect);
        else
            ForEachHandSlotItem((void*)&CCCreature::ApplyGhostVfxToItem);
        MovementPath* path = Movement();
        path->LiftObstacle();
    }
    Physics::PhysicsControllerCapsule* pc = physicsController;
    this->ghost = ghost;
    if (pc && ghost) { DestroyPhysicsController(); PlaceObstacle(); return; }
    if (IsNull(pc) && !ghost) CreatePhysicsController(-1.f,-1.f);
    PlaceObstacle();
}


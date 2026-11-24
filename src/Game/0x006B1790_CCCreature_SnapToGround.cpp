#include "Math/Vector4f.h"
// Candidate for 0x006B1790 CCCreature::SnapToGround.

// Supplement the shared Vector3 with the static operation used here.
#define CopyXYZ(src) CopyXYZ(src); static Vector3* Normalized(Vector3* out, const Vector3* v)
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#undef CopyXYZ
#include "CGameObject.h"
#include "Physics/PhysicsControllerCapsule.h"  // verified class header (tools/adopt.py)
typedef Math::Vector4f Vec4;
struct __declspec(align(16)) AlignedVector {
    float x, y, z, w;
};


class MovementController {
public:
    char pad0[0x80];
    Vector3 movementDirection;
    char pad1[0x100 - 0x8C];
    bool IsMoving();
};

class CCArea {
public:
    int NearestFree(const Vec4* pos, const Vec4* dir, float radius, MovementPath* path, int reachable, Vec4* out);
    int GetSafeLocation(const Vec4* position, float maxRadius, MovementPath* path, int reachable, Vec4* out, bool snap, int creatureCheck, float minRadius);
};

class CCObject {
public:
    void RefreshGroundCache();
    void SetPosition(const Vec4*, bool);
};



// RTTI: CCCreature's first base is CGameObject (vfptr, then its object-id attribute at 4)
class CCCreature : public CGameObject {
public:
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual CCArea* GetArea();

    char pad0[0x120 - 0x18];
    Vec4 position;                // 0x120
    char pad1[0x1c0 - 0x130];
    float groundHeight;              // 0x1c0
    char pad2[0x770 - 0x1C4];
    Physics::PhysicsControllerCapsule* physicsController;  // 0x770
    bool snappingToGround;           // 0x774
    char pad3[0x77C - 0x775];
    float controllerRadius;          // 0x77c
    float controllerHeight;          // 0x780
    float controllerCenterY;         // 0x784
    char pad4[0xa30 - 0x788];
    MovementController movementController;  // 0xa30

    bool ControllerOverlaps(void* position);
    MovementPath* Movement();
    void SetPosition(void* pos, bool force);
    void SnapToGround(bool skipOverlapTest);
};

__declspec(noinline) MovementPath* CCCreature::Movement() { return *(MovementPath**)((char*)this + 0xa40); }

// FUNCTION: 0x006B1790
void CCCreature::SnapToGround(bool skipOverlapTest)
{
    if (physicsController == 0) return;
    Vec4 p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    ((CCObject*)this)->RefreshGroundCache();
    p.z = groundHeight;
    if (skipOverlapTest || ControllerOverlaps(&p)) {
        CCArea* area = GetArea();
        if (area != 0) {
            Vec4 q;
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
            Movement()->parameters->moverId = CGameObject_data.Get();
            int ok;
            if (movementController.IsMoving() == true) {
                AlignedVector tmp;
                Vector3* n = Vector3::Normalized((Vector3*)&tmp, &movementController.movementDirection);
                Vec4 d; float y,z;
                y = n->y * -1.0;
                z = n->z * -1.0;
                d.x = n->x * -1.0;
                d.y = y; d.z = z;
                ok = area->NearestFree(&q, &d, 1.0f, Movement(), 0, &p) != 0;
            } else {
                ok = area->GetSafeLocation(&q, 10.0f, Movement(), 0, &p, true, 0, 0.0f);
            }
            if (ok != 0) {
                snappingToGround = true;
                ((CCObject*)this)->SetPosition(&p, false);
                Physics::PhysicsControllerCapsule* ctrl = physicsController;
                snappingToGround = false;
                if (controllerRadius == -1.0f) {
                    controllerRadius = ctrl->GetRadius();
                    ctrl->SetRadius(0.01f);
                }
                if (controllerHeight == -1.0f) {
                    controllerHeight = ctrl->GetHeight();
                    ctrl->SetHeight(0.01f);
                }
            }
        }
    }
    p.z = controllerCenterY + p.z;
    physicsController->SetPosition(&p.x);
}





#include "Math/Vector4f.h"
// Candidate for 0x006B1790 CCCreature::SnapToGround.

#include "CCCreature.h"
#include "CCArea.h"
#include "MovementPath.h"
#include "Physics/PhysicsControllerCapsule.h"  // verified class header (tools/adopt.py)
typedef Math::Vector4f Vec4;
struct __declspec(align(16)) AlignedVector {
    float x, y, z, w;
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
    RefreshGroundCache();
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
                Vector3* n = Vector3::Normalized((Vector3*)&tmp, (const Vector3*)&movementController.movementDirection);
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
                SetPosition(&p, false);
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





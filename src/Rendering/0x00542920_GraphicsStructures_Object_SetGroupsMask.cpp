#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x00542920
void GraphicsStructures::Object::SetGroupsMask(unsigned int mask)
{
    Physics::PhysicsObject* p = physicsObject;
    groupsMask = mask;
    if (p != 0) {
        p->SetGroupsMask(mask);
        groupsMaskPending = false;
        return;
    }
    groupsMaskPending = true;
}

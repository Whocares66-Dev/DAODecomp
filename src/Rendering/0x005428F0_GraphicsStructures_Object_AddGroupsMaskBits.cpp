#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x005428F0
void GraphicsStructures::Object::AddGroupsMaskBits(unsigned int bits)
{
    Physics::PhysicsObject* p = physicsObject;
    groupsMask = groupsMask | bits;
    if (p != 0) {
        p->AddGroupsMaskBits(bits);
        groupsMaskPending = false;
        return;
    }
    groupsMaskPending = true;
}
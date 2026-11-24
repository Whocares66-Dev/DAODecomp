#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x00542770
void* GraphicsStructures::Object::DetachPhysicsObject()
{
    if (physicsObject == 0) {
        return 0;
    }
    if (rootNode != 0) {
        rootNode->DetachPhysicsActors(physicsObject);
    }
    Physics::PhysicsObject* p = physicsObject;
    physicsObject = 0;
    p->SetOwner(0);
    return p;
}

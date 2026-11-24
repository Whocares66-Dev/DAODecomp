#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
// FUNCTION: 0x0082C400
PhysicsObject* PhysicsScene::CreatePhysicsObject(const float* position, void* owner)
{
    return new PhysicsObject(this, owner);
}
}

#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"

namespace Stub {
void NoOp(int);  // an empty folded function the engine calls with a code (0x00454BD0-style stub)
}

// FUNCTION: 0x0054D730
void GraphicsStructures::Object::CreateNodePhysicsActors()
{
    if (blueprint.target != 0 && physicsObject != 0) {
        physicsObject->SetUnk2C(1);
        Stub::NoOp(7);
        rootNode->CreatePhysicsActors(physicsObject);
        physicsObject->SetUnk2C(1);
        HasPhysicsNodes();
        Stub::NoOp(7);
    }
}

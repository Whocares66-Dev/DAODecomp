#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"

// FUNCTION: 0x0081CD70
void Physics::PhysicsActor::ReleaseOwner() {
    if (node != 0) {
        node->ClearPhysicsActor();
        node = 0;
    }
}
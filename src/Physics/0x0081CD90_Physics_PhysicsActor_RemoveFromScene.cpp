#include "Physics/PhysicsObject.h"

// FUNCTION: 0x0081CD90
void Physics::PhysicsActor::RemoveFromScene() {
    if (object != 0) {
        object->RemoveActor(this);
        object = 0;
    }
}
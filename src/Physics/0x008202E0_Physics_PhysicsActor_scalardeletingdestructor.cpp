#include "Physics/PhysicsActor.h"

// FUNCTION: 0x008202E0
Physics::PhysicsActor* Physics::PhysicsActor::DeletingDestructor(unsigned char flags) {
    this->PhysicsActor::~PhysicsActor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
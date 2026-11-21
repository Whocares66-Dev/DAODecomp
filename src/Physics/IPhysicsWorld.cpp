#include "../../include/Physics/IPhysicsWorld.h"

void operator delete(void*);

// From src/Physics/0x00837090_Physics_IPhysicsWorld_IPhysicsWorld.cpp
// FUNCTION: 0x00837090
__forceinline Physics::IPhysicsWorld::~IPhysicsWorld() {}

// From src/Physics/0x008370A0_Physics_IPhysicsWorld_scalardeletingdestructor.cpp
// FUNCTION: 0x008370A0
Physics::IPhysicsWorld* Physics::IPhysicsWorld::DeletingDestructor(unsigned char flags) {
    this->IPhysicsWorld::~IPhysicsWorld();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}


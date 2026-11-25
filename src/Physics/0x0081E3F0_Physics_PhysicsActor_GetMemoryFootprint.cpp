#include "Physics/PhysicsActor.h"

// FUNCTION: 0x0081E3F0
void Physics::PhysicsActor::GetMemoryFootprint(int* size, int* extra) {
    *size = 0;
    *extra = 0;
    *size = *size + 0xcc;
    *size = *size + name.size() * 2;
}
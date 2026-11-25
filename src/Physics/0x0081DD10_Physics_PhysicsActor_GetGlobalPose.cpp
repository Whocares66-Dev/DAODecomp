#include "Physics/PhysicsObject.h"

namespace Physics {
void* __cdecl FromNxMat34(void* outMatrix, void* nxMat34);
}

// FUNCTION: 0x0081DD10
void* Physics::PhysicsActor::GetGlobalPose(void* out)
{
    NxMat34 m = nxActors[0]->getGlobalPose();
    FromNxMat34(out, &m);
    return out;
}
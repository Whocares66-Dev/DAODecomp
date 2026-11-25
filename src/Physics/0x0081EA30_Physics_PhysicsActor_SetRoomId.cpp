#include "Physics/PhysicsActor.h"

namespace Physics {
void __cdecl SetActorRoomId(NxActor* actor, int roomId);  // 0x0081C6E0
}

// FUNCTION: 0x0081EA30
void Physics::PhysicsActor::SetRoomId(int roomId)
{
    for (unsigned int i = 0; i < nxActors.size(); ++i) {
        SetActorRoomId(nxActors[i], roomId);
    }
}
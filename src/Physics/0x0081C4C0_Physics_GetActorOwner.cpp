#include "Physics/PhysicsObject.h"
#include "Physics/ActorUserRecord.h"

namespace Physics {
void* __cdecl GetActorOwner(NxActor* actor);
}

// FUNCTION: 0x0081C4C0
// The actor's user data is its ActorUserRecord; group 4 actors carry none of interest (vftable +0x58: getGroup).
void* __cdecl Physics::GetActorOwner(NxActor* actor)
{
    if (actor != 0 && actor->userData != 0) {
        if (actor->getGroup() != 4) {
            return (void*)((ActorUserRecord*)actor->userData)->owner;
        }
    }
    return 0;
}
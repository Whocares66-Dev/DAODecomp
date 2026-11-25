#include "Physics/PhysicsActor.h"

// FUNCTION: 0x0081ED60
void Physics::PhysicsActor::ReleaseNxActor(NxActor* actor) {
    int index = nxActors.IndexOf(actor);
    if (index >= 0) {
        ReleaseNxActorAt(index);
    }
}
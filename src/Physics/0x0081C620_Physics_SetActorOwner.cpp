#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxActor.h>
__forceinline void* operator new(unsigned int, void* where) { return where; }
#include "Physics/ActorUserRecord.h"  // verified class header (tools/adopt.py)


namespace Physics {
    void __cdecl SetActorOwner(NxActor* actor, void* owner);
}

// FUNCTION: 0x0081C620
void __cdecl Physics::SetActorOwner(NxActor* actor, void* owner)
{
    if (actor != 0 && actor->getGroup() != 4) {
        Physics::ActorUserRecord* r = (Physics::ActorUserRecord*)actor->userData;
        if (r == 0) {
            if (owner != 0) {
                void* mem = ::operator new(sizeof(Physics::ActorUserRecord));
                r = mem != 0 ? new (mem) Physics::ActorUserRecord : 0;
                r->owner = (int)owner;
                actor->userData = r;
            }
        } else {
            r->owner = (int)owner;
        }
    }
}

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

void operator delete(void*);

namespace Physics {
class ActorUserRecord {
public:
    ActorUserRecord() throw();
    int unk0;
    void* owner;
    int pad8[2];
};

void __cdecl DestroyActorUserRecord(NxActor* actor);
}

// FUNCTION: 0x0081C8E0
void __cdecl Physics::DestroyActorUserRecord(NxActor* actor) {
    if (actor == 0) return;
    if (actor->userData == 0) return;
    ActorUserRecord* rec = (ActorUserRecord*)actor->userData;
    if (actor->getGroup() == 4 || actor->getGroup() == 3) {
        if (rec != 0) operator delete(rec);
        actor->userData = 0;
    } else if (rec->owner != 0) {
        operator delete(rec);
        actor->userData = 0;
    }
}

#include "Physics/ActorUserRecord.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

class PhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual short vf58();
    void* userRecord;
};

namespace Physics {
    void __cdecl SetActorOwner(PhysicsObject* actor, void* owner);
}

// FUNCTION: 0x0081C620
void __cdecl Physics::SetActorOwner(PhysicsObject* actor, void* owner)
{
    if (actor != 0 && actor->vf58() != 4) {
        Physics::ActorUserRecord* r = (Physics::ActorUserRecord*)actor->userRecord;
        if (r == 0) {
            if (owner != 0) {
                void* mem = operator_new(sizeof(Physics::ActorUserRecord));
                r = mem != 0 ? new (mem) Physics::ActorUserRecord : 0;
                r->owner = (int)owner;
                actor->userRecord = r;
            }
        } else {
            r->owner = (int)owner;
        }
    }
}

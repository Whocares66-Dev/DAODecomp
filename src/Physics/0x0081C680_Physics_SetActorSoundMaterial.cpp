#include "Physics/ActorUserRecord.h"  // verified class header (tools/adopt.py)
#include <stddef.h>

void* __cdecl operator new(size_t size);
inline void* __cdecl operator new(size_t, Physics::ActorUserRecord* record) throw()
{
    return record;
}

namespace Physics {
class ActorObject {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void vf54() = 0;
    virtual short GetActorType() = 0;
    ActorUserRecord* userRec;
};

class Physics {
public:
    static void __cdecl SetActorSoundMaterial(void* actor, int soundMaterial);
};
}

// FUNCTION: 0x0081C680
void __cdecl Physics::Physics::SetActorSoundMaterial(void* actor, int soundMaterial)
{
    if (actor != 0) {
        ActorObject* a = (ActorObject*)actor;
        if (a->GetActorType() != 4) {
            if (a->userRec == 0) {
                if (soundMaterial != 0) {
                    ActorUserRecord* r = new ((ActorUserRecord*)operator new(sizeof(ActorUserRecord))) ActorUserRecord();
                    r->unkC = soundMaterial;
                    a->userRec = r;
                }
            } else {
                a->userRec->unkC = soundMaterial;
            }
        }
    }
}

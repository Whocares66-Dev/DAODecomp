// SyncAlign.h describes the creature data but omits this nonvirtual member.
// Supplement its declaration locally, without adding storage or a vtable slot.
#include "CCCreature.h"
#include "EffectList.h"

// Access to creature operations not yet exposed by the shared layout.
static __forceinline void EndManualPlacement(CCCreature* creature) {
    typedef void (__thiscall *EndPlacement)(CCCreature*);
    (*reinterpret_cast<EndPlacement**>(creature))[0x178 / 4](creature);
}

static __forceinline SyncAlign& GetSyncAlign(CCCreature* creature) {
    return creature->syncAlign;
}


class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    void ExecuteEffectEnd(void* command, void* object);
};

// FUNCTION: 0x00747250
void Commands::ExecuteEffectEnd(void* command, void* object)
{
    CCObject* obj = (CCObject*)object;
    if (obj != 0) {
        if (command != 0 && ((int*)command)[1] != 0) {
            CCCreature* c = (CCCreature*)obj->GetCreature();
            if (c != 0) {
                c->SetControllerInteractionCount(1);
                EndManualPlacement(c);
                GetSyncAlign(c).ReverseIfPositive();
                GetSyncAlign(c).StopPartnerRate();
            }
        }
        if (obj->effectList != 0) {
            int* p = ((int*)(obj->effectList->GetDword_0x0()));
            if (p != 0 && p[9] == 8) {
                static_cast<SEffectsHolder*>(obj)->SetAnimationPaused(0);
            }
        }
    }
    EndShared(command, object);
}

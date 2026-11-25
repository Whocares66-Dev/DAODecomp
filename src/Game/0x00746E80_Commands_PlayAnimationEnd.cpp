// Candidate for 0x00746E80 Commands::PlayAnimationEnd.

// SyncAlign.h describes CCCreature's storage, but not this controller method.
// Supply its nonvirtual declaration without changing any data members.
#include "CCCreature.h"
#include "CDataArrays.h"

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    int PlayAnimationEnd(void* command, void* object);
};

// FUNCTION: 0x00746E80
int Commands::PlayAnimationEnd(void* command, void* object)
{
    if (object != 0) {
        CDataArrays* arr = *(CDataArrays**)((char*)command + 4);
        if (arr != 0) {
            CCObject* obj = (CCObject*)object;
            CCCreature* creature = (CCCreature*)obj->GetCreature();
            if (creature != 0) {
                if (arr->GetFlag(5) == 1) {
                    creature->SetControllerInteractionCount(1);
                }
                creature->syncAlign.ReverseIfPositive();
            }
        }
    }
    CCObject* obj2 = (CCObject*)object;
    unsigned char flag = obj2->deactivationPending;
    int result = EndShared(command, object);
    if (flag != 0) {
        obj2->SetActive(0);
    }
    return result;
}

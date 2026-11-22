// Candidate for 0x007A1ED0 CSSubActionHandler::SwitchWeaponSet.

// This accessor is named GetInteger in the verified binary.
#define GetFlag GetInteger
#include "SubAction.h"
#undef GetFlag

class CCCreature {
public:
    void ForScript_SwitchWeaponSet(int value);
};

class CSSubActionOwner {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual CCCreature *GetCreature();
};

class CSSubActionHandler {
public:
    int SwitchWeaponSet(void *subAction, void *owner);
};

// FUNCTION: 0x007A1ED0
int CSSubActionHandler::SwitchWeaponSet(void *subAction, void *owner)
{
    CCCreature *creature = ((CSSubActionOwner *)owner)->GetCreature();
    if (creature != 0) {
        SubAction *sa = (SubAction *)subAction;
        int value = sa->data->GetInteger(0);
        creature->ForScript_SwitchWeaponSet(value);
        return 1;
    }
    return -3;
}

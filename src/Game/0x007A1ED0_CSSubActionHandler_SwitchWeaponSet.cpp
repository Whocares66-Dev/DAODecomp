// Candidate for 0x007A1ED0 CSSubActionHandler::SwitchWeaponSet.

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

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
        int value = sa->arrays->GetInteger(0);
        creature->ForScript_SwitchWeaponSet(value);
        return 1;
    }
    return -3;
}

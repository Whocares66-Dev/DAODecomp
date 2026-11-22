// Candidate for 0x007A66A0 CSSubActionHandler::Conjure.

#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class CCCreature;

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
    int GetFlag(unsigned int index);
    void SetFlag(unsigned int index, int value);
};



class SEffectsHolder {
public:
    void StartHeldVisualEffect(int effectId);
};

class CCCreature {
public:
    char pad0[0x70];
    void DropWalk();
};

class SubActionOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature *GetCreature();
};

class SubAction {
public:
    int RemainingMs(void *subAction);
    char pad0[0x14];
    int field14;
    int pad18;
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();
    virtual void vf0C();
    virtual void *vf10();
    int pad0[0x11];
    void **handlers;
    void **commandSteps;
    int Conjure(void *subAction, void *owner);
    void SetWeaponState(void *creature, int mode, unsigned char overlay);
};

// FUNCTION: 0x007A66A0
int CSSubActionHandler::Conjure(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CCCreature *creature = ((SubActionOwner *)owner)->GetCreature();
    if (creature == 0) {
        return -3;
    }
    int flags = sa->arrays->GetInteger(2);
    unsigned int eff = ((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags();
    if ((flags & (int)eff) != 0) {
        return -8;
    }
    if (sa->arrays->GetFlag(0) == 0) {
        int ms = sa->arrays->GetInteger(5);
        if (ms != 0) {
            int h = sa->arrays->GetInteger(3);
            if (h != 0) {
                ((SEffectsHolder *)((char *)creature + 0x70))->StartHeldVisualEffect(h);
            }
            creature->DropWalk();
            int n = sa->arrays->GetInteger(4);
            if (n > 0) {
                float f = sa->arrays->GetFloat(0);
                typedef void (__thiscall *PlayFn)(void *, int, float, float, int);
                PlayFn play = (PlayFn)((*(void ***)creature)[44]);
                play(creature, ms, f, -2.0f, 1);
            }
            int mode = sa->arrays->GetInteger(6);
            this->SetWeaponState(creature, mode, 1);
            sa->field14 = n;
            sa->arrays->SetFlag(0, 1);
        } else {
            return 1;
        }
    }
    return ((SubAction *)this)->RemainingMs(sa) <= 0;
}

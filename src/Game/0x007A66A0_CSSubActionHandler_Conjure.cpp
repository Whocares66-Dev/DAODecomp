// Candidate for 0x007A66A0 CSSubActionHandler::Conjure.

#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
#include "SubAction.h"  // verified class header (tools/adopt.py)
// The legacy effect header carries incompatible helper declarations.
namespace conjure_effects {
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
}
class CCCreature;

// Supplement the data header's interface without changing its layout.
namespace conjure_data {
class CDataArrays : public ::CDataArrays {
public:
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
};
}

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
    int flags = ((conjure_data::CDataArrays*)sa->data)->GetInteger(2);
    unsigned int eff = ((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags();
    if ((flags & (int)eff) != 0) {
        return -8;
    }
    if (sa->data->GetFlag(0) == 0) {
        int ms = ((conjure_data::CDataArrays*)sa->data)->GetInteger(5);
        if (ms != 0) {
            int h = ((conjure_data::CDataArrays*)sa->data)->GetInteger(3);
            if (h != 0) {
                ((conjure_effects::SEffectsHolder *)((char *)creature + 0x70))->StartHeldVisualEffect(h);
            }
            creature->DropWalk();
            int n = ((conjure_data::CDataArrays*)sa->data)->GetInteger(4);
            if (n > 0) {
                float f = ((conjure_data::CDataArrays*)sa->data)->GetFloat(0);
                typedef void (__thiscall *PlayFn)(void *, int, float, float, int);
                PlayFn play = (PlayFn)((*(void ***)creature)[44]);
                play(creature, ms, f, -2.0f, 1);
            }
            int mode = ((conjure_data::CDataArrays*)sa->data)->GetInteger(6);
            this->SetWeaponState(creature, mode, 1);
            sa->durationMs = n;
            sa->data->SetFlag(0, 1);
        } else {
            return 1;
        }
    }
    // Preserve the caller's redundant ECX argument to this static helper.
    typedef int (__thiscall *RemainingFn)(void*, SubAction*);
    return ((RemainingFn)&SubAction::RemainingMs)(this, sa) <= 0;
}

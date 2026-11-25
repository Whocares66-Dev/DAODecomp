// Candidate for 0x0069EAA0 CCCreature::SetLookAtTarget. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class LookAt {
public:
    void SetTargetSlot(int objectId, int slot);
};

#include "CCCreature.h"


// FUNCTION: 0x0069EAA0
void CCCreature::SetLookAtTarget(int id, int slot)
{
    GetLookAt()->SetTargetSlot(id, slot);
}

// Candidate for 0x007A1E40 CSSubActionHandler::CommandStep.

// Supplement the incomplete CDataArrays interface for this translation unit.
// Both accessors are nonvirtual and take the same unsigned index.
#define GetFlag(indexDecl) GetFlag(indexDecl); int GetInteger(indexDecl)
#include "SubAction.h"
#undef GetFlag

class CSSubActionHandler {
public:
    int pad0[0x13];
    void **commandSteps;
    int CommandStep(void *subAction, void *owner);
};

// FUNCTION: 0x007A1E40
int CSSubActionHandler::CommandStep(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    int idx = sa->data->GetInteger(0);
    void *fn = commandSteps[idx];
    if (fn != 0) {
        ((int (__thiscall *)(CSSubActionHandler *, void *, void *))fn)(this, subAction, owner);
    }
    return 1;
}

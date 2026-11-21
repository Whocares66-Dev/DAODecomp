// Candidate for 0x006FCF30 ArmyControl::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class ArmyControl {
public:
    void RegisterHandler_UsePlotActionMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006FCF30
void ArmyControl::RegisterMessageHandlers()
{
    ArmyControl* self = (ArmyControl*)MessageRegistry::Get();
    self->RegisterHandler_UsePlotActionMessage();
}

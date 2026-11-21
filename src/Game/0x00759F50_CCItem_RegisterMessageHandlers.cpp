// Candidate for 0x00759F50 CCItem::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class CCItem {
public:
    void RegisterHandler_RepairItemMessage();
    void RegisterHandler_AttachRuneToItemMessage();
    void RegisterHandler_DetachRuneFromItemMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00759F50
void CCItem::RegisterMessageHandlers()
{
    CCItem* self = (CCItem*)MessageRegistry::Get();
    self->RegisterHandler_RepairItemMessage();
    self = (CCItem*)MessageRegistry::Get();
    self->RegisterHandler_AttachRuneToItemMessage();
    self = (CCItem*)MessageRegistry::Get();
    self->RegisterHandler_DetachRuneFromItemMessage();
}

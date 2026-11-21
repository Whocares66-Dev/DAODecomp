// Candidate for 0x004E5FE0 CTlkTable::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class CTlkTable {
public:
    void RegisterHandler_RimLoadedMessage();
    void RegisterHandler_RimUnloadedMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x004E5FE0
void CTlkTable::RegisterMessageHandlers()
{
    CTlkTable* self = (CTlkTable*)MessageRegistry::Get();
    self->RegisterHandler_RimLoadedMessage();
    self = (CTlkTable*)MessageRegistry::Get();
    self->RegisterHandler_RimUnloadedMessage();
}

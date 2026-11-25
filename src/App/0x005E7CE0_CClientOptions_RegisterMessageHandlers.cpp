// Candidate for 0x005E7CE0 CClientOptions::RegisterMessageHandlers.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


#include "CClientOptions.h"


// FUNCTION: 0x005E7CE0
void CClientOptions::RegisterMessageHandlers()
{
    CClientOptions* self = (CClientOptions*)MessageRegistry::Get();
    self->RegisterHandler_SetClientOptionMessage();
    self = (CClientOptions*)MessageRegistry::Get();
    self->RegisterHandler_CommitOptionsMessage();
    self = (CClientOptions*)MessageRegistry::Get();
    self->RegisterHandler_RestoreDefaultsMessage();
}

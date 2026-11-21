// Candidate for 0x005E7CE0 CClientOptions::RegisterMessageHandlers.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class CClientOptions {
public:
    void RegisterHandler_SetClientOptionMessage();
    void RegisterHandler_CommitOptionsMessage();
    void RegisterHandler_RestoreDefaultsMessage();
    void RegisterMessageHandlers();
};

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

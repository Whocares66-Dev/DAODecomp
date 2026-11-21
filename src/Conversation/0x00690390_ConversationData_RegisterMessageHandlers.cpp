// Candidate for 0x00690390 ConversationData::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class ConversationData {
public:
    void RegisterHandler_SelectResponseMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00690390
void ConversationData::RegisterMessageHandlers()
{
    ConversationData* self = (ConversationData*)MessageRegistry::Get();
    self->RegisterHandler_SelectResponseMessage();
}

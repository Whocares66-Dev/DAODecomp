// Candidate for 0x0047FC70 OnlineFeatures::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class OnlineFeatures {
public:
    void RegisterHandler_ReConnectMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0047FC70
void OnlineFeatures::RegisterMessageHandlers()
{
    OnlineFeatures* self = (OnlineFeatures*)MessageRegistry::Get();
    self->RegisterHandler_ReConnectMessage();
}

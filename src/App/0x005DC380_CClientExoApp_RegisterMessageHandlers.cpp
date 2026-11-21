// Candidate for 0x005DC380 CClientExoApp::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class CClientExoApp {
public:
    void RegisterHandler_GUIDialogResultMessage();
    void RegisterHandler_LoadModuleSkipUnauthorizedMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x005DC380
void CClientExoApp::RegisterMessageHandlers()
{
    CClientExoApp* self = (CClientExoApp*)MessageRegistry::Get();
    self->RegisterHandler_GUIDialogResultMessage();
    self = (CClientExoApp*)MessageRegistry::Get();
    self->RegisterHandler_LoadModuleSkipUnauthorizedMessage();
}

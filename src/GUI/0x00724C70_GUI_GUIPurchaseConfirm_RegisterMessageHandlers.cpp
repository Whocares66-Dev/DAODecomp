// Candidate for 0x00724C70 GUI::GUIPurchaseConfirm::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIPurchaseConfirm {
public:
    void RegisterHandler_ConfirmPurchaseMessage();
    void RegisterHandler_CancelPurchaseMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00724C70
void GUI::GUIPurchaseConfirm::RegisterMessageHandlers()
{
    GUI::GUIPurchaseConfirm* self = (GUI::GUIPurchaseConfirm*)MessageRegistry::Get();
    self->RegisterHandler_ConfirmPurchaseMessage();
    self = (GUI::GUIPurchaseConfirm*)MessageRegistry::Get();
    self->RegisterHandler_CancelPurchaseMessage();
}

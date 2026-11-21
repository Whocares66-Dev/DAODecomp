#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUILogin {
public:
    int pad0[0x110 / 4];
    void RegisterHandler_DoLoginMessage();
    void RegisterHandler_DoLogoutMessage();
    void RegisterHandler_DoCancelLoginMessage();
    void RegisterHandler_ErrorResultMessage();
    void RegisterHandler_BeginAccountCreationFlowMessage();
    void RegisterHandler_UpdateCountrySelectionMessage();
    void RegisterHandler_UpdateLanguageSelectionMessage();
    void RegisterHandler_DoCreateAccountMessage();
    void RegisterHandler_CancelAccountCreationMessage();
    void RegisterHandler_ViewTOSMessage();
    void RegisterHandler_CancelTOSMessage();
    void RegisterHandler_AcceptTOSMessage();
    void RegisterHandler_HandleOptionChangesMessage();
    void RegisterHandler_SetForwardingIdMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x0061E850
void GUI::GUILogin::RegisterMessageHandlers()
{
    GUILogin* self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoLoginMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoLogoutMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoCancelLoginMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_ErrorResultMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_BeginAccountCreationFlowMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_UpdateCountrySelectionMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_UpdateLanguageSelectionMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoCreateAccountMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_CancelAccountCreationMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_ViewTOSMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_CancelTOSMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_AcceptTOSMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_HandleOptionChangesMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_SetForwardingIdMessage();
}

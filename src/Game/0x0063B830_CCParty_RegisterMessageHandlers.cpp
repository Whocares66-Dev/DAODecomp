#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class CCParty {
public:
    void RegisterHandler_SelectCharacterMessage();
    void RegisterHandler_SelectNextCharacterMessage();
    void RegisterHandler_SelectPreviousCharacterMessage();
    void RegisterHandler_SelectPartyMemberIndexMessage();
    void RegisterHandler_ToggleFullPartySelectMessage();
    void RegisterHandler_ToggleHoldPartyMessage();
    void RegisterHandler_HideAlertMessage();
    void RegisterHandler_HideUberAlertMessage();
    void RegisterHandler_ApplyPartyPickerChangesMessage();
    void RegisterHandler_ToggleRunWalkMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0063B830
void CCParty::RegisterMessageHandlers()
{
    CCParty* self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectCharacterMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberIndexMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullPartySelectMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ToggleHoldPartyMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_HideAlertMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_HideUberAlertMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ApplyPartyPickerChangesMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ToggleRunWalkMessage();
}

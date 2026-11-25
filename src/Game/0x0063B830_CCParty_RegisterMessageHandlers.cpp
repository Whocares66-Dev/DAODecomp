#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


#include "CCParty.h"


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

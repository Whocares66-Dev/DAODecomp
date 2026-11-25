#include "PartyTactics.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)





// FUNCTION: 0x007B0D20
void PartyTactics::RegisterMessageHandlers()
{
    PartyTactics* self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_LoadPresetMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_SavePresetMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_DirtyPresetMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_SetBehaviourMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_RefreshTacticsDataMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_ValidateActionMessage();
}

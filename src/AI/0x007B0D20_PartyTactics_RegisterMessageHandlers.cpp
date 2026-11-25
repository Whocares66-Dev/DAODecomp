#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)




class PartyTactics : public SmartData::SmartObject {
public:
    void RegisterHandler_LoadPresetMessage();
    void RegisterHandler_SavePresetMessage();
    void RegisterHandler_DirtyPresetMessage();
    void RegisterHandler_SetBehaviourMessage();
    void RegisterHandler_RefreshTacticsDataMessage();
    void RegisterHandler_ValidateActionMessage();
    void RegisterMessageHandlers();
};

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

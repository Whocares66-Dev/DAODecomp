// Candidate for 0x00718E50 GameModeGUI::RegisterMessageHandlers.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class GameModeGUI {
public:
    void RegisterMessageHandlers();
    void RegisterHandler_FindAbilityChainsMessage();
    void RegisterHandler_AreaTransitionMessage();
    void RegisterHandler_ExitToStartMenuMessage();
    void RegisterHandler_PerformAbilityMessage();
    void RegisterHandler_GiftItemMessage();
    void RegisterHandler_ShowAllGuiLabelsMessage();
    void RegisterHandler_ShowPartyPickerMessage();
};

// FUNCTION: 0x00718E50
void GameModeGUI::RegisterMessageHandlers()
{
    GameModeGUI* self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_AreaTransitionMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_GiftItemMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_ShowAllGuiLabelsMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_ShowPartyPickerMessage();
}

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class GameModePartyPicker {
public:
    void RegisterHandler_SelectPartyMemberUnderCursorMessage();
    void RegisterHandler_SubmitPartyChangesMessage();
    void RegisterHandler_ExitPartyPickerMessage();
    void RegisterHandler_PanCameraLeftMessage();
    void RegisterHandler_PanCameraRightMessage();
    void RegisterHandler_UnselectPartyMemberMessage();
    void RegisterHandler_ClearPartyPickerMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00769750
void GameModePartyPicker::RegisterMessageHandlers()
{
    GameModePartyPicker* self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_SubmitPartyChangesMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_ExitPartyPickerMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_PanCameraLeftMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_PanCameraRightMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_UnselectPartyMemberMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_ClearPartyPickerMessage();
}

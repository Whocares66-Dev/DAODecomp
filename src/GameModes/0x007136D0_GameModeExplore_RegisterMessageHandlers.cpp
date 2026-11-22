#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include <MessageRegistry.h>

// The consolidated header's unused Messages namespace forward declarations
// conflict with the registry's Messages class. Keep them local to that header.
#define Messages GameModeExploreMessages
#include <GameModeExplore.h>
#undef Messages

// FUNCTION: 0x007136D0
void GameModeExplore::RegisterMessageHandlers()
{
    GameModeExplore* self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_FocusCameraOnObject();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnPlayerMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnTargetUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnSelectedTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformUseObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CancelAbilityTargetingMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformDefaultActionOnTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformSecondaryActionOnTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextHostileTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousHostileTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextUsableObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousUsableObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCreatureTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCreatureTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ShowAllFloatiesMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_HideAllFloatiesMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CameraZoomInMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CameraZoomOutMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PreMoveCharacterToLocationMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_MoveCharacterToLocationMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleRunWalkMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleTacticalCameraMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_TeleportPlayerMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberIndexMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullPartySelectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleHoldPartyMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectHostileUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ShowPartyPickerMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CenterOnMainPartyMemberMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CenterOnObjectUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CenterOnObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SetQuickslotMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ActivateLinearTargetModeMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ActivateAnalogTargetModeMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_EnableObjectGlowMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_DisableObjectGlowMessage();
}

#include "Messages/MessageFactoryRegistry.h"
#include "GUI/InvokeCallbackMessage.h"
#include "AcceptChantersQuestMessage.h"
#include "CenterOnObjectMessage.h"
#include "CenterOnObjectUnderCursorMessage.h"
#include "CenterOnMainPartyMemberMessage.h"
#include "ToggleHoldPartyMessage.h"
#include "ToggleFullPartySelectMessage.h"
#include "PerformAbilityMessage.h"
#include "GiftItemMessage.h"
#include "RequestTargetMessage.h"
#include "SkipDialogMessage.h"
#include "SelectResponseMessage.h"
#include "SelectCharacterMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "SelectPartyMemberIndexMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "SelectHostileUnderCursorMessage.h"
#include "ShowPartyPickerMessage.h"
#include "SetGameModeMessage.h"
#include "ClearChanterBoardMessage.h"
#include "ApplyPartyPickerChangesMessage.h"
#include "WorldMapClosedMessage.h"
#include "WorldMapPreTransitionMessage.h"
#include "WorldMapSwapMapsMessage.h"
#include "MakeDonationMessage.h"
#include "MarkCodexAsReadMessage.h"
#include "MarkAllCodexAsReadMessage.h"
#include "PerformDefaultActionOnTargetMessage.h"
#include "PerformSecondaryActionOnTargetMessage.h"
#include "PreMoveCharacterToLocationMessage.h"
#include "MoveCharacterToLocationMessage.h"
#include "ToggleRunWalkMessage.h"
#include "ToggleTacticalCameraMessage.h"
#include "FocusCameraOnObject.h"
#include "CursorMovedMessage.h"
#include "GUICursorLeftButtonDownMessage.h"
#include "GUICursorLeftButtonUpMessage.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "GUICursorMiddleButtonDownMessage.h"
#include "GUICursorMiddleButtonUpMessage.h"
#include "GUICursorMiddleButtonDblClickMessage.h"
#include "GUICursorRightButtonDownMessage.h"
#include "GUICursorRightButtonUpMessage.h"
#include "GUICursorRightButtonDblClickMessage.h"
#include "GUICursorMovedMessage.h"
#include "GUICursorScrollUpMessage.h"
#include "GUICursorScrollDownMessage.h"
#include "ActivateLinearTargetModeMessage.h"
#include "ActivateAnalogTargetModeMessage.h"
#include "SelectNextHostileTargetMessage.h"
#include "SelectPreviousHostileTargetMessage.h"
#include "SelectNextUsableObjectMessage.h"
#include "SelectPreviousUsableObjectMessage.h"
#include "SelectNextCreatureTargetMessage.h"
#include "SelectPreviousCreatureTargetMessage.h"
#include "IsValidTargetMessage.h"
#include "SetFullScreenGUIMessage.h"
#include "ToggleFullScreenGUIMessage.h"
#include "DisplayLastFullScreenGUIMessage.h"
#include "HideFullScreenGUIMessage.h"
#include "ToggleMainInterfaceMessage.h"
#include "HideGUIScreenMessage.h"
#include "PushGUIScreenMessage.h"
#include "PopGUIScreenMessage.h"
#include "ConsumeTutorialMessage.h"
#include "CycleFullScreenGUILeftMessage.h"
#include "CycleFullScreenGUIRightMessage.h"
#include "SetSaveLoadModeMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "ResumeGameMessage.h"
#include "DeleteSaveGameMessage.h"
#include "SaveKeyFrameMessage.h"
#include "RefreshHeroesMessage.h"
#include "RefreshHeroesForImportMessage.h"
#include "SelectHeroMessage.h"
#include "DeleteHeroMessage.h"
#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"
#include "CharGenUpdateBeardMessage.h"
#include "UsePlotActionMessage.h"
#include "CameraZoomInMessage.h"
#include "CameraZoomOutMessage.h"
#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "CancelAbilityTargetingMessage.h"
#include "PerformAbilityOnSelectedTargetMessage.h"
#include "PerformAbilityOnPlayerMessage.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"
#include "DisplayContextMenuMessage.h"
#include "HideContextMenuMessage.h"
#include "PerformUseObjectMessage.h"
#include "InventoryClosedMessage.h"
#include "PauseMessage.h"
#include "UnpauseMessage.h"
#include "UserTogglePauseMessage.h"
#include "RefreshCreditEntriesMessage.h"
#include "ShowCreditsMessage.h"
#include "AcquireItemMessage.h"
#include "AcquireAllItemsMessage.h"
#include "DropItemMessage.h"
#include "EquipItemMessage.h"
#include "UnequipItemMessage.h"
#include "SwitchWeaponSetMessage.h"
#include "SwitchWeaponSetNowMessage.h"
#include "DisplayFloatyMessage.h"
#include "ShowFloatyMessage.h"
#include "HideFloatyMessage.h"
#include "ShowAllFloatiesMessage.h"
#include "HideAllFloatiesMessage.h"
#include "SkipCutsceneMessage.h"
#include "SkipMovieMessage.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"
#include "ShutDownToStartMenuMessage.h"
#include "LeftThumbstickMessage.h"
#include "RightThumbstickMessage.h"
#include "TeleportPlayerMessage.h"
#include "DeathResurrectPartyMessage.h"
#include "ExitToStartMenuMessage.h"
#include "CharGenGoBackMessage.h"
#include "SetClientOptionMessage.h"
#include "CommitOptionsMessage.h"
#include "RestoreDefaultsMessage.h"
#include "NextPageMessage.h"
#include "PrevPageMessage.h"
#include "TakeScreenshotMessage.h"
#include "EnableObjectGlowMessage.h"
#include "DisableObjectGlowMessage.h"
#include "ShowAllGuiLabelsMessage.h"
#include "RawInputMessage.h"
#include "EnableKeyRemappingMessage.h"
#include "DisableKeyRemappingMessage.h"
#include "SubmitPartyChangesMessage.h"
#include "ExitPartyPickerMessage.h"
#include "UnselectPartyMemberMessage.h"
#include "ClearPartyPickerMessage.h"
#include "HideAbilityHeaderMessage.h"
#include "ShowAbilityHeaderMessage.h"
#include "OpenConsoleMessage.h"
#include "LoadExternalSaveMessage.h"

// FUNCTION: 0x00611A20 Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007801E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007801E0 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00780360_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780360 Messages::BindingTextRegistry::RegisterBindingText<GiftItemMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<GiftItemMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007804E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007804E0 Messages::BindingTextRegistry::RegisterBindingText<RequestTargetMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RequestTargetMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00780660_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780660 Messages::BindingTextRegistry::RegisterBindingText<SkipDialogMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SkipDialogMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007807E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007807E0 Messages::BindingTextRegistry::RegisterBindingText<SelectResponseMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SelectResponseMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00780960_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780960 Messages::BindingTextRegistry::RegisterBindingText<SelectCharacterMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SelectCharacterMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00780AE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780AE0 Messages::BindingTextRegistry::RegisterBindingText<SelectNextCharacterMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SelectNextCharacterMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00780C60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780C60 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousCharacterMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectPreviousCharacterMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00780DE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780DE0 Messages::BindingTextRegistry::RegisterBindingText<SelectPartyMemberIndexMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectPartyMemberIndexMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00780F60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00780F60 Messages::BindingTextRegistry::RegisterBindingText<ToggleFullPartySelectMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    ToggleFullPartySelectMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007810E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007810E0 Messages::BindingTextRegistry::RegisterBindingText<ToggleHoldPartyMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ToggleHoldPartyMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00781260_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781260 Messages::BindingTextRegistry::RegisterBindingText<SelectPartyMemberUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectPartyMemberUnderCursorMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007813E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007813E0 Messages::BindingTextRegistry::RegisterBindingText<SelectHostileUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectHostileUnderCursorMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00781560_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781560 Messages::BindingTextRegistry::RegisterBindingText<ShowPartyPickerMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShowPartyPickerMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007816E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007816E0 Messages::BindingTextRegistry::RegisterBindingText<CenterOnMainPartyMemberMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    CenterOnMainPartyMemberMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00781860_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781860 Messages::BindingTextRegistry::RegisterBindingText<CenterOnObjectUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    CenterOnObjectUnderCursorMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007819E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007819E0 Messages::BindingTextRegistry::RegisterBindingText<CenterOnObjectMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CenterOnObjectMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00781B60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781B60 Messages::BindingTextRegistry::RegisterBindingText<SetGameModeMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SetGameModeMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00781CE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781CE0 Messages::BindingTextRegistry::RegisterBindingText<AcceptChantersQuestMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<AcceptChantersQuestMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00781E60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781E60 Messages::BindingTextRegistry::RegisterBindingText<ClearChanterBoardMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ClearChanterBoardMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00781FE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00781FE0 Messages::BindingTextRegistry::RegisterBindingText<ApplyPartyPickerChangesMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    ApplyPartyPickerChangesMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007820A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007820A0 Messages::BindingTextRegistry::RegisterBindingText<WorldMapClosedMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<WorldMapClosedMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00782160_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782160 Messages::BindingTextRegistry::RegisterBindingText<WorldMapPreTransitionMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    WorldMapPreTransitionMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00782220_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782220 Messages::BindingTextRegistry::RegisterBindingText<WorldMapSwapMapsMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<WorldMapSwapMapsMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007823A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007823A0 Messages::BindingTextRegistry::RegisterBindingText<MakeDonationMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<MakeDonationMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00782520_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782520 Messages::BindingTextRegistry::RegisterBindingText<MarkCodexAsReadMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<MarkCodexAsReadMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007826A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007826A0 Messages::BindingTextRegistry::RegisterBindingText<MarkAllCodexAsReadMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<MarkAllCodexAsReadMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00782820_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782820 Messages::BindingTextRegistry::RegisterBindingText<PerformDefaultActionOnTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformDefaultActionOnTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007829A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007829A0 Messages::BindingTextRegistry::RegisterBindingText<PerformSecondaryActionOnTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformSecondaryActionOnTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00782B20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782B20 Messages::BindingTextRegistry::RegisterBindingText<PreMoveCharacterToLocationMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PreMoveCharacterToLocationMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00782CA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782CA0 Messages::BindingTextRegistry::RegisterBindingText<MoveCharacterToLocationMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    MoveCharacterToLocationMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00782E20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782E20 Messages::BindingTextRegistry::RegisterBindingText<ToggleRunWalkMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ToggleRunWalkMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00782FA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00782FA0 Messages::BindingTextRegistry::RegisterBindingText<ToggleTacticalCameraMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ToggleTacticalCameraMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00783120_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783120 Messages::BindingTextRegistry::RegisterBindingText<FocusCameraOnObject>
template void
Messages::BindingTextRegistry::RegisterBindingText<FocusCameraOnObject>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007832A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007832A0 Messages::BindingTextRegistry::RegisterBindingText<CursorMovedMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CursorMovedMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00783420_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783420 Messages::BindingTextRegistry::RegisterBindingText<GUICursorLeftButtonDownMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorLeftButtonDownMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007835A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007835A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorLeftButtonUpMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorLeftButtonUpMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00783720_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783720 Messages::BindingTextRegistry::RegisterBindingText<GUICursorLeftButtonDblClickMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorLeftButtonDblClickMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007838A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007838A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMiddleButtonDownMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorMiddleButtonDownMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00783A20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783A20 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMiddleButtonUpMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorMiddleButtonUpMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00783BA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783BA0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMiddleButtonDblClickMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorMiddleButtonDblClickMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00783D20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783D20 Messages::BindingTextRegistry::RegisterBindingText<GUICursorRightButtonDownMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorRightButtonDownMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00783EA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00783EA0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorRightButtonUpMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorRightButtonUpMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00784020_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784020 Messages::BindingTextRegistry::RegisterBindingText<GUICursorRightButtonDblClickMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    GUICursorRightButtonDblClickMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007841A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007841A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMovedMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<GUICursorMovedMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00784320_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784320 Messages::BindingTextRegistry::RegisterBindingText<GUICursorScrollUpMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<GUICursorScrollUpMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007844A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007844A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorScrollDownMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<GUICursorScrollDownMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00784620_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784620 Messages::BindingTextRegistry::RegisterBindingText<ActivateLinearTargetModeMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    ActivateLinearTargetModeMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007847A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007847A0 Messages::BindingTextRegistry::RegisterBindingText<ActivateAnalogTargetModeMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    ActivateAnalogTargetModeMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00784920_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784920 Messages::BindingTextRegistry::RegisterBindingText<SelectNextHostileTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectNextHostileTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00784AA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784AA0 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousHostileTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectPreviousHostileTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00784C20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784C20 Messages::BindingTextRegistry::RegisterBindingText<SelectNextUsableObjectMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectNextUsableObjectMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00784DA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784DA0 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousUsableObjectMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectPreviousUsableObjectMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00784F20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00784F20 Messages::BindingTextRegistry::RegisterBindingText<SelectNextCreatureTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectNextCreatureTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007850A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007850A0 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousCreatureTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    SelectPreviousCreatureTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00785220_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785220 Messages::BindingTextRegistry::RegisterBindingText<IsValidTargetMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<IsValidTargetMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007853A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007853A0 Messages::BindingTextRegistry::RegisterBindingText<SetFullScreenGUIMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SetFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00785520_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785520 Messages::BindingTextRegistry::RegisterBindingText<ToggleFullScreenGUIMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ToggleFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007856A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007856A0 Messages::BindingTextRegistry::RegisterBindingText<DisplayLastFullScreenGUIMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    DisplayLastFullScreenGUIMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00785820_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785820 Messages::BindingTextRegistry::RegisterBindingText<HideFullScreenGUIMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<HideFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007859A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007859A0 Messages::BindingTextRegistry::RegisterBindingText<ToggleMainInterfaceMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ToggleMainInterfaceMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00785B20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785B20 Messages::BindingTextRegistry::RegisterBindingText<HideGUIScreenMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<HideGUIScreenMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00785CA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785CA0 Messages::BindingTextRegistry::RegisterBindingText<PushGUIScreenMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<PushGUIScreenMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00785E20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785E20 Messages::BindingTextRegistry::RegisterBindingText<PopGUIScreenMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<PopGUIScreenMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00785FA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00785FA0 Messages::BindingTextRegistry::RegisterBindingText<ConsumeTutorialMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ConsumeTutorialMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00786120_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786120 Messages::BindingTextRegistry::RegisterBindingText<CycleFullScreenGUILeftMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    CycleFullScreenGUILeftMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007862A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007862A0 Messages::BindingTextRegistry::RegisterBindingText<CycleFullScreenGUIRightMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    CycleFullScreenGUIRightMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00786420_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786420 Messages::BindingTextRegistry::RegisterBindingText<SetSaveLoadModeMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SetSaveLoadModeMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007865A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007865A0 Messages::BindingTextRegistry::RegisterBindingText<SaveGameMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SaveGameMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00786720_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786720 Messages::BindingTextRegistry::RegisterBindingText<LoadGameMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<LoadGameMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007868A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007868A0 Messages::BindingTextRegistry::RegisterBindingText<ResumeGameMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ResumeGameMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00786A20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786A20 Messages::BindingTextRegistry::RegisterBindingText<LoadExternalSaveMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<LoadExternalSaveMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00786BA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786BA0 Messages::BindingTextRegistry::RegisterBindingText<DeleteSaveGameMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DeleteSaveGameMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00786D20_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786D20 Messages::BindingTextRegistry::RegisterBindingText<SaveKeyFrameMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SaveKeyFrameMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00786EA0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00786EA0 Messages::BindingTextRegistry::RegisterBindingText<RefreshHeroesMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RefreshHeroesMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00787020_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787020 Messages::BindingTextRegistry::RegisterBindingText<RefreshHeroesForImportMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    RefreshHeroesForImportMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007871A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007871A0 Messages::BindingTextRegistry::RegisterBindingText<SelectHeroMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SelectHeroMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00787320_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787320 Messages::BindingTextRegistry::RegisterBindingText<DeleteHeroMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DeleteHeroMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007874A0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007874A0 Messages::BindingTextRegistry::RegisterBindingText<UpdateHeroAppearanceMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<UpdateHeroAppearanceMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00787620_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787620 Messages::BindingTextRegistry::RegisterBindingText<ImportHeroMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ImportHeroMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007876E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007876E0 Messages::BindingTextRegistry::RegisterBindingText<CharGenUpdateBeardMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CharGenUpdateBeardMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00787860_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787860 Messages::BindingTextRegistry::RegisterBindingText<UsePlotActionMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<UsePlotActionMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007879E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007879E0 Messages::BindingTextRegistry::RegisterBindingText<CameraZoomInMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CameraZoomInMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00787B60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787B60 Messages::BindingTextRegistry::RegisterBindingText<CameraZoomOutMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CameraZoomOutMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00787CE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787CE0 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityOnTargetUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformAbilityOnTargetUnderCursorMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00787E60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787E60 Messages::BindingTextRegistry::RegisterBindingText<CancelAbilityTargetingMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    CancelAbilityTargetingMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00787FE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00787FE0 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityOnSelectedTargetMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformAbilityOnSelectedTargetMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x00788160_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788160 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityOnPlayerMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformAbilityOnPlayerMessage>(const ECBase::ECString &name);

// From
// src/Messaging/0x007882E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007882E0 Messages::BindingTextRegistry::RegisterBindingText<PerformPrimaryActionOnTargetUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformPrimaryActionOnTargetUnderCursorMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00788460_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788460 Messages::BindingTextRegistry::RegisterBindingText<PerformSecondaryActionOnTargetUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<
    PerformSecondaryActionOnTargetUnderCursorMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007885E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007885E0 Messages::BindingTextRegistry::RegisterBindingText<DisplayContextMenuMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DisplayContextMenuMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00788760_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788760 Messages::BindingTextRegistry::RegisterBindingText<HideContextMenuMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<HideContextMenuMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007888E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007888E0 Messages::BindingTextRegistry::RegisterBindingText<PerformUseObjectMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<PerformUseObjectMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00788A60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788A60 Messages::BindingTextRegistry::RegisterBindingText<InventoryClosedMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<InventoryClosedMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00788BE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788BE0 Messages::BindingTextRegistry::RegisterBindingText<PauseMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<PauseMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00788D60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788D60 Messages::BindingTextRegistry::RegisterBindingText<UnpauseMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<UnpauseMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00788EE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00788EE0 Messages::BindingTextRegistry::RegisterBindingText<UserTogglePauseMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<UserTogglePauseMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789060_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789060 Messages::BindingTextRegistry::RegisterBindingText<RefreshCreditEntriesMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RefreshCreditEntriesMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007891E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007891E0 Messages::BindingTextRegistry::RegisterBindingText<ShowCreditsMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShowCreditsMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789360_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789360 Messages::BindingTextRegistry::RegisterBindingText<AcquireItemMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<AcquireItemMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007894E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007894E0 Messages::BindingTextRegistry::RegisterBindingText<AcquireAllItemsMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<AcquireAllItemsMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789660_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789660 Messages::BindingTextRegistry::RegisterBindingText<DropItemMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DropItemMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x007897E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x007897E0 Messages::BindingTextRegistry::RegisterBindingText<EquipItemMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<EquipItemMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789960_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789960 Messages::BindingTextRegistry::RegisterBindingText<UnequipItemMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<UnequipItemMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789AE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789AE0 Messages::BindingTextRegistry::RegisterBindingText<SwitchWeaponSetMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SwitchWeaponSetMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789C60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789C60 Messages::BindingTextRegistry::RegisterBindingText<SwitchWeaponSetNowMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SwitchWeaponSetNowMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789DE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789DE0 Messages::BindingTextRegistry::RegisterBindingText<DisplayFloatyMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DisplayFloatyMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x00789F60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x00789F60 Messages::BindingTextRegistry::RegisterBindingText<ShowFloatyMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShowFloatyMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A0E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A0E0 Messages::BindingTextRegistry::RegisterBindingText<HideFloatyMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<HideFloatyMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A260_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A260 Messages::BindingTextRegistry::RegisterBindingText<ShowAllFloatiesMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShowAllFloatiesMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A3E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A3E0 Messages::BindingTextRegistry::RegisterBindingText<HideAllFloatiesMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<HideAllFloatiesMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A560_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A560 Messages::BindingTextRegistry::RegisterBindingText<SkipCutsceneMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SkipCutsceneMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A6E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A6E0 Messages::BindingTextRegistry::RegisterBindingText<SkipMovieMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SkipMovieMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A860_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A860 Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078A9E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078A9E0 Messages::BindingTextRegistry::RegisterBindingText<RimUnloadedMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RimUnloadedMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078AB60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078AB60 Messages::BindingTextRegistry::RegisterBindingText<ShutDownToStartMenuMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShutDownToStartMenuMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078ACE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078ACE0 Messages::BindingTextRegistry::RegisterBindingText<LeftThumbstickMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<LeftThumbstickMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078AE60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078AE60 Messages::BindingTextRegistry::RegisterBindingText<RightThumbstickMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RightThumbstickMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078AFE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078AFE0 Messages::BindingTextRegistry::RegisterBindingText<TeleportPlayerMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<TeleportPlayerMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078B160_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078B160 Messages::BindingTextRegistry::RegisterBindingText<DeathResurrectPartyMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DeathResurrectPartyMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078B2E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078B2E0 Messages::BindingTextRegistry::RegisterBindingText<ExitToStartMenuMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ExitToStartMenuMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078B460_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078B460 Messages::BindingTextRegistry::RegisterBindingText<CharGenGoBackMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CharGenGoBackMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078B5E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078B5E0 Messages::BindingTextRegistry::RegisterBindingText<SetClientOptionMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SetClientOptionMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078B760_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078B760 Messages::BindingTextRegistry::RegisterBindingText<CommitOptionsMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<CommitOptionsMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078B8E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078B8E0 Messages::BindingTextRegistry::RegisterBindingText<RestoreDefaultsMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RestoreDefaultsMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078BA60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078BA60 Messages::BindingTextRegistry::RegisterBindingText<NextPageMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<NextPageMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078BBE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078BBE0 Messages::BindingTextRegistry::RegisterBindingText<PrevPageMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<PrevPageMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078BD60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078BD60 Messages::BindingTextRegistry::RegisterBindingText<TakeScreenshotMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<TakeScreenshotMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078BEE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078BEE0 Messages::BindingTextRegistry::RegisterBindingText<EnableObjectGlowMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<EnableObjectGlowMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C060_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C060 Messages::BindingTextRegistry::RegisterBindingText<DisableObjectGlowMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DisableObjectGlowMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C1E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C1E0 Messages::BindingTextRegistry::RegisterBindingText<ShowAllGuiLabelsMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShowAllGuiLabelsMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C360_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C360 Messages::BindingTextRegistry::RegisterBindingText<RawInputMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<RawInputMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C4E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C4E0 Messages::BindingTextRegistry::RegisterBindingText<EnableKeyRemappingMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<EnableKeyRemappingMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C660_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C660 Messages::BindingTextRegistry::RegisterBindingText<DisableKeyRemappingMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<DisableKeyRemappingMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C7E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C7E0 Messages::BindingTextRegistry::RegisterBindingText<SubmitPartyChangesMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<SubmitPartyChangesMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078C960_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078C960 Messages::BindingTextRegistry::RegisterBindingText<ExitPartyPickerMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ExitPartyPickerMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078CAE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078CAE0 Messages::BindingTextRegistry::RegisterBindingText<UnselectPartyMemberMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<UnselectPartyMemberMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078CC60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078CC60 Messages::BindingTextRegistry::RegisterBindingText<ClearPartyPickerMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ClearPartyPickerMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078CDE0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078CDE0 Messages::BindingTextRegistry::RegisterBindingText<HideAbilityHeaderMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<HideAbilityHeaderMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078CF60_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078CF60 Messages::BindingTextRegistry::RegisterBindingText<ShowAbilityHeaderMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<ShowAbilityHeaderMessage>(
    const ECBase::ECString &name);

// From
// src/Messaging/0x0078D0E0_Messages_BindingTextRegistry_RegisterBindingText.cpp
// FUNCTION: 0x0078D0E0 Messages::BindingTextRegistry::RegisterBindingText<OpenConsoleMessage>
template void
Messages::BindingTextRegistry::RegisterBindingText<OpenConsoleMessage>(
    const ECBase::ECString &name);

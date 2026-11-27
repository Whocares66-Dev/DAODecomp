#include "SetCameraPresetMessage.h"
#include "OnMinimapScaleChangedMessage.h"
#include "Messages/ClassInfo.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "MessageRegistry.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ReConnectMessage.h"
#include "RefreshBalanceAndEntitlementsMessage.h"
#include "ECBase/ECString.h"
#include "BuyDownloadMessage.h"
#include "InstallContentMessage.h"
#include "DisplayInformationDialogMessage.h"
#include "RetryDownloadOrInstallMessage.h"
#include "OpenTechnicalHelpMessage.h"
#include "SetOfferSeenMessage.h"
#include "SetAddInSeenMessage.h"
#include "UpdateGameMessage.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GUI/PrintToLogMessage.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "GUI/RunConsoleCommandMessage.h"
#include "GUI/RunClientScriptMessage.h"
#include "GUI/RunScriptMessage.h"
#include "GUI/SetCursorMessage.h"
#include "GUIDialogResultMessage.h"
#include "LoadModuleSkipUnauthorizedMessage.h"
#include "DoLoginMessage.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"
#include "RetrieveAchievementListMessage.h"
#include "RetrieveAchievementInfoMessage.h"
#include "ClearAchievementStatusMessage.h"
#include "RetrieveScreenshotListMessage.h"
#include "SelectScreenshotMessage.h"
#include "UploadSelectedScreenshotsMessage.h"
#include "DeleteSelectedScreenshotsMessage.h"
#include "UnselectAllScreenshotsMessage.h"
#include "ScreenshotInfoChangedMessage.h"
#include "GUICanDeleteSSMessage.h"
#include "FilterScreenshotListMessage.h"
#include "LoadScreenshotInfoMessage.h"
#include "HideAlertMessage.h"
#include "HideUberAlertMessage.h"
#include "SetActiveQuestMessage.h"
#include "WorldMapClosedMessage.h"
#include "WorldMapPreTransitionMessage.h"
#include "WorldMapSwapMapsMessage.h"
#include "ScriptDialogResultMessage.h"
#include "SetQuickslotMessage.h"
#include "ShowBookContentsMessage.h"
#include "ShowBookFrontMessage.h"
#include "HideBookFrontMessage.h"
#include "HideBookBackMessage.h"
#include "FindAbilityChainsMessage.h"
#include "AreaTransitionMessage.h"
#include "ShowItemExamineMessage.h"
#include "DeleteScreenshotsMessage.h"
#include "UploadScreenshotsMessage.h"
#include "SelectNoneAllScreenshotsMessage.h"
#include "AddInEnableMessage.h"
#include "AddInDisableMessage.h"
#include "AddInDetailsMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"
#include "ConfirmPurchaseMessage.h"
#include "CancelPurchaseMessage.h"
#include "CountIngredientsMessage.h"
#include "CraftItemMessage.h"
#include "FadeCompleteMessage.h"
#include "TestMessage.h"
#include "PartyBackpackChangedMessage.h"
#include "PartyPlotItemsChangedMessage.h"
#include "ContainerChangedMessage.h"
#include "SelectedGUICharacterChangedMessage.h"
#include "SetItemListFilterMessage.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "SetBackpackSortMessage.h"
#include "CharGenSelectLevelupClassMessage.h"
#include "CharGenResetCreatureMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectSpecializationMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenUpdateBeardMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "CharGenSaveInfoMessage.h"
#include "PerformAbilityMessage.h"
#include "GiftItemMessage.h"
#include "RequestTargetMessage.h"
#include "SkipDialogMessage.h"
#include "SelectResponseMessage.h"
#include "SelectCharacterMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "SelectPartyMemberIndexMessage.h"
#include "ToggleFullPartySelectMessage.h"
#include "ToggleHoldPartyMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "SelectHostileUnderCursorMessage.h"
#include "ShowPartyPickerMessage.h"
#include "CenterOnMainPartyMemberMessage.h"
#include "CenterOnObjectUnderCursorMessage.h"
#include "CenterOnObjectMessage.h"
#include "SetGameModeMessage.h"
#include "AcceptChantersQuestMessage.h"
#include "ClearChanterBoardMessage.h"
#include "ApplyPartyPickerChangesMessage.h"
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
#include "LoadExternalSaveMessage.h"
#include "DeleteSaveGameMessage.h"
#include "SaveKeyFrameMessage.h"
#include "RefreshHeroesMessage.h"
#include "RefreshHeroesForImportMessage.h"
#include "SelectHeroMessage.h"
#include "DeleteHeroMessage.h"
#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"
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
#include "DirtyPresetMessage.h"
#include "LoadPresetMessage.h"
#include "SavePresetMessage.h"
#include "SetBehaviourMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"
#include "BuyItemMessage.h"
#include "SellItemMessage.h"
#include "CloseStoreMessage.h"
#include "CharGenStartMessage.h"
#include "ResetMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenAssignAbilityMessage.h"
#include "AutoLevelUpMessage.h"
#include "LoadSeededCharactersMessage.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include <hash_map>

namespace GUI {
class BeginAccountCreationFlowMessage {
public:
  static void *Create();
};
} // namespace GUI

namespace GUI {
class UpdateLanguageSelectionMessage {
public:
  static void *Create();
};
} // namespace GUI

namespace GUI {
class DoCreateAccountMessage {
public:
  static void *Create();
};
} // namespace GUI

namespace GUI {
class GUICursorLeftButtonDblClickMessage {
public:
  static void *Create();
};
} // namespace GUI

namespace GUI {
struct SharedMapEntry {
  int a;
  int b;
  int c;
};
} // namespace GUI

namespace Messages {
typedef void *(__cdecl *Creator)();
}

namespace Messages {
class MessageFactory {
public:
  void *CreateByHash(unsigned int hash);

private:
  stdext::hash_map<unsigned int, Creator> creators;
};
} // namespace Messages

// From src/Messaging/0x00489290_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00489290 MessageFactoryRegistry::RegisterText<ReConnectMessage>
template void MessageFactoryRegistry::RegisterText<ReConnectMessage>(
    const ECBase::ECString &name);

// FUNCTION: 0x00489BC0
MessageFactoryRegistry *MessageFactoryRegistry::Get() {
  static stdext::hash_map<unsigned int, GUI::SharedMapEntry> s_instance;
  return (MessageFactoryRegistry *)(&s_instance);
}

// From src/Messaging/0x004B4700_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4700 MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>
template void
MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B47C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B47C0 MessageFactoryRegistry::RegisterText<BuyDownloadMessage>
template void MessageFactoryRegistry::RegisterText<BuyDownloadMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4880_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4880 MessageFactoryRegistry::RegisterText<InstallContentMessage>
template void MessageFactoryRegistry::RegisterText<InstallContentMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4940_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4940 MessageFactoryRegistry::RegisterText<DisplayInformationDialogMessage>
template void
MessageFactoryRegistry::RegisterText<DisplayInformationDialogMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4A00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4A00 MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>
template void
MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4AC0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4AC0 MessageFactoryRegistry::RegisterText<OpenTechnicalHelpMessage>
template void MessageFactoryRegistry::RegisterText<OpenTechnicalHelpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4B80_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4B80 MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>
template void MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4C40_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4C40 MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>
template void MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x004B4D00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4D00 MessageFactoryRegistry::RegisterText<UpdateGameMessage>
template void MessageFactoryRegistry::RegisterText<UpdateGameMessage>(
    const ECBase::ECString &name);

namespace Messages {
// FUNCTION: 0x004D22B0
void *MessageFactory::CreateByHash(unsigned int hash) {
  stdext::hash_map<unsigned int, Creator>::iterator it = creators.find(hash);
  if (it != creators.end()) {
    return it->second();
  }
  return 0;
}
} // namespace Messages

// From src/Messaging/0x00525EF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00525EF0 MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00525FB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00525FB0 MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00526070_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526070 MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00526130_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526130 MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x005261F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005261F0 MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x005262B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005262B0 MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00526370_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526370 MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>
template void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x005DC200_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005DC200 MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x005DC2C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005DC2C0 MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>
template void
MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061D970_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061D970 MessageFactoryRegistry::RegisterText<DoLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoLoginMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DA30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DA30 MessageFactoryRegistry::RegisterText<DoLogoutMessage>
template void MessageFactoryRegistry::RegisterText<DoLogoutMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DAF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DAF0 MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DBB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DBB0 MessageFactoryRegistry::RegisterText<ErrorResultMessage>
template void MessageFactoryRegistry::RegisterText<ErrorResultMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DC70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DC70 MessageFactoryRegistry::RegisterText<GUI::BeginAccountCreationFlowMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::BeginAccountCreationFlowMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DD30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DD30 MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>
template void
MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DDF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DDF0 MessageFactoryRegistry::RegisterText<GUI::UpdateLanguageSelectionMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::UpdateLanguageSelectionMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DEB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DEB0 MessageFactoryRegistry::RegisterText<GUI::DoCreateAccountMessage>
template void MessageFactoryRegistry::RegisterText<GUI::DoCreateAccountMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061DF70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DF70 MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>
template void
MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061E030_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E030 MessageFactoryRegistry::RegisterText<ViewTOSMessage>
template void MessageFactoryRegistry::RegisterText<ViewTOSMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061E0F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E0F0 MessageFactoryRegistry::RegisterText<CancelTOSMessage>
template void MessageFactoryRegistry::RegisterText<CancelTOSMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061E1B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E1B0 MessageFactoryRegistry::RegisterText<AcceptTOSMessage>
template void MessageFactoryRegistry::RegisterText<AcceptTOSMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061E270_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E270 MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>
template void MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0061E330_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E330 MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>
template void MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00625BD0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625BD0 MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>
template void
MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00625C90_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625C90 MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>
template void
MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00625D50_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625D50 MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>
template void
MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00625E10_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625E10 MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>
template void
MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00625ED0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625ED0 MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>
template void MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00625F90_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625F90 MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>
template void
MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00626050_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626050 MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>
template void
MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00626110_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626110 MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>
template void
MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006261D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006261D0 MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>
template void
MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00626290_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626290 MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>
template void MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00626350_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626350 MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>
template void MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00626410_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626410 MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>
template void MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00639530_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00639530 MessageFactoryRegistry::RegisterText<HideAlertMessage>
template void MessageFactoryRegistry::RegisterText<HideAlertMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006395F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006395F0 MessageFactoryRegistry::RegisterText<HideUberAlertMessage>
template void MessageFactoryRegistry::RegisterText<HideUberAlertMessage>(
    const ECBase::ECString &name);

// FUNCTION: 0x006872A0 MessageFactoryRegistry::RegisterText<OnMinimapScaleChangedMessage>
template void
MessageFactoryRegistry::RegisterText<OnMinimapScaleChangedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006F4CD0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006F4CD0 MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>
template void MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00701D30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00701D30 MessageFactoryRegistry::RegisterText<WorldMapClosedMessage>
template void MessageFactoryRegistry::RegisterText<WorldMapClosedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00701DF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00701DF0 MessageFactoryRegistry::RegisterText<WorldMapPreTransitionMessage>
template void
MessageFactoryRegistry::RegisterText<WorldMapPreTransitionMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00701EB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00701EB0 MessageFactoryRegistry::RegisterText<WorldMapSwapMapsMessage>
template void MessageFactoryRegistry::RegisterText<WorldMapSwapMapsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00709B70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00709B70 MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007133D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007133D0 MessageFactoryRegistry::RegisterText<SetQuickslotMessage>
template void MessageFactoryRegistry::RegisterText<SetQuickslotMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007175B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007175B0 MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>
template void MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00717670_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00717670 MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>
template void MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00717730_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00717730 MessageFactoryRegistry::RegisterText<HideBookFrontMessage>
template void MessageFactoryRegistry::RegisterText<HideBookFrontMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007177F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007177F0 MessageFactoryRegistry::RegisterText<HideBookBackMessage>
template void MessageFactoryRegistry::RegisterText<HideBookBackMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00718F00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00718F00 MessageFactoryRegistry::RegisterText<FindAbilityChainsMessage>
template void MessageFactoryRegistry::RegisterText<FindAbilityChainsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00718FC0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00718FC0 MessageFactoryRegistry::RegisterText<AreaTransitionMessage>
template void MessageFactoryRegistry::RegisterText<AreaTransitionMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007203A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007203A0 MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>
template void MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00722180_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00722180 MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00722240_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00722240 MessageFactoryRegistry::RegisterText<UploadScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UploadScreenshotsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00722300_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00722300 MessageFactoryRegistry::RegisterText<SelectNoneAllScreenshotsMessage>
template void
MessageFactoryRegistry::RegisterText<SelectNoneAllScreenshotsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00723F40_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00723F40 MessageFactoryRegistry::RegisterText<AddInEnableMessage>
template void MessageFactoryRegistry::RegisterText<AddInEnableMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00724000_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724000 MessageFactoryRegistry::RegisterText<AddInDisableMessage>
template void MessageFactoryRegistry::RegisterText<AddInDisableMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007240C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007240C0 MessageFactoryRegistry::RegisterText<AddInDetailsMessage>
template void MessageFactoryRegistry::RegisterText<AddInDetailsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00724180_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724180 MessageFactoryRegistry::RegisterText<AddInStatusMessage>
template void MessageFactoryRegistry::RegisterText<AddInStatusMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00724240_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724240 MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>
template void MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00724300_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724300 MessageFactoryRegistry::RegisterText<GUIPRCDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<GUIPRCDialogResultMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00724CE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724CE0 MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00724DA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724DA0 MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00727CA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00727CA0 MessageFactoryRegistry::RegisterText<CountIngredientsMessage>
template void MessageFactoryRegistry::RegisterText<CountIngredientsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00727D60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00727D60 MessageFactoryRegistry::RegisterText<CraftItemMessage>
template void MessageFactoryRegistry::RegisterText<CraftItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00728E10_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00728E10 MessageFactoryRegistry::RegisterText<FadeCompleteMessage>
template void MessageFactoryRegistry::RegisterText<FadeCompleteMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0072AF00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0072AF00 MessageFactoryRegistry::RegisterText<TestMessage>
template void
MessageFactoryRegistry::RegisterText<TestMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732280_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732280 MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>
template void MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00732340_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732340 MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>
template void
MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00732400_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732400 MessageFactoryRegistry::RegisterText<ContainerChangedMessage>
template void MessageFactoryRegistry::RegisterText<ContainerChangedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007324C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007324C0 MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>
template void
MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00732580_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732580 MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>
template void MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00732640_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732640 MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>
template void
MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00732700_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732700 MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>
template void MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00734170_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00734170 MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>
template void
MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073A6A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A6A0 MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>
template void MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073A760_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A760 MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073A820_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A820 MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073A8E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A8E0 MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073A9A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A9A0 MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>
template void
MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073AA60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AA60 MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>
template void
MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073AB20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AB20 MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>
template void
MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073ABE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073ABE0 MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>
template void
MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073ACA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073ACA0 MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073AD60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AD60 MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>
template void MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073AE20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AE20 MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>
template void MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073AEE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AEE0 MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780120_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780120 MessageFactoryRegistry::RegisterText<PerformAbilityMessage>
template void MessageFactoryRegistry::RegisterText<PerformAbilityMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007802A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007802A0 MessageFactoryRegistry::RegisterText<GiftItemMessage>
template void MessageFactoryRegistry::RegisterText<GiftItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780420_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780420 MessageFactoryRegistry::RegisterText<RequestTargetMessage>
template void MessageFactoryRegistry::RegisterText<RequestTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007805A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007805A0 MessageFactoryRegistry::RegisterText<SkipDialogMessage>
template void MessageFactoryRegistry::RegisterText<SkipDialogMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780720_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780720 MessageFactoryRegistry::RegisterText<SelectResponseMessage>
template void MessageFactoryRegistry::RegisterText<SelectResponseMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007808A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007808A0 MessageFactoryRegistry::RegisterText<SelectCharacterMessage>
template void MessageFactoryRegistry::RegisterText<SelectCharacterMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780A20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780A20 MessageFactoryRegistry::RegisterText<SelectNextCharacterMessage>
template void MessageFactoryRegistry::RegisterText<SelectNextCharacterMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780BA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780BA0 MessageFactoryRegistry::RegisterText<SelectPreviousCharacterMessage>
template void
MessageFactoryRegistry::RegisterText<SelectPreviousCharacterMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780D20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780D20 MessageFactoryRegistry::RegisterText<SelectPartyMemberIndexMessage>
template void
MessageFactoryRegistry::RegisterText<SelectPartyMemberIndexMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00780EA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00780EA0 MessageFactoryRegistry::RegisterText<ToggleFullPartySelectMessage>
template void
MessageFactoryRegistry::RegisterText<ToggleFullPartySelectMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781020_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781020 MessageFactoryRegistry::RegisterText<ToggleHoldPartyMessage>
template void MessageFactoryRegistry::RegisterText<ToggleHoldPartyMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007811A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007811A0 MessageFactoryRegistry::RegisterText<SelectPartyMemberUnderCursorMessage>
template void
MessageFactoryRegistry::RegisterText<SelectPartyMemberUnderCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781320_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781320 MessageFactoryRegistry::RegisterText<SelectHostileUnderCursorMessage>
template void
MessageFactoryRegistry::RegisterText<SelectHostileUnderCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007814A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007814A0 MessageFactoryRegistry::RegisterText<ShowPartyPickerMessage>
template void MessageFactoryRegistry::RegisterText<ShowPartyPickerMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781620_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781620 MessageFactoryRegistry::RegisterText<CenterOnMainPartyMemberMessage>
template void
MessageFactoryRegistry::RegisterText<CenterOnMainPartyMemberMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007817A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007817A0 MessageFactoryRegistry::RegisterText<CenterOnObjectUnderCursorMessage>
template void
MessageFactoryRegistry::RegisterText<CenterOnObjectUnderCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781920_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781920 MessageFactoryRegistry::RegisterText<CenterOnObjectMessage>
template void MessageFactoryRegistry::RegisterText<CenterOnObjectMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781AA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781AA0 MessageFactoryRegistry::RegisterText<SetGameModeMessage>
template void MessageFactoryRegistry::RegisterText<SetGameModeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781C20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781C20 MessageFactoryRegistry::RegisterText<AcceptChantersQuestMessage>
template void MessageFactoryRegistry::RegisterText<AcceptChantersQuestMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781DA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781DA0 MessageFactoryRegistry::RegisterText<ClearChanterBoardMessage>
template void MessageFactoryRegistry::RegisterText<ClearChanterBoardMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00781F20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00781F20 MessageFactoryRegistry::RegisterText<ApplyPartyPickerChangesMessage>
template void
MessageFactoryRegistry::RegisterText<ApplyPartyPickerChangesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007822E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007822E0 MessageFactoryRegistry::RegisterText<MakeDonationMessage>
template void MessageFactoryRegistry::RegisterText<MakeDonationMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00782460_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00782460 MessageFactoryRegistry::RegisterText<MarkCodexAsReadMessage>
template void MessageFactoryRegistry::RegisterText<MarkCodexAsReadMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007825E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007825E0 MessageFactoryRegistry::RegisterText<MarkAllCodexAsReadMessage>
template void MessageFactoryRegistry::RegisterText<MarkAllCodexAsReadMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00782760_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00782760 MessageFactoryRegistry::RegisterText<PerformDefaultActionOnTargetMessage>
template void
MessageFactoryRegistry::RegisterText<PerformDefaultActionOnTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007828E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007828E0 MessageFactoryRegistry::RegisterText<PerformSecondaryActionOnTargetMessage>
template void
MessageFactoryRegistry::RegisterText<PerformSecondaryActionOnTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00782A60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00782A60 MessageFactoryRegistry::RegisterText<PreMoveCharacterToLocationMessage>
template void
MessageFactoryRegistry::RegisterText<PreMoveCharacterToLocationMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00782BE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00782BE0 MessageFactoryRegistry::RegisterText<MoveCharacterToLocationMessage>
template void
MessageFactoryRegistry::RegisterText<MoveCharacterToLocationMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00782D60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00782D60 MessageFactoryRegistry::RegisterText<ToggleRunWalkMessage>
template void MessageFactoryRegistry::RegisterText<ToggleRunWalkMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00782EE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00782EE0 MessageFactoryRegistry::RegisterText<ToggleTacticalCameraMessage>
template void MessageFactoryRegistry::RegisterText<ToggleTacticalCameraMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783060_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783060 MessageFactoryRegistry::RegisterText<FocusCameraOnObject>
template void MessageFactoryRegistry::RegisterText<FocusCameraOnObject>(
    const ECBase::ECString &name);

// From src/Messaging/0x007831E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007831E0 MessageFactoryRegistry::RegisterText<CursorMovedMessage>
template void MessageFactoryRegistry::RegisterText<CursorMovedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783360_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783360 MessageFactoryRegistry::RegisterText<GUICursorLeftButtonDownMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorLeftButtonDownMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007834E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007834E0 MessageFactoryRegistry::RegisterText<GUICursorLeftButtonUpMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorLeftButtonUpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783660_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783660 MessageFactoryRegistry::RegisterText<GUI::GUICursorLeftButtonDblClickMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::GUICursorLeftButtonDblClickMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007837E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007837E0 MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonDownMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonDownMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783960_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783960 MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonUpMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonUpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783AE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783AE0 MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonDblClickMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonDblClickMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783C60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783C60 MessageFactoryRegistry::RegisterText<GUICursorRightButtonDownMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorRightButtonDownMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783DE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783DE0 MessageFactoryRegistry::RegisterText<GUICursorRightButtonUpMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorRightButtonUpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00783F60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00783F60 MessageFactoryRegistry::RegisterText<GUICursorRightButtonDblClickMessage>
template void
MessageFactoryRegistry::RegisterText<GUICursorRightButtonDblClickMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007840E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007840E0 MessageFactoryRegistry::RegisterText<GUICursorMovedMessage>
template void MessageFactoryRegistry::RegisterText<GUICursorMovedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784260_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784260 MessageFactoryRegistry::RegisterText<GUICursorScrollUpMessage>
template void MessageFactoryRegistry::RegisterText<GUICursorScrollUpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007843E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007843E0 MessageFactoryRegistry::RegisterText<GUICursorScrollDownMessage>
template void MessageFactoryRegistry::RegisterText<GUICursorScrollDownMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784560_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784560 MessageFactoryRegistry::RegisterText<ActivateLinearTargetModeMessage>
template void
MessageFactoryRegistry::RegisterText<ActivateLinearTargetModeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007846E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007846E0 MessageFactoryRegistry::RegisterText<ActivateAnalogTargetModeMessage>
template void
MessageFactoryRegistry::RegisterText<ActivateAnalogTargetModeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784860_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784860 MessageFactoryRegistry::RegisterText<SelectNextHostileTargetMessage>
template void
MessageFactoryRegistry::RegisterText<SelectNextHostileTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007849E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007849E0 MessageFactoryRegistry::RegisterText<SelectPreviousHostileTargetMessage>
template void
MessageFactoryRegistry::RegisterText<SelectPreviousHostileTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784B60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784B60 MessageFactoryRegistry::RegisterText<SelectNextUsableObjectMessage>
template void
MessageFactoryRegistry::RegisterText<SelectNextUsableObjectMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784CE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784CE0 MessageFactoryRegistry::RegisterText<SelectPreviousUsableObjectMessage>
template void
MessageFactoryRegistry::RegisterText<SelectPreviousUsableObjectMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784E60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784E60 MessageFactoryRegistry::RegisterText<SelectNextCreatureTargetMessage>
template void
MessageFactoryRegistry::RegisterText<SelectNextCreatureTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00784FE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00784FE0 MessageFactoryRegistry::RegisterText<SelectPreviousCreatureTargetMessage>
template void
MessageFactoryRegistry::RegisterText<SelectPreviousCreatureTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785160_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785160 MessageFactoryRegistry::RegisterText<IsValidTargetMessage>
template void MessageFactoryRegistry::RegisterText<IsValidTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007852E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007852E0 MessageFactoryRegistry::RegisterText<SetFullScreenGUIMessage>
template void MessageFactoryRegistry::RegisterText<SetFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785460_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785460 MessageFactoryRegistry::RegisterText<ToggleFullScreenGUIMessage>
template void MessageFactoryRegistry::RegisterText<ToggleFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007855E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007855E0 MessageFactoryRegistry::RegisterText<DisplayLastFullScreenGUIMessage>
template void
MessageFactoryRegistry::RegisterText<DisplayLastFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785760_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785760 MessageFactoryRegistry::RegisterText<HideFullScreenGUIMessage>
template void MessageFactoryRegistry::RegisterText<HideFullScreenGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007858E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007858E0 MessageFactoryRegistry::RegisterText<ToggleMainInterfaceMessage>
template void MessageFactoryRegistry::RegisterText<ToggleMainInterfaceMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785A60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785A60 MessageFactoryRegistry::RegisterText<HideGUIScreenMessage>
template void MessageFactoryRegistry::RegisterText<HideGUIScreenMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785BE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785BE0 MessageFactoryRegistry::RegisterText<PushGUIScreenMessage>
template void MessageFactoryRegistry::RegisterText<PushGUIScreenMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785D60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785D60 MessageFactoryRegistry::RegisterText<PopGUIScreenMessage>
template void MessageFactoryRegistry::RegisterText<PopGUIScreenMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00785EE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00785EE0 MessageFactoryRegistry::RegisterText<ConsumeTutorialMessage>
template void MessageFactoryRegistry::RegisterText<ConsumeTutorialMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786060_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786060 MessageFactoryRegistry::RegisterText<CycleFullScreenGUILeftMessage>
template void
MessageFactoryRegistry::RegisterText<CycleFullScreenGUILeftMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007861E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007861E0 MessageFactoryRegistry::RegisterText<CycleFullScreenGUIRightMessage>
template void
MessageFactoryRegistry::RegisterText<CycleFullScreenGUIRightMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786360_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786360 MessageFactoryRegistry::RegisterText<SetSaveLoadModeMessage>
template void MessageFactoryRegistry::RegisterText<SetSaveLoadModeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007864E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007864E0 MessageFactoryRegistry::RegisterText<SaveGameMessage>
template void MessageFactoryRegistry::RegisterText<SaveGameMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786660_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786660 MessageFactoryRegistry::RegisterText<LoadGameMessage>
template void MessageFactoryRegistry::RegisterText<LoadGameMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007867E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007867E0 MessageFactoryRegistry::RegisterText<ResumeGameMessage>
template void MessageFactoryRegistry::RegisterText<ResumeGameMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786960_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786960 MessageFactoryRegistry::RegisterText<LoadExternalSaveMessage>
template void MessageFactoryRegistry::RegisterText<LoadExternalSaveMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786AE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786AE0 MessageFactoryRegistry::RegisterText<DeleteSaveGameMessage>
template void MessageFactoryRegistry::RegisterText<DeleteSaveGameMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786C60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786C60 MessageFactoryRegistry::RegisterText<SaveKeyFrameMessage>
template void MessageFactoryRegistry::RegisterText<SaveKeyFrameMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786DE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786DE0 MessageFactoryRegistry::RegisterText<RefreshHeroesMessage>
template void MessageFactoryRegistry::RegisterText<RefreshHeroesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00786F60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00786F60 MessageFactoryRegistry::RegisterText<RefreshHeroesForImportMessage>
template void
MessageFactoryRegistry::RegisterText<RefreshHeroesForImportMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007870E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007870E0 MessageFactoryRegistry::RegisterText<SelectHeroMessage>
template void MessageFactoryRegistry::RegisterText<SelectHeroMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787260_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787260 MessageFactoryRegistry::RegisterText<DeleteHeroMessage>
template void MessageFactoryRegistry::RegisterText<DeleteHeroMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007873E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007873E0 MessageFactoryRegistry::RegisterText<UpdateHeroAppearanceMessage>
template void MessageFactoryRegistry::RegisterText<UpdateHeroAppearanceMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787560_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787560 MessageFactoryRegistry::RegisterText<ImportHeroMessage>
template void MessageFactoryRegistry::RegisterText<ImportHeroMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007877A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007877A0 MessageFactoryRegistry::RegisterText<UsePlotActionMessage>
template void MessageFactoryRegistry::RegisterText<UsePlotActionMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787920_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787920 MessageFactoryRegistry::RegisterText<CameraZoomInMessage>
template void MessageFactoryRegistry::RegisterText<CameraZoomInMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787AA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787AA0 MessageFactoryRegistry::RegisterText<CameraZoomOutMessage>
template void MessageFactoryRegistry::RegisterText<CameraZoomOutMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787C20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787C20 MessageFactoryRegistry::RegisterText<PerformAbilityOnTargetUnderCursorMessage>
template void
MessageFactoryRegistry::RegisterText<PerformAbilityOnTargetUnderCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787DA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787DA0 MessageFactoryRegistry::RegisterText<CancelAbilityTargetingMessage>
template void
MessageFactoryRegistry::RegisterText<CancelAbilityTargetingMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00787F20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00787F20 MessageFactoryRegistry::RegisterText<PerformAbilityOnSelectedTargetMessage>
template void
MessageFactoryRegistry::RegisterText<PerformAbilityOnSelectedTargetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007880A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007880A0 MessageFactoryRegistry::RegisterText<PerformAbilityOnPlayerMessage>
template void
MessageFactoryRegistry::RegisterText<PerformAbilityOnPlayerMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788220_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788220 MessageFactoryRegistry::RegisterText<PerformPrimaryActionOnTargetUnderCursorMessage>
template void MessageFactoryRegistry::RegisterText<
    PerformPrimaryActionOnTargetUnderCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007883A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007883A0 MessageFactoryRegistry::RegisterText<PerformSecondaryActionOnTargetUnderCursorMessage>
template void MessageFactoryRegistry::RegisterText<
    PerformSecondaryActionOnTargetUnderCursorMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788520_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788520 MessageFactoryRegistry::RegisterText<DisplayContextMenuMessage>
template void MessageFactoryRegistry::RegisterText<DisplayContextMenuMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007886A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007886A0 MessageFactoryRegistry::RegisterText<HideContextMenuMessage>
template void MessageFactoryRegistry::RegisterText<HideContextMenuMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788820_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788820 MessageFactoryRegistry::RegisterText<PerformUseObjectMessage>
template void MessageFactoryRegistry::RegisterText<PerformUseObjectMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007889A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007889A0 MessageFactoryRegistry::RegisterText<InventoryClosedMessage>
template void MessageFactoryRegistry::RegisterText<InventoryClosedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788B20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788B20 MessageFactoryRegistry::RegisterText<PauseMessage>
template void MessageFactoryRegistry::RegisterText<PauseMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788CA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788CA0 MessageFactoryRegistry::RegisterText<UnpauseMessage>
template void MessageFactoryRegistry::RegisterText<UnpauseMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788E20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788E20 MessageFactoryRegistry::RegisterText<UserTogglePauseMessage>
template void MessageFactoryRegistry::RegisterText<UserTogglePauseMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00788FA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00788FA0 MessageFactoryRegistry::RegisterText<RefreshCreditEntriesMessage>
template void MessageFactoryRegistry::RegisterText<RefreshCreditEntriesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789120_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789120 MessageFactoryRegistry::RegisterText<ShowCreditsMessage>
template void MessageFactoryRegistry::RegisterText<ShowCreditsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007892A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007892A0 MessageFactoryRegistry::RegisterText<AcquireItemMessage>
template void MessageFactoryRegistry::RegisterText<AcquireItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789420_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789420 MessageFactoryRegistry::RegisterText<AcquireAllItemsMessage>
template void MessageFactoryRegistry::RegisterText<AcquireAllItemsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007895A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007895A0 MessageFactoryRegistry::RegisterText<DropItemMessage>
template void MessageFactoryRegistry::RegisterText<DropItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789720_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789720 MessageFactoryRegistry::RegisterText<EquipItemMessage>
template void MessageFactoryRegistry::RegisterText<EquipItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007898A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007898A0 MessageFactoryRegistry::RegisterText<UnequipItemMessage>
template void MessageFactoryRegistry::RegisterText<UnequipItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789A20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789A20 MessageFactoryRegistry::RegisterText<SwitchWeaponSetMessage>
template void MessageFactoryRegistry::RegisterText<SwitchWeaponSetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789BA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789BA0 MessageFactoryRegistry::RegisterText<SwitchWeaponSetNowMessage>
template void MessageFactoryRegistry::RegisterText<SwitchWeaponSetNowMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789D20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789D20 MessageFactoryRegistry::RegisterText<DisplayFloatyMessage>
template void MessageFactoryRegistry::RegisterText<DisplayFloatyMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00789EA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00789EA0 MessageFactoryRegistry::RegisterText<ShowFloatyMessage>
template void MessageFactoryRegistry::RegisterText<ShowFloatyMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A020_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A020 MessageFactoryRegistry::RegisterText<HideFloatyMessage>
template void MessageFactoryRegistry::RegisterText<HideFloatyMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A1A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A1A0 MessageFactoryRegistry::RegisterText<ShowAllFloatiesMessage>
template void MessageFactoryRegistry::RegisterText<ShowAllFloatiesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A320_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A320 MessageFactoryRegistry::RegisterText<HideAllFloatiesMessage>
template void MessageFactoryRegistry::RegisterText<HideAllFloatiesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A4A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A4A0 MessageFactoryRegistry::RegisterText<SkipCutsceneMessage>
template void MessageFactoryRegistry::RegisterText<SkipCutsceneMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A620_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A620 MessageFactoryRegistry::RegisterText<SkipMovieMessage>
template void MessageFactoryRegistry::RegisterText<SkipMovieMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A7A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A7A0 MessageFactoryRegistry::RegisterText<RimLoadedMessage>
template void MessageFactoryRegistry::RegisterText<RimLoadedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078A920_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078A920 MessageFactoryRegistry::RegisterText<RimUnloadedMessage>
template void MessageFactoryRegistry::RegisterText<RimUnloadedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078AAA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078AAA0 MessageFactoryRegistry::RegisterText<ShutDownToStartMenuMessage>
template void MessageFactoryRegistry::RegisterText<ShutDownToStartMenuMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078AC20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078AC20 MessageFactoryRegistry::RegisterText<LeftThumbstickMessage>
template void MessageFactoryRegistry::RegisterText<LeftThumbstickMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078ADA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078ADA0 MessageFactoryRegistry::RegisterText<RightThumbstickMessage>
template void MessageFactoryRegistry::RegisterText<RightThumbstickMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078AF20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078AF20 MessageFactoryRegistry::RegisterText<TeleportPlayerMessage>
template void MessageFactoryRegistry::RegisterText<TeleportPlayerMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B0A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B0A0 MessageFactoryRegistry::RegisterText<DeathResurrectPartyMessage>
template void MessageFactoryRegistry::RegisterText<DeathResurrectPartyMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B220_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B220 MessageFactoryRegistry::RegisterText<ExitToStartMenuMessage>
template void MessageFactoryRegistry::RegisterText<ExitToStartMenuMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B3A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B3A0 MessageFactoryRegistry::RegisterText<CharGenGoBackMessage>
template void MessageFactoryRegistry::RegisterText<CharGenGoBackMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B520_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B520 MessageFactoryRegistry::RegisterText<SetClientOptionMessage>
template void MessageFactoryRegistry::RegisterText<SetClientOptionMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B6A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B6A0 MessageFactoryRegistry::RegisterText<CommitOptionsMessage>
template void MessageFactoryRegistry::RegisterText<CommitOptionsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B820_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B820 MessageFactoryRegistry::RegisterText<RestoreDefaultsMessage>
template void MessageFactoryRegistry::RegisterText<RestoreDefaultsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078B9A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078B9A0 MessageFactoryRegistry::RegisterText<NextPageMessage>
template void MessageFactoryRegistry::RegisterText<NextPageMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078BB20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078BB20 MessageFactoryRegistry::RegisterText<PrevPageMessage>
template void MessageFactoryRegistry::RegisterText<PrevPageMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078BCA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078BCA0 MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>
template void MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078BE20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078BE20 MessageFactoryRegistry::RegisterText<EnableObjectGlowMessage>
template void MessageFactoryRegistry::RegisterText<EnableObjectGlowMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078BFA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078BFA0 MessageFactoryRegistry::RegisterText<DisableObjectGlowMessage>
template void MessageFactoryRegistry::RegisterText<DisableObjectGlowMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078C120_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078C120 MessageFactoryRegistry::RegisterText<ShowAllGuiLabelsMessage>
template void MessageFactoryRegistry::RegisterText<ShowAllGuiLabelsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078C2A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078C2A0 MessageFactoryRegistry::RegisterText<RawInputMessage>
template void MessageFactoryRegistry::RegisterText<RawInputMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078C420_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078C420 MessageFactoryRegistry::RegisterText<EnableKeyRemappingMessage>
template void MessageFactoryRegistry::RegisterText<EnableKeyRemappingMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078C5A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078C5A0 MessageFactoryRegistry::RegisterText<DisableKeyRemappingMessage>
template void MessageFactoryRegistry::RegisterText<DisableKeyRemappingMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078C720_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078C720 MessageFactoryRegistry::RegisterText<SubmitPartyChangesMessage>
template void MessageFactoryRegistry::RegisterText<SubmitPartyChangesMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078C8A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078C8A0 MessageFactoryRegistry::RegisterText<ExitPartyPickerMessage>
template void MessageFactoryRegistry::RegisterText<ExitPartyPickerMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078CA20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078CA20 MessageFactoryRegistry::RegisterText<UnselectPartyMemberMessage>
template void MessageFactoryRegistry::RegisterText<UnselectPartyMemberMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078CBA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078CBA0 MessageFactoryRegistry::RegisterText<ClearPartyPickerMessage>
template void MessageFactoryRegistry::RegisterText<ClearPartyPickerMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078CD20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078CD20 MessageFactoryRegistry::RegisterText<HideAbilityHeaderMessage>
template void MessageFactoryRegistry::RegisterText<HideAbilityHeaderMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078CEA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078CEA0 MessageFactoryRegistry::RegisterText<ShowAbilityHeaderMessage>
template void MessageFactoryRegistry::RegisterText<ShowAbilityHeaderMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0078D020_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0078D020 MessageFactoryRegistry::RegisterText<OpenConsoleMessage>
template void MessageFactoryRegistry::RegisterText<OpenConsoleMessage>(
    const ECBase::ECString &name);

namespace Messages {
BindingTextRegistry *GetBindingTextRegistry();
void __cdecl RegisterMessageName(int typeId, const ECBase::ECString &name);
template <class T> ClassInfo *__cdecl GetType();
void __cdecl RegisterFactories();
} // namespace Messages

template <class T> static __forceinline Messages::ClassInfo *InlineGetType() {
  if ((T::GetType::s_guard & 1) == 0) {
    T::GetType::s_guard |= 1;
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
      Messages::GameMessage::GetType::s_guard |= 1;
      Messages::GameMessage::s_classInfo.parent =
          &Messages::Message::s_classInfo;
    }
    T::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
  }
  return &T::s_classInfo;
}

#define REG_INLINE(T)                                                          \
  MessageFactoryRegistry::Get()->RegisterText<T>(L## #T);                      \
  Messages::GetBindingTextRegistry()->RegisterBindingText<T>(L## #T);          \
  MessageRegistry::Get()->AssignClassId(&InlineGetType<T>()->id);              \
  Messages::RegisterMessageName(InlineGetType<T>()->id, L## #T);

#define REG_CALL(T)                                                            \
  MessageFactoryRegistry::Get()->RegisterText<T>(L## #T);                      \
  Messages::GetBindingTextRegistry()->RegisterBindingText<T>(L## #T);          \
  MessageRegistry::Get()->AssignClassId(&Messages::GetType<T>()->id);          \
  Messages::RegisterMessageName(Messages::GetType<T>()->id, L## #T);

// FUNCTION: 0x0078D1A0
void __cdecl Messages::RegisterFactories() {
  REG_INLINE(PerformAbilityMessage)
  REG_INLINE(GiftItemMessage)
  REG_INLINE(RequestTargetMessage)
  REG_INLINE(SkipDialogMessage)
  REG_INLINE(SelectResponseMessage)
  REG_INLINE(SelectCharacterMessage)
  REG_INLINE(SelectNextCharacterMessage)
  REG_INLINE(SelectPreviousCharacterMessage)
  REG_INLINE(SelectPartyMemberIndexMessage)
  REG_INLINE(ToggleFullPartySelectMessage)
  REG_INLINE(ToggleHoldPartyMessage)
  REG_INLINE(SelectPartyMemberUnderCursorMessage)
  REG_INLINE(SelectHostileUnderCursorMessage)
  REG_INLINE(ShowPartyPickerMessage)
  REG_INLINE(CenterOnMainPartyMemberMessage)
  REG_INLINE(CenterOnObjectUnderCursorMessage)
  REG_INLINE(CenterOnObjectMessage)
  REG_INLINE(SetGameModeMessage)
  REG_INLINE(AcceptChantersQuestMessage)
  REG_INLINE(ClearChanterBoardMessage)
  REG_INLINE(ApplyPartyPickerChangesMessage)
  REG_INLINE(WorldMapClosedMessage)
  REG_INLINE(WorldMapPreTransitionMessage)
  REG_INLINE(WorldMapSwapMapsMessage)
  REG_INLINE(MakeDonationMessage)
  REG_INLINE(MarkCodexAsReadMessage)
  REG_INLINE(MarkAllCodexAsReadMessage)
  REG_INLINE(PerformDefaultActionOnTargetMessage)
  REG_INLINE(PerformSecondaryActionOnTargetMessage)
  REG_INLINE(PreMoveCharacterToLocationMessage)
  REG_INLINE(MoveCharacterToLocationMessage)
  REG_INLINE(ToggleRunWalkMessage)
  REG_INLINE(ToggleTacticalCameraMessage)
  REG_INLINE(FocusCameraOnObject)
  REG_INLINE(CursorMovedMessage)
  REG_INLINE(GUICursorLeftButtonDownMessage)
  REG_INLINE(GUICursorLeftButtonUpMessage)
  REG_INLINE(GUICursorLeftButtonDblClickMessage)
  REG_INLINE(GUICursorMiddleButtonDownMessage)
  REG_INLINE(GUICursorMiddleButtonUpMessage)
  REG_INLINE(GUICursorMiddleButtonDblClickMessage)
  REG_INLINE(GUICursorRightButtonDownMessage)
  REG_INLINE(GUICursorRightButtonUpMessage)
  REG_INLINE(GUICursorRightButtonDblClickMessage)
  REG_INLINE(GUICursorMovedMessage)
  REG_INLINE(GUICursorScrollUpMessage)
  REG_INLINE(GUICursorScrollDownMessage)
  REG_INLINE(ActivateLinearTargetModeMessage)
  REG_INLINE(ActivateAnalogTargetModeMessage)
  REG_INLINE(SelectNextHostileTargetMessage)
  REG_INLINE(SelectPreviousHostileTargetMessage)
  REG_INLINE(SelectNextUsableObjectMessage)
  REG_CALL(SelectPreviousUsableObjectMessage)
  REG_CALL(SelectNextCreatureTargetMessage)
  REG_CALL(SelectPreviousCreatureTargetMessage)
  REG_CALL(IsValidTargetMessage)
  REG_CALL(SetFullScreenGUIMessage)
  REG_CALL(ToggleFullScreenGUIMessage)
  REG_CALL(DisplayLastFullScreenGUIMessage)
  REG_CALL(HideFullScreenGUIMessage)
  REG_CALL(ToggleMainInterfaceMessage)
  REG_CALL(HideGUIScreenMessage)
  REG_CALL(PushGUIScreenMessage)
  REG_CALL(PopGUIScreenMessage)
  REG_CALL(ConsumeTutorialMessage)
  REG_CALL(CycleFullScreenGUILeftMessage)
  REG_CALL(CycleFullScreenGUIRightMessage)
  REG_CALL(SetSaveLoadModeMessage)
  REG_CALL(SaveGameMessage)
  REG_CALL(LoadGameMessage)
  REG_CALL(ResumeGameMessage)
  REG_CALL(LoadExternalSaveMessage)
  REG_CALL(DeleteSaveGameMessage)
  REG_CALL(SaveKeyFrameMessage)
  REG_CALL(RefreshHeroesMessage)
  REG_CALL(RefreshHeroesForImportMessage)
  REG_CALL(SelectHeroMessage)
  REG_CALL(DeleteHeroMessage)
  REG_CALL(UpdateHeroAppearanceMessage)
  REG_CALL(ImportHeroMessage)
  REG_CALL(CharGenUpdateBeardMessage)
  REG_CALL(UsePlotActionMessage)
  REG_CALL(CameraZoomInMessage)
  REG_CALL(CameraZoomOutMessage)
  REG_CALL(PerformAbilityOnTargetUnderCursorMessage)
  REG_CALL(CancelAbilityTargetingMessage)
  REG_CALL(PerformAbilityOnSelectedTargetMessage)
  REG_CALL(PerformAbilityOnPlayerMessage)
  REG_CALL(PerformPrimaryActionOnTargetUnderCursorMessage)
  REG_CALL(PerformSecondaryActionOnTargetUnderCursorMessage)
  REG_CALL(DisplayContextMenuMessage)
  REG_CALL(HideContextMenuMessage)
  REG_CALL(PerformUseObjectMessage)
  REG_CALL(InventoryClosedMessage)
  REG_CALL(PauseMessage)
  REG_CALL(UnpauseMessage)
  REG_CALL(UserTogglePauseMessage)
  REG_CALL(RefreshCreditEntriesMessage)
  REG_CALL(ShowCreditsMessage)
  REG_CALL(AcquireItemMessage)
  REG_CALL(AcquireAllItemsMessage)
  REG_CALL(DropItemMessage)
  REG_CALL(EquipItemMessage)
  REG_CALL(UnequipItemMessage)
  REG_CALL(SwitchWeaponSetMessage)
  REG_CALL(SwitchWeaponSetNowMessage)
  REG_CALL(DisplayFloatyMessage)
  REG_CALL(ShowFloatyMessage)
  REG_CALL(HideFloatyMessage)
  REG_CALL(ShowAllFloatiesMessage)
  REG_CALL(HideAllFloatiesMessage)
  REG_CALL(SkipCutsceneMessage)
  REG_CALL(SkipMovieMessage)
  REG_CALL(RimLoadedMessage)
  REG_CALL(RimUnloadedMessage)
  REG_CALL(ShutDownToStartMenuMessage)
  REG_CALL(LeftThumbstickMessage)
  REG_CALL(RightThumbstickMessage)
  REG_CALL(TeleportPlayerMessage)
  REG_CALL(DeathResurrectPartyMessage)
  REG_CALL(ExitToStartMenuMessage)
  REG_CALL(CharGenGoBackMessage)
  REG_CALL(SetClientOptionMessage)
  REG_CALL(CommitOptionsMessage)
  REG_CALL(RestoreDefaultsMessage)
  REG_CALL(NextPageMessage)
  REG_CALL(PrevPageMessage)
  REG_CALL(TakeScreenshotMessage)
  REG_CALL(EnableObjectGlowMessage)
  REG_CALL(DisableObjectGlowMessage)
  REG_CALL(ShowAllGuiLabelsMessage)
  REG_CALL(RawInputMessage)
  REG_CALL(EnableKeyRemappingMessage)
  REG_CALL(DisableKeyRemappingMessage)
  REG_CALL(SubmitPartyChangesMessage)
  REG_CALL(ExitPartyPickerMessage)
  REG_CALL(UnselectPartyMemberMessage)
  REG_CALL(ClearPartyPickerMessage)
  REG_CALL(HideAbilityHeaderMessage)
  REG_CALL(ShowAbilityHeaderMessage)
  REG_CALL(OpenConsoleMessage)
}

#undef REG_CALL
#undef REG_INLINE

// From src/Messaging/0x007B0390_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0390 MessageFactoryRegistry::RegisterText<DirtyPresetMessage>
template void MessageFactoryRegistry::RegisterText<DirtyPresetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007B0450_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0450 MessageFactoryRegistry::RegisterText<LoadPresetMessage>
template void MessageFactoryRegistry::RegisterText<LoadPresetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007B0510_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0510 MessageFactoryRegistry::RegisterText<SavePresetMessage>
template void MessageFactoryRegistry::RegisterText<SavePresetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007B05D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B05D0 MessageFactoryRegistry::RegisterText<SetBehaviourMessage>
template void MessageFactoryRegistry::RegisterText<SetBehaviourMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007B0690_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0690 MessageFactoryRegistry::RegisterText<RefreshTacticsDataMessage>
template void MessageFactoryRegistry::RegisterText<RefreshTacticsDataMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007B0750_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0750 MessageFactoryRegistry::RegisterText<ValidateActionMessage>
template void MessageFactoryRegistry::RegisterText<ValidateActionMessage>(
    const ECBase::ECString &name);

// FUNCTION: 0x007BBD40 MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>
template void MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007ED530_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED530 MessageFactoryRegistry::RegisterText<BuyItemMessage>
template void MessageFactoryRegistry::RegisterText<BuyItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007ED5F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED5F0 MessageFactoryRegistry::RegisterText<SellItemMessage>
template void MessageFactoryRegistry::RegisterText<SellItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007ED6B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED6B0 MessageFactoryRegistry::RegisterText<CloseStoreMessage>
template void MessageFactoryRegistry::RegisterText<CloseStoreMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD330_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD330 MessageFactoryRegistry::RegisterText<CharGenStartMessage>
template void MessageFactoryRegistry::RegisterText<CharGenStartMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD3F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD3F0 MessageFactoryRegistry::RegisterText<ResetMessage>
template void MessageFactoryRegistry::RegisterText<ResetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD4B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD4B0 MessageFactoryRegistry::RegisterText<CharGenEndMessage>
template void MessageFactoryRegistry::RegisterText<CharGenEndMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD570_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD570 MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>
template void
MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD630_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD630 MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>
template void MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD6F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD6F0 MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>
template void MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD7B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD7B0 MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>
template void MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x007FD870_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD870 MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>
template void
MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>(
    const ECBase::ECString &name);

#include "PCH/GUIPCH.h"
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
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "DoCreateAccountMessage.h"
#include <hash_map>

// From src/Messaging/0x00489290_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00489290 MessageFactoryRegistry::RegisterText<ReConnectMessage>
template void MessageFactoryRegistry::RegisterText<ReConnectMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4700_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4700 MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>
template void MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B47C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B47C0 MessageFactoryRegistry::RegisterText<BuyDownloadMessage>
template void MessageFactoryRegistry::RegisterText<BuyDownloadMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4880_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4880 MessageFactoryRegistry::RegisterText<InstallContentMessage>
template void MessageFactoryRegistry::RegisterText<InstallContentMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4940_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4940 MessageFactoryRegistry::RegisterText<DisplayInformationDialogMessage>
template void MessageFactoryRegistry::RegisterText<DisplayInformationDialogMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4A00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4A00 MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>
template void MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4AC0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4AC0 MessageFactoryRegistry::RegisterText<OpenTechnicalHelpMessage>
template void MessageFactoryRegistry::RegisterText<OpenTechnicalHelpMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4B80_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4B80 MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>
template void MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4C40_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4C40 MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>
template void MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>(const ECBase::ECString &name);

// From src/Messaging/0x004B4D00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x004B4D00 MessageFactoryRegistry::RegisterText<UpdateGameMessage>
template void MessageFactoryRegistry::RegisterText<UpdateGameMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00525EF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00525EF0 MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00525FB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00525FB0 MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00526070_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526070 MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00526130_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526130 MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const ECBase::ECString &name);

// From src/Messaging/0x005261F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005261F0 MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const ECBase::ECString &name);

// From src/Messaging/0x005262B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005262B0 MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00526370_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526370 MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>
template void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const ECBase::ECString &name);

// From src/Messaging/0x005DC200_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005DC200 MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>(const ECBase::ECString &name);

// From src/Messaging/0x005DC2C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005DC2C0 MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>
template void MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061D970_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061D970 MessageFactoryRegistry::RegisterText<DoLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoLoginMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DA30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DA30 MessageFactoryRegistry::RegisterText<DoLogoutMessage>
template void MessageFactoryRegistry::RegisterText<DoLogoutMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DAF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DAF0 MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DBB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DBB0 MessageFactoryRegistry::RegisterText<ErrorResultMessage>
template void MessageFactoryRegistry::RegisterText<ErrorResultMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DC70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DC70 MessageFactoryRegistry::RegisterText<BeginAccountCreationFlowMessage>
template void MessageFactoryRegistry::RegisterText<BeginAccountCreationFlowMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DD30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DD30 MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>
template void MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DDF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DDF0 MessageFactoryRegistry::RegisterText<UpdateLanguageSelectionMessage>
template void MessageFactoryRegistry::RegisterText<UpdateLanguageSelectionMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DEB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DEB0 MessageFactoryRegistry::RegisterText<DoCreateAccountMessage>
template void MessageFactoryRegistry::RegisterText<DoCreateAccountMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DF70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DF70 MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>
template void MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E030_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E030 MessageFactoryRegistry::RegisterText<ViewTOSMessage>
template void MessageFactoryRegistry::RegisterText<ViewTOSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E0F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E0F0 MessageFactoryRegistry::RegisterText<CancelTOSMessage>
template void MessageFactoryRegistry::RegisterText<CancelTOSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E1B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E1B0 MessageFactoryRegistry::RegisterText<AcceptTOSMessage>
template void MessageFactoryRegistry::RegisterText<AcceptTOSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E270_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E270 MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>
template void MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E330_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E330 MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>
template void MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625BD0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625BD0 MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625C90_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625C90 MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625D50_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625D50 MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>
template void MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625E10_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625E10 MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625ED0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625ED0 MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>
template void MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625F90_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625F90 MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626050_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626050 MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626110_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626110 MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x006261D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006261D0 MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>
template void MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626290_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626290 MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>
template void MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626350_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626350 MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>
template void MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626410_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626410 MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>
template void MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00639530_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00639530 MessageFactoryRegistry::RegisterText<HideAlertMessage>
template void MessageFactoryRegistry::RegisterText<HideAlertMessage>(const ECBase::ECString &name);

// From src/Messaging/0x006395F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006395F0 MessageFactoryRegistry::RegisterText<HideUberAlertMessage>
template void MessageFactoryRegistry::RegisterText<HideUberAlertMessage>(const ECBase::ECString &name);

// FUNCTION: 0x006872A0 MessageFactoryRegistry::RegisterText<OnMinimapScaleChangedMessage>
template void MessageFactoryRegistry::RegisterText<OnMinimapScaleChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x006F4CD0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006F4CD0 MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>
template void MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00709B70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00709B70 MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007133D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007133D0 MessageFactoryRegistry::RegisterText<SetQuickslotMessage>
template void MessageFactoryRegistry::RegisterText<SetQuickslotMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007175B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007175B0 MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>
template void MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00717670_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00717670 MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>
template void MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00717730_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00717730 MessageFactoryRegistry::RegisterText<HideBookFrontMessage>
template void MessageFactoryRegistry::RegisterText<HideBookFrontMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007177F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007177F0 MessageFactoryRegistry::RegisterText<HideBookBackMessage>
template void MessageFactoryRegistry::RegisterText<HideBookBackMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00718F00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00718F00 MessageFactoryRegistry::RegisterText<FindAbilityChainsMessage>
template void MessageFactoryRegistry::RegisterText<FindAbilityChainsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00718FC0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00718FC0 MessageFactoryRegistry::RegisterText<AreaTransitionMessage>
template void MessageFactoryRegistry::RegisterText<AreaTransitionMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007203A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007203A0 MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>
template void MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00722180_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00722180 MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00722240_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00722240 MessageFactoryRegistry::RegisterText<UploadScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UploadScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00722300_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00722300 MessageFactoryRegistry::RegisterText<SelectNoneAllScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<SelectNoneAllScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00723F40_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00723F40 MessageFactoryRegistry::RegisterText<AddInEnableMessage>
template void MessageFactoryRegistry::RegisterText<AddInEnableMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724000_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724000 MessageFactoryRegistry::RegisterText<AddInDisableMessage>
template void MessageFactoryRegistry::RegisterText<AddInDisableMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007240C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007240C0 MessageFactoryRegistry::RegisterText<AddInDetailsMessage>
template void MessageFactoryRegistry::RegisterText<AddInDetailsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724180_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724180 MessageFactoryRegistry::RegisterText<AddInStatusMessage>
template void MessageFactoryRegistry::RegisterText<AddInStatusMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724240_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724240 MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>
template void MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724300_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724300 MessageFactoryRegistry::RegisterText<GUIPRCDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<GUIPRCDialogResultMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724CE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724CE0 MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724DA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724DA0 MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00727CA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00727CA0 MessageFactoryRegistry::RegisterText<CountIngredientsMessage>
template void MessageFactoryRegistry::RegisterText<CountIngredientsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00727D60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00727D60 MessageFactoryRegistry::RegisterText<CraftItemMessage>
template void MessageFactoryRegistry::RegisterText<CraftItemMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00728E10_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00728E10 MessageFactoryRegistry::RegisterText<FadeCompleteMessage>
template void MessageFactoryRegistry::RegisterText<FadeCompleteMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0072AF00_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0072AF00 MessageFactoryRegistry::RegisterText<TestMessage>
template void MessageFactoryRegistry::RegisterText<TestMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732280_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732280 MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>
template void MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732340_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732340 MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>
template void MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732400_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732400 MessageFactoryRegistry::RegisterText<ContainerChangedMessage>
template void MessageFactoryRegistry::RegisterText<ContainerChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007324C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007324C0 MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>
template void MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732580_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732580 MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>
template void MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732640_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732640 MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>
template void MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732700_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732700 MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>
template void MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00734170_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00734170 MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A6A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A6A0 MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>
template void MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A760_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A760 MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A820_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A820 MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A8E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A8E0 MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A9A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A9A0 MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AA60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AA60 MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AB20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AB20 MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>
template void MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073ABE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073ABE0 MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073ACA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073ACA0 MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AD60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AD60 MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>
template void MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AE20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AE20 MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>
template void MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AEE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AEE0 MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>(const ECBase::ECString &name);

namespace Messages
{
BindingTextRegistry *GetBindingTextRegistry();
void __cdecl RegisterMessageName(int typeId, const ECBase::ECString &name);
template <class T> inline __declspec(noinline) ClassInfo *__cdecl GetType()
{
    if ((T::GetType::s_guard & 1) == 0)
    {
        T::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        T::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &T::s_classInfo;
}
void __cdecl RegisterFactories();
} // namespace Messages

template <class T> static __forceinline Messages::ClassInfo *InlineGetType()
{
    if ((T::GetType::s_guard & 1) == 0)
    {
        T::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        T::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &T::s_classInfo;
}

#define REG_INLINE(T)                                                                                                  \
    MessageFactoryRegistry::Get()->RegisterText<T>(L## #T);                                                            \
    Messages::GetBindingTextRegistry()->RegisterBindingText<T>(L## #T);                                                \
    MessageRegistry::Get()->AssignClassId(&InlineGetType<T>()->id);                                                    \
    Messages::RegisterMessageName(InlineGetType<T>()->id, L## #T);

#define REG_CALL(T)                                                                                                    \
    MessageFactoryRegistry::Get()->RegisterText<T>(L## #T);                                                            \
    Messages::GetBindingTextRegistry()->RegisterBindingText<T>(L## #T);                                                \
    MessageRegistry::Get()->AssignClassId(&Messages::GetType<T>()->id);                                                \
    Messages::RegisterMessageName(Messages::GetType<T>()->id, L## #T);

#undef REG_CALL
#undef REG_INLINE

// From src/Messaging/0x007B0390_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0390 MessageFactoryRegistry::RegisterText<DirtyPresetMessage>
template void MessageFactoryRegistry::RegisterText<DirtyPresetMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007B0450_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0450 MessageFactoryRegistry::RegisterText<LoadPresetMessage>
template void MessageFactoryRegistry::RegisterText<LoadPresetMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007B0510_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0510 MessageFactoryRegistry::RegisterText<SavePresetMessage>
template void MessageFactoryRegistry::RegisterText<SavePresetMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007B05D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B05D0 MessageFactoryRegistry::RegisterText<SetBehaviourMessage>
template void MessageFactoryRegistry::RegisterText<SetBehaviourMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007B0690_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0690 MessageFactoryRegistry::RegisterText<RefreshTacticsDataMessage>
template void MessageFactoryRegistry::RegisterText<RefreshTacticsDataMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007B0750_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007B0750 MessageFactoryRegistry::RegisterText<ValidateActionMessage>
template void MessageFactoryRegistry::RegisterText<ValidateActionMessage>(const ECBase::ECString &name);

// FUNCTION: 0x007BBD40 MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>
template void MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007ED530_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED530 MessageFactoryRegistry::RegisterText<BuyItemMessage>
template void MessageFactoryRegistry::RegisterText<BuyItemMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007ED5F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED5F0 MessageFactoryRegistry::RegisterText<SellItemMessage>
template void MessageFactoryRegistry::RegisterText<SellItemMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007ED6B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED6B0 MessageFactoryRegistry::RegisterText<CloseStoreMessage>
template void MessageFactoryRegistry::RegisterText<CloseStoreMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD330_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD330 MessageFactoryRegistry::RegisterText<CharGenStartMessage>
template void MessageFactoryRegistry::RegisterText<CharGenStartMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD3F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD3F0 MessageFactoryRegistry::RegisterText<ResetMessage>
template void MessageFactoryRegistry::RegisterText<ResetMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD4B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD4B0 MessageFactoryRegistry::RegisterText<CharGenEndMessage>
template void MessageFactoryRegistry::RegisterText<CharGenEndMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD570_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD570 MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>
template void MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD630_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD630 MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>
template void MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD6F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD6F0 MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>
template void MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD7B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD7B0 MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>
template void MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD870_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD870 MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>
template void MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>(
    const ECBase::ECString &name);

#include "PCH/GUIPCH.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUISystem.h"
#include "GUI/ScaleformManager.h"
#include "GameMode.h"
#include "SaveLoadProxy.h"
#include "CTlkTable.h"
#include "GUI/GUILogin.h"
#include "GameModeController.h"
#include "GameModeCharGen.h"
#include "GameModeCutscene.h"
#include "GameModeDead.h"
#include "GameModeDialog.h"
#include "GameModeExplore.h"
#include "GameModeGUI.h"
#include "GameModeMovie.h"
#include "GameModePartyPicker.h"
#include "GameModePregame.h"
#include "CCParty.h"
#include "PRCGUIShared.h"
#include "Eclipse/GroupedInputMappings.h"
#include "GUI/GUIBookback.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUICharGenBase.h"
#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIContentManager.h"
#include "GUI/GUICrafting.h"
#include "GUI/GUIDebugOptions.h"
#include "GUI/GUIFadeToBlackLoading.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIItemExamine.h"
#include "GUI/GUILevelUp.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIPopupLayer.h"
#include "GUI/GUIPurchaseConfirm.h"
#include "GUI/GUIScreenshots.h"
#include "GUI/GUIStore.h"
#include "PartyTactics.h"
#include "Store.h"
#include "WorldMap.h"
#include "ArmyControl.h"
#include "OnlineFeatures.h"
#include "TutorialControl.h"
#include "Journal.h"

// Specialized in src/Data/AttributeFloatText.cpp (0x005E6110) and src/Data/FreeFunctions.cpp (0x004B1BF0).
template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText();
template <>
ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText();
namespace GUI
{
class __single_inheritance ScaleformManager;
}

namespace Messages
{
namespace Private
{
// From
// src/Messaging/0x004785A0_Messages_Private_MemberFunctionMessageHandler_Handle.cpp
// FUNCTION: 0x004785A0 Messages::Private::MemberFunctionMessageHandler<OnlineFeatures,ReConnectMessage>::Handle
template bool MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage, &OnlineFeatures::HandleMessage>::Handle(
    void *, void *);
} // namespace Private
} // namespace Messages

// Emit the packet's proven template specializations.
template class Messages::Private::MemberFunctionMessageHandler<ArmyControl, UsePlotActionMessage,
                                                               &ArmyControl::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, ApplyPartyPickerChangesMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, HideAlertMessage, &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, HideUberAlertMessage, &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, SelectCharacterMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, SelectNextCharacterMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, SelectPartyMemberIndexMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, SelectPreviousCharacterMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleFullPartySelectMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleHoldPartyMessage,
                                                               &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleRunWalkMessage, &CCParty::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage,
                                                               &CCPlaceable::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCPlaceable, DisplayFloatyMessage,
                                                               &CCPlaceable::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CCPlaceable, InventoryClosedMessage,
                                                               &CCPlaceable::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CClientExoApp, GUIDialogResultMessage,
                                                               &CClientExoApp::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CClientExoApp, LoadModuleSkipUnauthorizedMessage,
                                                               &CClientExoApp::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage,
                                                               &CClientOptions::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage,
                                                               &CClientOptions::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
                                                               &CClientOptions::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimLoadedMessage, &CTlkTable::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimUnloadedMessage,
                                                               &CTlkTable::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<ConversationData, SelectResponseMessage,
                                                               &ConversationData::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    Eclipse::GroupedInputMappings, DisableKeyRemappingMessage, &Eclipse::GroupedInputMappings::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
                                                               &Eclipse::GroupedInputMappings::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage,
                                                               &Eclipse::GroupedInputMappings::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, CycleFullScreenGUILeftMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, CycleFullScreenGUIRightMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayContextMenuMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::DialogBoxClosedMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::ForceInventoryRefreshMessage, &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToCodexMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForgotPasswordMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForumsMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToGuiWithFollowerMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToItemMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToJournalPRCTabMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToLevelUpMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToOnlineProfileMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToQuestMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToStoreMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideCharGenGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideContainerGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideInventoryGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideJournalGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::InvokeCallbackMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowCharGenGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowContainerGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowDialogBoxMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowInventoryGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowItemSplitDialogMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowJournalGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::StartDraggingMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::StopDraggingMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::TestSoundSetMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::UpdateFloatyLayerStageSizeMessage, &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideContextMenuMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideCraftingGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideFullScreenGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideGUIScreenMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, PopGUIScreenMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, PushGUIScreenMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectNextCharacterMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectPreviousCharacterMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetSoundSetMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ShowCraftingGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ToggleFullScreenGUIMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ToggleMainInterfaceMessage,
                                                               &GUI::DragonAgeGUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookBackMessage,
                                                               &GUI::GUIBookback::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookFrontMessage,
                                                               &GUI::GUIBookback::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookContentsMessage,
                                                               &GUI::GUIBookback::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookFrontMessage,
                                                               &GUI::GUIBookback::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenResetCreatureMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSaveInfoMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::GUICharGen, CharGenSelectAppearanceAndSoundSetMessage, &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectBackgroundMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectClassMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectGenderMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectNameMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectRaceMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectSpecializationMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenUpdateBeardMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenUploadInfoMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, ImportHeroMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, UpdateHeroAppearanceMessage,
                                                               &GUI::GUICharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage,
                                                               &GUI::GUICharGenBase::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAbilityMessage,
                                                               &GUI::GUICharGenBase::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAttributeMessage,
                                                               &GUI::GUICharGenBase::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenEndMessage,
                                                               &GUI::GUICharGenBase::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, ResetMessage,
                                                               &GUI::GUICharGenBase::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ClearAchievementStatusMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::GUICommunityFeatures, DeleteSelectedScreenshotsMessage, &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, FilterScreenshotListMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, GUICanDeleteSSMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, LoadScreenshotInfoMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::GUICommunityFeatures, RetrieveAchievementInfoMessage, &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::GUICommunityFeatures, RetrieveAchievementListMessage, &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveScreenshotListMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ScreenshotInfoChangedMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, SelectScreenshotMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UnselectAllScreenshotsMessage,
                                                               &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::GUICommunityFeatures, UploadSelectedScreenshotsMessage, &GUI::GUICommunityFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDetailsMessage,
                                                               &GUI::GUIContentManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
                                                               &GUI::GUIContentManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
                                                               &GUI::GUIContentManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
                                                               &GUI::GUIContentManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
                                                               &GUI::GUIContentManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
                                                               &GUI::GUIContentManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CountIngredientsMessage,
                                                               &GUI::GUICrafting::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CraftItemMessage,
                                                               &GUI::GUICrafting::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIDebugOptions, TestMessage,
                                                               &GUI::GUIDebugOptions::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIFadeToBlackLoading, FadeCompleteMessage,
                                                               &GUI::GUIFadeToBlackLoading::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ClearNewlyAcquiredFlagMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ContainerChangedMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, GUI::ForceInventoryRefreshMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyBackpackChangedMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyPlotItemsChangedMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SelectedGUICharacterChangedMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SetBackpackSortMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SetItemListFilterMessage,
                                                               &GUI::GUIInventory::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIItemExamine, ShowItemExamineMessage,
                                                               &GUI::GUIItemExamine::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenSelectLevelupClassMessage,
                                                               &GUI::GUILevelUp::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenStartMessage,
                                                               &GUI::GUILevelUp::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, AcceptTOSMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelAccountCreationMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelTOSMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCancelLoginMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLogoutMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ErrorResultMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateCountrySelectionMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage,
                                                               &GUI::GUILogin::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, CharGenAssignAbilityMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, CharGenAssignAttributeMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, EquipmentChangedMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, LoadSeededCharactersMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollCameraMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollLeftMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollRightMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, SetCameraPresetMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::GUIPaperdoll, UpdatePaperDollFromSeededCharacterMessage, &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, UpdatePortraitMessage,
                                                               &GUI::GUIPaperdoll::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage,
                                                               &GUI::GUIPopupLayer::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, CancelPurchaseMessage,
                                                               &GUI::GUIPurchaseConfirm::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, ConfirmPurchaseMessage,
                                                               &GUI::GUIPurchaseConfirm::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, DeleteScreenshotsMessage,
                                                               &GUI::GUIScreenshots::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, SelectNoneAllScreenshotsMessage,
                                                               &GUI::GUIScreenshots::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, UploadScreenshotsMessage,
                                                               &GUI::GUIScreenshots::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, PartyBackpackChangedMessage,
                                                               &GUI::GUIStore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetBackpackSortMessage,
                                                               &GUI::GUIStore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetItemListFilterMessage,
                                                               &GUI::GUIStore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, StoreChangedMessage,
                                                               &GUI::GUIStore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUISystem, GUI::SetCursorMessage,
                                                               &GUI::GUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::GUISystem, Messages::Message,
                                                               &GUI::GUISystem::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::ScaleformManager, GUICursorLeftButtonDblClickMessage, &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDownMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonUpMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::ScaleformManager, GUICursorMiddleButtonDblClickMessage, &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonDownMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonUpMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GUI::ScaleformManager, GUICursorRightButtonDblClickMessage, &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonDownMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonUpMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollDownMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollUpMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, PlayMovieMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, StopMovieMessage,
                                                               &GUI::ScaleformManager::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameMode, NextPageMessage, &GameMode::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameMode, PrevPageMessage, &GameMode::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, CharGenGoBackMessage,
                                                               &GameModeCharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, ExitToStartMenuMessage,
                                                               &GameModeCharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, FindAbilityChainsMessage,
                                                               &GameModeCharGen::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, GUI::GUIMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, LoadGameMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, OpenConsoleMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, PauseMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, RawInputMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, SaveGameMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, SelectNextCharacterMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, SelectPreviousCharacterMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, SetGameModeMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, ShutDownToStartMenuMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, TakeScreenshotMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, UnpauseMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeController, UserTogglePauseMessage,
                                                               &GameModeController::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage,
                                                               &GameModeCutscene::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeDead, DeathResurrectPartyMessage,
                                                               &GameModeDead::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SelectResponseMessage,
                                                               &GameModeDialog::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SkipDialogMessage,
                                                               &GameModeDialog::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateAnalogTargetModeMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateLinearTargetModeMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomInMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomOutMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CancelAbilityTargetingMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnMainPartyMemberMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectUnderCursorMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, DisableObjectGlowMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, EnableObjectGlowMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, FocusCameraOnObject,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, HideAllFloatiesMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, MoveCharacterToLocationMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnPlayerMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnSelectedTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GameModeExplore, PerformAbilityOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformDefaultActionOnTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GameModeExplore, PerformPrimaryActionOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformSecondaryActionOnTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<
    GameModeExplore, PerformSecondaryActionOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformUseObjectMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PreMoveCharacterToLocationMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectHostileUnderCursorMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCharacterMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCreatureTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextHostileTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextUsableObjectMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberIndexMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberUnderCursorMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCharacterMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCreatureTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousHostileTargetMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousUsableObjectMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SetQuickslotMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowAllFloatiesMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowPartyPickerMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, TeleportPlayerMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleFullPartySelectMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleHoldPartyMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleRunWalkMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleTacticalCameraMessage,
                                                               &GameModeExplore::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, AreaTransitionMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ExitToStartMenuMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, GiftItemMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, PerformAbilityMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowAllGuiLabelsMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowPartyPickerMessage,
                                                               &GameModeGUI::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModeMovie, SkipMovieMessage,
                                                               &GameModeMovie::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ClearPartyPickerMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ExitPartyPickerMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraLeftMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraRightMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SelectPartyMemberUnderCursorMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SubmitPartyChangesMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, UnselectPartyMemberMessage,
                                                               &GameModePartyPicker::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage,
                                                               &GameModePregame::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<GameModePregame, ShowCreditsMessage,
                                                               &GameModePregame::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Journal, AcceptChantersQuestMessage,
                                                               &Journal::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Journal, ClearChanterBoardMessage,
                                                               &Journal::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Journal, MarkAllCodexAsReadMessage,
                                                               &Journal::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Journal, MarkCodexAsReadMessage,
                                                               &Journal::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Journal, SetActiveQuestMessage, &Journal::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage,
                                                               &OnlineFeatures::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, BuyDownloadMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, DisplayInformationDialogMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, InstallContentMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, OpenTechnicalHelpMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, RefreshBalanceAndEntitlementsMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, RetryDownloadOrInstallMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, SetAddInSeenMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, SetOfferSeenMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, UpdateGameMessage,
                                                               &PRCGUIShared::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PartyTactics, DirtyPresetMessage,
                                                               &PartyTactics::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PartyTactics, LoadPresetMessage,
                                                               &PartyTactics::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PartyTactics, RefreshTacticsDataMessage,
                                                               &PartyTactics::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PartyTactics, SavePresetMessage,
                                                               &PartyTactics::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PartyTactics, SetBehaviourMessage,
                                                               &PartyTactics::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<PartyTactics, ValidateActionMessage,
                                                               &PartyTactics::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteSaveGameMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadGameMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, ResumeGameMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveGameMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveKeyFrameMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SelectHeroMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SetSaveLoadModeMessage,
                                                               &SaveLoadProxy::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Store, BuyItemMessage, &Store::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Store, CloseStoreMessage, &Store::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Store, OpenStoreMessage, &Store::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<Store, SellItemMessage, &Store::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<TutorialControl, ConsumeTutorialMessage,
                                                               &TutorialControl::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapClosedMessage,
                                                               &WorldMap::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapPreTransitionMessage,
                                                               &WorldMap::HandleMessage>;
template class Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapSwapMapsMessage,
                                                               &WorldMap::HandleMessage>;

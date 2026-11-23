#pragma once
#pragma push_macro("HandleMessage")
#undef HandleMessage
// Registry clients provide their own vector and allocator. Import the VC8
// iterator machinery before CTlkTable declares its separate vector layout.
#ifndef __PLACEMENT_NEW_INLINE
void* __cdecl operator new(unsigned int, void*);
#define __PLACEMENT_NEW_INLINE
#define CTLKTABLE_RESTORE_PLACEMENT_NEW
#endif
#ifndef _XMEMORY_
#define allocator VCAllocator
#define CTLKTABLE_PRIVATE_ALLOCATOR
#endif
#define wstring VCWString
#define vector VCVector
#include <vector>
#undef vector
#undef wstring
#undef allocator
#ifdef CTLKTABLE_RESTORE_PLACEMENT_NEW
#undef __PLACEMENT_NEW_INLINE
#undef CTLKTABLE_RESTORE_PLACEMENT_NEW
#endif
#pragma push_macro("WIN32_LEAN_AND_MEAN")
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#pragma pop_macro("WIN32_LEAN_AND_MEAN")
namespace CTlkTableContainers {
    using namespace std;
    // Observer clients sometimes import the VC8 library under a local name.
    __if_exists(ObserverStd::_Container_base) {
        using ObserverStd::_Vector_iterator;
        using ObserverStd::_Container_base;
        using ObserverStd::allocator;
    }
    __if_exists(ObserverContainers::_Container_base) {
        using ObserverContainers::_Vector_iterator;
        using ObserverContainers::_Container_base;
        using ObserverContainers::allocator;
    }
}
#define std CTlkTableContainers
#ifdef CTLKTABLE_PRIVATE_ALLOCATOR
#define allocator VCAllocator
#undef CTLKTABLE_PRIVATE_ALLOCATOR
#endif
// CTlkTable supplies its own legacy message hierarchy and registry facade.
#pragma push_macro("GameMessage")
#pragma push_macro("Message")
#undef GameMessage
#undef Message
#define Messages CTlkTableMessages
#define MessageRegistry CTlkTableLegacyRegistry
#include <CTlkTable.h>
#undef MessageRegistry
#undef Messages
#pragma pop_macro("Message")
#pragma pop_macro("GameMessage")
#undef allocator
#undef std

#pragma pop_macro("HandleMessage")
#include <Messages/Private/MessageHandler.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)

// Message types named by the executable template specializations.
class AcceptChantersQuestMessage;
class AcceptTOSMessage;
class AcquireAllItemsMessage;
class AcquireItemMessage;
class ActivateAnalogTargetModeMessage;
class ActivateLinearTargetModeMessage;
class AddInDetailsMessage;
class AddInDisableMessage;
class AddInEnableMessage;
class AddInStatusMessage;
class ApplyPartyPickerChangesMessage;
class AreaTransitionMessage;
class AttachRuneToItemMessage;
class AutoLevelUpMessage;
class BeginAccountCreationFlowMessage;
class BuyDownloadMessage;
class BuyItemMessage;
class CameraZoomInMessage;
class CameraZoomOutMessage;
class CancelAbilityTargetingMessage;
class CancelAccountCreationMessage;
class CancelPurchaseMessage;
class CancelTOSMessage;
class CenterOnMainPartyMemberMessage;
class CenterOnObjectMessage;
class CenterOnObjectUnderCursorMessage;
class CharGenAssignAbilityMessage;
class CharGenAssignAttributeMessage;
class CharGenEndMessage;
class CharGenGoBackMessage;
class CharGenResetCreatureMessage;
class CharGenSaveInfoMessage;
class CharGenSelectAppearanceAndSoundSetMessage;
class CharGenSelectBackgroundMessage;
class CharGenSelectClassMessage;
class CharGenSelectGenderMessage;
class CharGenSelectLevelupClassMessage;
class CharGenSelectNameMessage;
class CharGenSelectRaceMessage;
class CharGenSelectSpecializationMessage;
class CharGenStartAppearanceSceneMessage;
class CharGenStartMessage;
class CharGenUpdateBeardMessage;
class CharGenUploadInfoMessage;
class ClearAchievementStatusMessage;
class ClearChanterBoardMessage;
class ClearNewlyAcquiredFlagMessage;
class ClearPartyPickerMessage;
class CloseStoreMessage;
class CommitOptionsMessage;
class ConfirmPurchaseMessage;
class ConsumeTutorialMessage;
class ContainerChangedMessage;
class CountIngredientsMessage;
class CraftItemMessage;
class CycleFullScreenGUILeftMessage;
class CycleFullScreenGUIRightMessage;
class DeathResurrectPartyMessage;
class DeleteHeroMessage;
class DeleteSaveGameMessage;
class DeleteScreenshotsMessage;
class DeleteSelectedScreenshotsMessage;
class DetachRuneFromItemMessage;
class DirtyPresetMessage;
class DisableKeyRemappingMessage;
class DisableObjectGlowMessage;
class DisplayContextMenuMessage;
class DisplayFloatyMessage;
class DisplayInformationDialogMessage;
class DisplayLastFullScreenGUIMessage;
class DoCancelLoginMessage;
class DoCreateAccountMessage;
class DoLoginMessage;
class DoLogoutMessage;
class DropItemMessage;
class EnableKeyRemappingMessage;
class EnableObjectGlowMessage;
class EquipItemMessage;
class EquipmentChangedMessage;
class ErrorResultMessage;
class ExitPartyPickerMessage;
class ExitToStartMenuMessage;
class FadeCompleteMessage;
class FilterScreenshotListMessage;
class FindAbilityChainsMessage;
class FocusCameraOnObject;
namespace GUI { class DialogBoxClosedMessage; }
namespace GUI { class ForceInventoryRefreshMessage; }
namespace GUI { class GUIMessage; }
namespace GUI { class GoToCodexMessage; }
namespace GUI { class GoToForgotPasswordMessage; }
namespace GUI { class GoToForumsMessage; }
namespace GUI { class GoToGuiWithFollowerMessage; }
namespace GUI { class GoToItemMessage; }
namespace GUI { class GoToJournalPRCTabMessage; }
namespace GUI { class GoToLevelUpMessage; }
namespace GUI { class GoToOnlineProfileMessage; }
namespace GUI { class GoToQuestMessage; }
namespace GUI { class GoToStoreMessage; }
namespace GUI { class HideCharGenGUIMessage; }
namespace GUI { class HideContainerGUIMessage; }
namespace GUI { class HideInventoryGUIMessage; }
namespace GUI { class HideJournalGUIMessage; }
namespace GUI { class InvokeCallbackMessage; }
namespace GUI { class SetCursorMessage; }
namespace GUI { class ShowCharGenGUIMessage; }
namespace GUI { class ShowContainerGUIMessage; }
namespace GUI { class ShowDialogBoxMessage; }
namespace GUI { class ShowInventoryGUIMessage; }
namespace GUI { class ShowItemSplitDialogMessage; }
namespace GUI { class ShowJournalGUIMessage; }
namespace GUI { class StartDraggingMessage; }
namespace GUI { class StopDraggingMessage; }
namespace GUI { class TestSoundSetMessage; }
namespace GUI { class UpdateFloatyLayerStageSizeMessage; }
class GUICanDeleteSSMessage;
class GUICursorLeftButtonDblClickMessage;
class GUICursorLeftButtonDownMessage;
class GUICursorLeftButtonUpMessage;
class GUICursorMiddleButtonDblClickMessage;
class GUICursorMiddleButtonDownMessage;
class GUICursorMiddleButtonUpMessage;
class GUICursorRightButtonDblClickMessage;
class GUICursorRightButtonDownMessage;
class GUICursorRightButtonUpMessage;
class GUICursorScrollDownMessage;
class GUICursorScrollUpMessage;
class GUIDialogResultMessage;
class GUIPRCDialogResultMessage;
class GiftItemMessage;
class GoToRedeemCodeMessage;
class HandleOptionChangesMessage;
class HideAbilityHeaderMessage;
class HideAlertMessage;
class HideAllFloatiesMessage;
class HideBookBackMessage;
class HideBookFrontMessage;
class HideContextMenuMessage;
class HideCraftingGUIMessage;
class HideFullScreenGUIMessage;
class HideGUIScreenMessage;
class HideUberAlertMessage;
class ImportHeroMessage;
class InstallContentMessage;
class InventoryClosedMessage;
class LoadExternalSaveMessage;
class LoadGameMessage;
class LoadModuleSkipUnauthorizedMessage;
class LoadPresetMessage;
class LoadScreenshotInfoMessage;
class LoadSeededCharactersMessage;
class MarkAllCodexAsReadMessage;
class MarkCodexAsReadMessage;
namespace Messages { class GameMessage; }
namespace Messages { class Message; }
class MoveCharacterToLocationMessage;
class NextPageMessage;
class OnMinimapScaleChangedMessage;
class OpenConsoleMessage;
class OpenStoreMessage;
class OpenTechnicalHelpMessage;
class PanCameraLeftMessage;
class PanCameraRightMessage;
class PartyBackpackChangedMessage;
class PartyPlotItemsChangedMessage;
class PauseMessage;
class PerformAbilityMessage;
class PerformAbilityOnPlayerMessage;
class PerformAbilityOnSelectedTargetMessage;
class PerformAbilityOnTargetUnderCursorMessage;
class PerformDefaultActionOnTargetMessage;
class PerformPrimaryActionOnTargetUnderCursorMessage;
class PerformSecondaryActionOnTargetMessage;
class PerformSecondaryActionOnTargetUnderCursorMessage;
class PerformUseObjectMessage;
class PlayMovieMessage;
class PlaySoundSetEntryMessage;
class PopGUIScreenMessage;
class PreMoveCharacterToLocationMessage;
class PrevPageMessage;
class PushGUIScreenMessage;
class RawInputMessage;
class ReConnectMessage;
class RefreshBalanceAndEntitlementsMessage;
class RefreshCreditEntriesMessage;
class RefreshHeroesForImportMessage;
class RefreshHeroesMessage;
class RefreshTacticsDataMessage;
class RepairItemMessage;
class ResetMessage;
class RestoreDefaultsMessage;
class ResumeGameMessage;
class RetrieveAchievementInfoMessage;
class RetrieveAchievementListMessage;
class RetrieveScreenshotListMessage;
class RetryDownloadOrInstallMessage;
class RimLoadedMessage;
class RimUnloadedMessage;
class RotatePaperdollCameraMessage;
class RotatePaperdollLeftMessage;
class RotatePaperdollRightMessage;
class SaveGameMessage;
class SaveKeyFrameMessage;
class SavePresetMessage;
class ScreenshotInfoChangedMessage;
class ScriptDialogResultMessage;
class SelectCharacterMessage;
class SelectHeroMessage;
class SelectHostileUnderCursorMessage;
class SelectNextCharacterMessage;
class SelectNextCreatureTargetMessage;
class SelectNextHostileTargetMessage;
class SelectNextUsableObjectMessage;
class SelectNoneAllScreenshotsMessage;
class SelectPartyMemberIndexMessage;
class SelectPartyMemberUnderCursorMessage;
class SelectPreviousCharacterMessage;
class SelectPreviousCreatureTargetMessage;
class SelectPreviousHostileTargetMessage;
class SelectPreviousUsableObjectMessage;
class SelectResponseMessage;
class SelectScreenshotMessage;
class SelectedGUICharacterChangedMessage;
class SellItemMessage;
class SetActiveQuestMessage;
class SetAddInSeenMessage;
class SetBackpackSortMessage;
class SetBehaviourMessage;
class SetCameraPresetMessage;
class SetClientOptionMessage;
class SetForwardingIdMessage;
class SetFullScreenGUIMessage;
class SetGameModeMessage;
class SetItemListFilterMessage;
class SetOfferSeenMessage;
class SetQuickslotMessage;
class SetSaveLoadModeMessage;
class SetSoundSetMessage;
class ShowAbilityHeaderMessage;
class ShowAllFloatiesMessage;
class ShowAllGuiLabelsMessage;
class ShowBookContentsMessage;
class ShowBookFrontMessage;
class ShowCraftingGUIMessage;
class ShowCreditsMessage;
class ShowItemExamineMessage;
class ShowPartyPickerMessage;
class ShutDownToStartMenuMessage;
class SkipCutsceneMessage;
class SkipDialogMessage;
class SkipMovieMessage;
class StopMovieMessage;
class StoreChangedMessage;
class SubmitPartyChangesMessage;
class SwitchWeaponSetMessage;
class SwitchWeaponSetNowMessage;
class TakeScreenshotMessage;
class TeleportPlayerMessage;
class TestMessage;
class ToggleFullPartySelectMessage;
class ToggleFullScreenGUIMessage;
class ToggleHoldPartyMessage;
class ToggleMainInterfaceMessage;
class ToggleRunWalkMessage;
class ToggleTacticalCameraMessage;
class UnequipItemMessage;
class UnpauseMessage;
class UnselectAllScreenshotsMessage;
class UnselectPartyMemberMessage;
class UpdateCountrySelectionMessage;
class UpdateGameMessage;
class UpdateHeroAppearanceMessage;
class UpdateLanguageSelectionMessage;
class UpdatePaperDollFromSeededCharacterMessage;
class UpdatePortraitMessage;
class UploadScreenshotsMessage;
class UploadSelectedScreenshotsMessage;
class UsePlotActionMessage;
class UserTogglePauseMessage;
class ValidateActionMessage;
class ViewTOSMessage;
class WorldMapClosedMessage;
class WorldMapPreTransitionMessage;
class WorldMapSwapMapsMessage;

// Only the receiver overloads needed to name the proven specializations.
// RTTI uses the two-word member pointer representation, except ScaleformManager.
class ArmyControl {
public:
    bool HandleMessage(const ::UsePlotActionMessage& message);
};
class CCArea {
public:
    bool HandleMessage(const ::OnMinimapScaleChangedMessage& message);
};
class CCCreature {
public:
    bool HandleMessage(const ::AcquireAllItemsMessage& message);
    bool HandleMessage(const ::AcquireItemMessage& message);
    bool HandleMessage(const ::DisplayFloatyMessage& message);
    bool HandleMessage(const ::DropItemMessage& message);
    bool HandleMessage(const ::EquipItemMessage& message);
    bool HandleMessage(const ::HideAbilityHeaderMessage& message);
    bool HandleMessage(const ::PlaySoundSetEntryMessage& message);
    bool HandleMessage(const ::SetQuickslotMessage& message);
    bool HandleMessage(const ::SetSoundSetMessage& message);
    bool HandleMessage(const ::ShowAbilityHeaderMessage& message);
    bool HandleMessage(const ::SwitchWeaponSetMessage& message);
    bool HandleMessage(const ::SwitchWeaponSetNowMessage& message);
    bool HandleMessage(const ::UnequipItemMessage& message);
};
class CCItem {
public:
    bool HandleMessage(const ::AttachRuneToItemMessage& message);
    bool HandleMessage(const ::DetachRuneFromItemMessage& message);
    bool HandleMessage(const ::RepairItemMessage& message);
};
class CCParty {
public:
    bool HandleMessage(const ::ApplyPartyPickerChangesMessage& message);
    bool HandleMessage(const ::HideAlertMessage& message);
    bool HandleMessage(const ::HideUberAlertMessage& message);
    bool HandleMessage(const ::SelectCharacterMessage& message);
    bool HandleMessage(const ::SelectNextCharacterMessage& message);
    bool HandleMessage(const ::SelectPartyMemberIndexMessage& message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage& message);
    bool HandleMessage(const ::ToggleFullPartySelectMessage& message);
    bool HandleMessage(const ::ToggleHoldPartyMessage& message);
    bool HandleMessage(const ::ToggleRunWalkMessage& message);
};
class CCPlaceable {
public:
    bool HandleMessage(const ::AcquireItemMessage& message);
    bool HandleMessage(const ::DisplayFloatyMessage& message);
    bool HandleMessage(const ::InventoryClosedMessage& message);
};
class CClientExoApp {
public:
    bool HandleMessage(const ::GUIDialogResultMessage& message);
    bool HandleMessage(const ::LoadModuleSkipUnauthorizedMessage& message);
};
class CClientOptions {
public:
    bool HandleMessage(const ::CommitOptionsMessage& message);
    bool HandleMessage(const ::RestoreDefaultsMessage& message);
    bool HandleMessage(const ::SetClientOptionMessage& message);
};

class ConversationData {
public:
    bool HandleMessage(const ::SelectResponseMessage& message);
};
namespace Eclipse { class GroupedInputMappings {
public:
    bool HandleMessage(const ::DisableKeyRemappingMessage& message);
    bool HandleMessage(const ::EnableKeyRemappingMessage& message);
    bool HandleMessage(const ::RawInputMessage& message);
}; }
namespace GUI { class DragonAgeGUISystem {
public:
    bool HandleMessage(const ::CycleFullScreenGUILeftMessage& message);
    bool HandleMessage(const ::CycleFullScreenGUIRightMessage& message);
    bool HandleMessage(const ::DisplayContextMenuMessage& message);
    bool HandleMessage(const ::DisplayLastFullScreenGUIMessage& message);
    bool HandleMessage(const ::GUI::DialogBoxClosedMessage& message);
    bool HandleMessage(const ::GUI::ForceInventoryRefreshMessage& message);
    bool HandleMessage(const ::GUI::GoToCodexMessage& message);
    bool HandleMessage(const ::GUI::GoToForgotPasswordMessage& message);
    bool HandleMessage(const ::GUI::GoToForumsMessage& message);
    bool HandleMessage(const ::GUI::GoToGuiWithFollowerMessage& message);
    bool HandleMessage(const ::GUI::GoToItemMessage& message);
    bool HandleMessage(const ::GUI::GoToJournalPRCTabMessage& message);
    bool HandleMessage(const ::GUI::GoToLevelUpMessage& message);
    bool HandleMessage(const ::GUI::GoToOnlineProfileMessage& message);
    bool HandleMessage(const ::GUI::GoToQuestMessage& message);
    bool HandleMessage(const ::GUI::GoToStoreMessage& message);
    bool HandleMessage(const ::GUI::HideCharGenGUIMessage& message);
    bool HandleMessage(const ::GUI::HideContainerGUIMessage& message);
    bool HandleMessage(const ::GUI::HideInventoryGUIMessage& message);
    bool HandleMessage(const ::GUI::HideJournalGUIMessage& message);
    bool HandleMessage(const ::GUI::InvokeCallbackMessage& message);
    bool HandleMessage(const ::GUI::ShowCharGenGUIMessage& message);
    bool HandleMessage(const ::GUI::ShowContainerGUIMessage& message);
    bool HandleMessage(const ::GUI::ShowDialogBoxMessage& message);
    bool HandleMessage(const ::GUI::ShowInventoryGUIMessage& message);
    bool HandleMessage(const ::GUI::ShowItemSplitDialogMessage& message);
    bool HandleMessage(const ::GUI::ShowJournalGUIMessage& message);
    bool HandleMessage(const ::GUI::StartDraggingMessage& message);
    bool HandleMessage(const ::GUI::StopDraggingMessage& message);
    bool HandleMessage(const ::GUI::TestSoundSetMessage& message);
    bool HandleMessage(const ::GUI::UpdateFloatyLayerStageSizeMessage& message);
    bool HandleMessage(const ::HideContextMenuMessage& message);
    bool HandleMessage(const ::HideCraftingGUIMessage& message);
    bool HandleMessage(const ::HideFullScreenGUIMessage& message);
    bool HandleMessage(const ::HideGUIScreenMessage& message);
    bool HandleMessage(const ::PopGUIScreenMessage& message);
    bool HandleMessage(const ::PushGUIScreenMessage& message);
    bool HandleMessage(const ::SelectNextCharacterMessage& message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage& message);
    bool HandleMessage(const ::SetFullScreenGUIMessage& message);
    bool HandleMessage(const ::SetSoundSetMessage& message);
    bool HandleMessage(const ::ShowCraftingGUIMessage& message);
    bool HandleMessage(const ::ToggleFullScreenGUIMessage& message);
    bool HandleMessage(const ::ToggleMainInterfaceMessage& message);
}; }
namespace GUI { class GUIBookback {
public:
    bool HandleMessage(const ::HideBookBackMessage& message);
    bool HandleMessage(const ::HideBookFrontMessage& message);
    bool HandleMessage(const ::ShowBookContentsMessage& message);
    bool HandleMessage(const ::ShowBookFrontMessage& message);
}; }
namespace GUI { class GUICharGen {
public:
    bool HandleMessage(const ::CharGenResetCreatureMessage& message);
    bool HandleMessage(const ::CharGenSaveInfoMessage& message);
    bool HandleMessage(const ::CharGenSelectAppearanceAndSoundSetMessage& message);
    bool HandleMessage(const ::CharGenSelectBackgroundMessage& message);
    bool HandleMessage(const ::CharGenSelectClassMessage& message);
    bool HandleMessage(const ::CharGenSelectGenderMessage& message);
    bool HandleMessage(const ::CharGenSelectNameMessage& message);
    bool HandleMessage(const ::CharGenSelectRaceMessage& message);
    bool HandleMessage(const ::CharGenSelectSpecializationMessage& message);
    bool HandleMessage(const ::CharGenStartAppearanceSceneMessage& message);
    bool HandleMessage(const ::CharGenStartMessage& message);
    bool HandleMessage(const ::CharGenUpdateBeardMessage& message);
    bool HandleMessage(const ::CharGenUploadInfoMessage& message);
    bool HandleMessage(const ::ImportHeroMessage& message);
    bool HandleMessage(const ::UpdateHeroAppearanceMessage& message);
}; }
namespace GUI { class GUICharGenBase {
public:
    bool HandleMessage(const ::AutoLevelUpMessage& message);
    bool HandleMessage(const ::CharGenAssignAbilityMessage& message);
    bool HandleMessage(const ::CharGenAssignAttributeMessage& message);
    bool HandleMessage(const ::CharGenEndMessage& message);
    bool HandleMessage(const ::ResetMessage& message);
}; }
namespace GUI { class GUICommunityFeatures {
public:
    bool HandleMessage(const ::ClearAchievementStatusMessage& message);
    bool HandleMessage(const ::DeleteSelectedScreenshotsMessage& message);
    bool HandleMessage(const ::FilterScreenshotListMessage& message);
    bool HandleMessage(const ::GUICanDeleteSSMessage& message);
    bool HandleMessage(const ::LoadScreenshotInfoMessage& message);
    bool HandleMessage(const ::RetrieveAchievementInfoMessage& message);
    bool HandleMessage(const ::RetrieveAchievementListMessage& message);
    bool HandleMessage(const ::RetrieveScreenshotListMessage& message);
    bool HandleMessage(const ::ScreenshotInfoChangedMessage& message);
    bool HandleMessage(const ::SelectScreenshotMessage& message);
    bool HandleMessage(const ::UnselectAllScreenshotsMessage& message);
    bool HandleMessage(const ::UploadSelectedScreenshotsMessage& message);
}; }
namespace GUI { class GUIContentManager {
public:
    bool HandleMessage(const ::AddInDetailsMessage& message);
    bool HandleMessage(const ::AddInDisableMessage& message);
    bool HandleMessage(const ::AddInEnableMessage& message);
    bool HandleMessage(const ::AddInStatusMessage& message);
    bool HandleMessage(const ::GUIPRCDialogResultMessage& message);
    bool HandleMessage(const ::GoToRedeemCodeMessage& message);
}; }
namespace GUI { class GUICrafting {
public:
    bool HandleMessage(const ::CountIngredientsMessage& message);
    bool HandleMessage(const ::CraftItemMessage& message);
}; }
namespace GUI { class GUIDebugOptions {
public:
    bool HandleMessage(const ::TestMessage& message);
}; }
namespace GUI { class GUIFadeToBlackLoading {
public:
    bool HandleMessage(const ::FadeCompleteMessage& message);
}; }
namespace GUI { class GUIInventory {
public:
    bool HandleMessage(const ::ClearNewlyAcquiredFlagMessage& message);
    bool HandleMessage(const ::ContainerChangedMessage& message);
    bool HandleMessage(const ::GUI::ForceInventoryRefreshMessage& message);
    bool HandleMessage(const ::PartyBackpackChangedMessage& message);
    bool HandleMessage(const ::PartyPlotItemsChangedMessage& message);
    bool HandleMessage(const ::SelectedGUICharacterChangedMessage& message);
    bool HandleMessage(const ::SetBackpackSortMessage& message);
    bool HandleMessage(const ::SetItemListFilterMessage& message);
}; }
namespace GUI { class GUIItemExamine {
public:
    bool HandleMessage(const ::ShowItemExamineMessage& message);
}; }
namespace GUI { class GUILevelUp {
public:
    bool HandleMessage(const ::CharGenSelectLevelupClassMessage& message);
    bool HandleMessage(const ::CharGenStartMessage& message);
}; }
namespace GUI { class GUILogin {
public:
    bool HandleMessage(const ::AcceptTOSMessage& message);
    bool HandleMessage(const ::BeginAccountCreationFlowMessage& message);
    bool HandleMessage(const ::CancelAccountCreationMessage& message);
    bool HandleMessage(const ::CancelTOSMessage& message);
    bool HandleMessage(const ::DoCancelLoginMessage& message);
    bool HandleMessage(const ::DoCreateAccountMessage& message);
    bool HandleMessage(const ::DoLoginMessage& message);
    bool HandleMessage(const ::DoLogoutMessage& message);
    bool HandleMessage(const ::ErrorResultMessage& message);
    bool HandleMessage(const ::HandleOptionChangesMessage& message);
    bool HandleMessage(const ::SetForwardingIdMessage& message);
    bool HandleMessage(const ::UpdateCountrySelectionMessage& message);
    bool HandleMessage(const ::UpdateLanguageSelectionMessage& message);
    bool HandleMessage(const ::ViewTOSMessage& message);
}; }
namespace GUI { class GUIPaperdoll {
public:
    bool HandleMessage(const ::CharGenAssignAbilityMessage& message);
    bool HandleMessage(const ::CharGenAssignAttributeMessage& message);
    bool HandleMessage(const ::EquipmentChangedMessage& message);
    bool HandleMessage(const ::LoadSeededCharactersMessage& message);
    bool HandleMessage(const ::RotatePaperdollCameraMessage& message);
    bool HandleMessage(const ::RotatePaperdollLeftMessage& message);
    bool HandleMessage(const ::RotatePaperdollRightMessage& message);
    bool HandleMessage(const ::SetCameraPresetMessage& message);
    bool HandleMessage(const ::UpdatePaperDollFromSeededCharacterMessage& message);
    bool HandleMessage(const ::UpdatePortraitMessage& message);
}; }
namespace GUI { class GUIPopupLayer {
public:
    bool HandleMessage(const ::ScriptDialogResultMessage& message);
}; }
namespace GUI { class GUIPurchaseConfirm {
public:
    bool HandleMessage(const ::CancelPurchaseMessage& message);
    bool HandleMessage(const ::ConfirmPurchaseMessage& message);
}; }
namespace GUI { class GUIScreenshots {
public:
    bool HandleMessage(const ::DeleteScreenshotsMessage& message);
    bool HandleMessage(const ::SelectNoneAllScreenshotsMessage& message);
    bool HandleMessage(const ::UploadScreenshotsMessage& message);
}; }
namespace GUI { class GUIStore {
public:
    bool HandleMessage(const ::PartyBackpackChangedMessage& message);
    bool HandleMessage(const ::SetBackpackSortMessage& message);
    bool HandleMessage(const ::SetItemListFilterMessage& message);
    bool HandleMessage(const ::StoreChangedMessage& message);
}; }
namespace GUI { class GUISystem {
public:
    bool HandleMessage(const ::GUI::SetCursorMessage& message);
    bool HandleMessage(const ::Messages::Message& message);
}; }
namespace GUI { class __single_inheritance ScaleformManager {
public:
    bool HandleMessage(const ::GUICursorLeftButtonDblClickMessage& message);
    bool HandleMessage(const ::GUICursorLeftButtonDownMessage& message);
    bool HandleMessage(const ::GUICursorLeftButtonUpMessage& message);
    bool HandleMessage(const ::GUICursorMiddleButtonDblClickMessage& message);
    bool HandleMessage(const ::GUICursorMiddleButtonDownMessage& message);
    bool HandleMessage(const ::GUICursorMiddleButtonUpMessage& message);
    bool HandleMessage(const ::GUICursorRightButtonDblClickMessage& message);
    bool HandleMessage(const ::GUICursorRightButtonDownMessage& message);
    bool HandleMessage(const ::GUICursorRightButtonUpMessage& message);
    bool HandleMessage(const ::GUICursorScrollDownMessage& message);
    bool HandleMessage(const ::GUICursorScrollUpMessage& message);
    bool HandleMessage(const ::PlayMovieMessage& message);
    bool HandleMessage(const ::StopMovieMessage& message);
}; }
#pragma pointers_to_members(full_generality, multiple_inheritance)
class GameMode {
public:
    bool HandleMessage(const ::NextPageMessage& message);
    bool HandleMessage(const ::PrevPageMessage& message);
};
class GameModeCharGen {
public:
    bool HandleMessage(const ::CharGenGoBackMessage& message);
    bool HandleMessage(const ::ExitToStartMenuMessage& message);
    bool HandleMessage(const ::FindAbilityChainsMessage& message);
};
class GameModeController {
public:
    bool HandleMessage(const ::GUI::GUIMessage& message);
    bool HandleMessage(const ::LoadGameMessage& message);
    bool HandleMessage(const ::Messages::GameMessage& message);
    bool HandleMessage(const ::OpenConsoleMessage& message);
    bool HandleMessage(const ::PauseMessage& message);
    bool HandleMessage(const ::RawInputMessage& message);
    bool HandleMessage(const ::SaveGameMessage& message);
    bool HandleMessage(const ::SelectNextCharacterMessage& message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage& message);
    bool HandleMessage(const ::SetGameModeMessage& message);
    bool HandleMessage(const ::ShutDownToStartMenuMessage& message);
    bool HandleMessage(const ::TakeScreenshotMessage& message);
    bool HandleMessage(const ::UnpauseMessage& message);
    bool HandleMessage(const ::UserTogglePauseMessage& message);
};
class GameModeCutscene {
public:
    bool HandleMessage(const ::SkipCutsceneMessage& message);
};
class GameModeDead {
public:
    bool HandleMessage(const ::DeathResurrectPartyMessage& message);
};
class GameModeDialog {
public:
    bool HandleMessage(const ::SelectResponseMessage& message);
    bool HandleMessage(const ::SkipDialogMessage& message);
};
class GameModeExplore {
public:
    bool HandleMessage(const ::ActivateAnalogTargetModeMessage& message);
    bool HandleMessage(const ::ActivateLinearTargetModeMessage& message);
    bool HandleMessage(const ::CameraZoomInMessage& message);
    bool HandleMessage(const ::CameraZoomOutMessage& message);
    bool HandleMessage(const ::CancelAbilityTargetingMessage& message);
    bool HandleMessage(const ::CenterOnMainPartyMemberMessage& message);
    bool HandleMessage(const ::CenterOnObjectMessage& message);
    bool HandleMessage(const ::CenterOnObjectUnderCursorMessage& message);
    bool HandleMessage(const ::DisableObjectGlowMessage& message);
    bool HandleMessage(const ::EnableObjectGlowMessage& message);
    bool HandleMessage(const ::FocusCameraOnObject& message);
    bool HandleMessage(const ::HideAllFloatiesMessage& message);
    bool HandleMessage(const ::MoveCharacterToLocationMessage& message);
    bool HandleMessage(const ::PerformAbilityMessage& message);
    bool HandleMessage(const ::PerformAbilityOnPlayerMessage& message);
    bool HandleMessage(const ::PerformAbilityOnSelectedTargetMessage& message);
    bool HandleMessage(const ::PerformAbilityOnTargetUnderCursorMessage& message);
    bool HandleMessage(const ::PerformDefaultActionOnTargetMessage& message);
    bool HandleMessage(const ::PerformPrimaryActionOnTargetUnderCursorMessage& message);
    bool HandleMessage(const ::PerformSecondaryActionOnTargetMessage& message);
    bool HandleMessage(const ::PerformSecondaryActionOnTargetUnderCursorMessage& message);
    bool HandleMessage(const ::PerformUseObjectMessage& message);
    bool HandleMessage(const ::PreMoveCharacterToLocationMessage& message);
    bool HandleMessage(const ::SelectHostileUnderCursorMessage& message);
    bool HandleMessage(const ::SelectNextCharacterMessage& message);
    bool HandleMessage(const ::SelectNextCreatureTargetMessage& message);
    bool HandleMessage(const ::SelectNextHostileTargetMessage& message);
    bool HandleMessage(const ::SelectNextUsableObjectMessage& message);
    bool HandleMessage(const ::SelectPartyMemberIndexMessage& message);
    bool HandleMessage(const ::SelectPartyMemberUnderCursorMessage& message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage& message);
    bool HandleMessage(const ::SelectPreviousCreatureTargetMessage& message);
    bool HandleMessage(const ::SelectPreviousHostileTargetMessage& message);
    bool HandleMessage(const ::SelectPreviousUsableObjectMessage& message);
    bool HandleMessage(const ::SetQuickslotMessage& message);
    bool HandleMessage(const ::ShowAllFloatiesMessage& message);
    bool HandleMessage(const ::ShowPartyPickerMessage& message);
    bool HandleMessage(const ::TeleportPlayerMessage& message);
    bool HandleMessage(const ::ToggleFullPartySelectMessage& message);
    bool HandleMessage(const ::ToggleHoldPartyMessage& message);
    bool HandleMessage(const ::ToggleRunWalkMessage& message);
    bool HandleMessage(const ::ToggleTacticalCameraMessage& message);
};
class GameModeGUI {
public:
    bool HandleMessage(const ::AreaTransitionMessage& message);
    bool HandleMessage(const ::ExitToStartMenuMessage& message);
    bool HandleMessage(const ::FindAbilityChainsMessage& message);
    bool HandleMessage(const ::GiftItemMessage& message);
    bool HandleMessage(const ::PerformAbilityMessage& message);
    bool HandleMessage(const ::ShowAllGuiLabelsMessage& message);
    bool HandleMessage(const ::ShowPartyPickerMessage& message);
};
class GameModeMovie {
public:
    bool HandleMessage(const ::SkipMovieMessage& message);
};
class GameModePartyPicker {
public:
    bool HandleMessage(const ::ClearPartyPickerMessage& message);
    bool HandleMessage(const ::ExitPartyPickerMessage& message);
    bool HandleMessage(const ::PanCameraLeftMessage& message);
    bool HandleMessage(const ::PanCameraRightMessage& message);
    bool HandleMessage(const ::SelectPartyMemberUnderCursorMessage& message);
    bool HandleMessage(const ::SubmitPartyChangesMessage& message);
    bool HandleMessage(const ::UnselectPartyMemberMessage& message);
};
class GameModePregame {
public:
    bool HandleMessage(const ::RefreshCreditEntriesMessage& message);
    bool HandleMessage(const ::ShowCreditsMessage& message);
};
class Journal {
public:
    bool HandleMessage(const ::AcceptChantersQuestMessage& message);
    bool HandleMessage(const ::ClearChanterBoardMessage& message);
    bool HandleMessage(const ::MarkAllCodexAsReadMessage& message);
    bool HandleMessage(const ::MarkCodexAsReadMessage& message);
    bool HandleMessage(const ::SetActiveQuestMessage& message);
};
class OnlineFeatures {
public:
    bool HandleMessage(const ::ReConnectMessage& message);
};
class PRCGUIShared {
public:
    bool HandleMessage(const ::BuyDownloadMessage& message);
    bool HandleMessage(const ::DisplayInformationDialogMessage& message);
    bool HandleMessage(const ::InstallContentMessage& message);
    bool HandleMessage(const ::OpenTechnicalHelpMessage& message);
    bool HandleMessage(const ::RefreshBalanceAndEntitlementsMessage& message);
    bool HandleMessage(const ::RetryDownloadOrInstallMessage& message);
    bool HandleMessage(const ::SetAddInSeenMessage& message);
    bool HandleMessage(const ::SetOfferSeenMessage& message);
    bool HandleMessage(const ::UpdateGameMessage& message);
};
class PartyTactics {
public:
    bool HandleMessage(const ::DirtyPresetMessage& message);
    bool HandleMessage(const ::LoadPresetMessage& message);
    bool HandleMessage(const ::RefreshTacticsDataMessage& message);
    bool HandleMessage(const ::SavePresetMessage& message);
    bool HandleMessage(const ::SetBehaviourMessage& message);
    bool HandleMessage(const ::ValidateActionMessage& message);
};
class SaveLoadProxy {
public:
    bool HandleMessage(const ::DeleteHeroMessage& message);
    bool HandleMessage(const ::DeleteSaveGameMessage& message);
    bool HandleMessage(const ::LoadExternalSaveMessage& message);
    bool HandleMessage(const ::LoadGameMessage& message);
    bool HandleMessage(const ::RefreshHeroesForImportMessage& message);
    bool HandleMessage(const ::RefreshHeroesMessage& message);
    bool HandleMessage(const ::ResumeGameMessage& message);
    bool HandleMessage(const ::SaveGameMessage& message);
    bool HandleMessage(const ::SaveKeyFrameMessage& message);
    bool HandleMessage(const ::SelectHeroMessage& message);
    bool HandleMessage(const ::SetSaveLoadModeMessage& message);
};
class Store {
public:
    bool HandleMessage(const ::BuyItemMessage& message);
    bool HandleMessage(const ::CloseStoreMessage& message);
    bool HandleMessage(const ::OpenStoreMessage& message);
    bool HandleMessage(const ::SellItemMessage& message);
};
class TutorialControl {
public:
    bool HandleMessage(const ::ConsumeTutorialMessage& message);
};
class WorldMap {
public:
    bool HandleMessage(const ::WorldMapClosedMessage& message);
    bool HandleMessage(const ::WorldMapPreTransitionMessage& message);
    bool HandleMessage(const ::WorldMapSwapMapsMessage& message);
};


namespace Messages {
namespace Private {
template<class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler() {}
    virtual bool Handle(void* receiver, void* message);
};
}
}

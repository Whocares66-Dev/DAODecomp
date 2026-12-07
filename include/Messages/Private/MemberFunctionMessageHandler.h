#pragma once
#include "NoWinClassMacros.h"
// The engine string from its real header.
#include "ECBase/ECString.h"
#pragma push_macro("HandleMessage")
#undef HandleMessage
#pragma push_macro("WIN32_LEAN_AND_MEAN")
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#pragma pop_macro("WIN32_LEAN_AND_MEAN")
// The engine names these members; <windows.h> maps them to its A/W functions.
#undef GetClassInfo
#undef RegisterClass

#pragma pop_macro("HandleMessage")
#include <Messages/Private/MessageHandler.h>
#include "Messages/MessageReceiver.h"
#include "Messages/GameMessage.h"
#include "MessageRegistry.h"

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
namespace GUI
{
class DialogBoxClosedMessage;
}
namespace GUI
{
class ForceInventoryRefreshMessage;
}
namespace GUI
{
class GUIMessage;
}
namespace GUI
{
class GoToCodexMessage;
}
namespace GUI
{
class GoToForgotPasswordMessage;
}
namespace GUI
{
class GoToForumsMessage;
}
namespace GUI
{
class GoToGuiWithFollowerMessage;
}
namespace GUI
{
class GoToItemMessage;
}
namespace GUI
{
class GoToJournalPRCTabMessage;
}
namespace GUI
{
class GoToLevelUpMessage;
}
namespace GUI
{
class GoToOnlineProfileMessage;
}
namespace GUI
{
class GoToQuestMessage;
}
namespace GUI
{
class GoToStoreMessage;
}
namespace GUI
{
class HideCharGenGUIMessage;
}
namespace GUI
{
class HideContainerGUIMessage;
}
namespace GUI
{
class HideInventoryGUIMessage;
}
namespace GUI
{
class HideJournalGUIMessage;
}
namespace GUI
{
class InvokeCallbackMessage;
}
namespace GUI
{
class SetCursorMessage;
}
namespace GUI
{
class ShowCharGenGUIMessage;
}
namespace GUI
{
class ShowContainerGUIMessage;
}
namespace GUI
{
class ShowDialogBoxMessage;
}
namespace GUI
{
class ShowInventoryGUIMessage;
}
namespace GUI
{
class ShowItemSplitDialogMessage;
}
namespace GUI
{
class ShowJournalGUIMessage;
}
namespace GUI
{
class StartDraggingMessage;
}
namespace GUI
{
class StopDraggingMessage;
}
namespace GUI
{
class TestSoundSetMessage;
}
namespace GUI
{
class UpdateFloatyLayerStageSizeMessage;
}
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
namespace Messages
{
class GameMessage;
}
namespace Messages
{
class Message;
}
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

class CCPlaceable;
class CClientExoApp;
class CClientOptions;
namespace GUI
{
class DragonAgeGUISystem;
}
namespace GUI
{
class GUISystem;
}
namespace GUI
{
class ScaleformManager;
}
class GameMode;
namespace GUI
{
class GUILogin;
}
class GameModePartyPicker;
class GameModeDialog;
class GameModeExplore;
class GameModePregame;
class GameModeGUI;
class GameModeMovie;
class GameModeDead;
class GameModeCutscene;
class GameModeCharGen;
class GameModeController;
class SaveLoadProxy;

// Receivers with a real header (include/<Class>.h) carry their own typed
// overloads; the ones below have none yet. Only the receiver overloads needed
// to name the proven specializations. RTTI uses the two-word member pointer
// representation, except ScaleformManager.
class ArmyControl;
class CCArea;
class CCCreature;
class CCItem;
class CCParty;
class ConversationData;
namespace Eclipse
{
class GroupedInputMappings;
}
namespace GUI
{
class GUICharGen;
}
namespace GUI
{
class GUILevelUp;
}
namespace GUI
{
class GUICommunityFeatures;
}
namespace GUI
{
class GUIInventory;
}
namespace GUI
{
class GUIStore;
}
namespace GUI
{
class GUIBookback;
}
namespace GUI
{
class GUIContentManager;
}
namespace GUI
{
class GUICrafting;
}
namespace GUI
{
class GUIDebugOptions;
}
namespace GUI
{
class GUIFadeToBlackLoading;
}
namespace GUI
{
class GUIItemExamine;
}
namespace GUI
{
class GUIPopupLayer;
}
namespace GUI
{
class GUIPurchaseConfirm;
}
namespace GUI
{
class GUIScreenshots;
}
namespace GUI
{
class GUICharGenBase;
}
namespace GUI
{
class GUIPaperdoll;
}
class Journal;
class OnlineFeatures;
class PRCGUIShared;
class PartyTactics;
class Store;
class TutorialControl;
class WorldMap;

namespace Messages
{
namespace Private
{
template <class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType &)>
class MemberFunctionMessageHandler : public MessageHandler
{
  public:
    MemberFunctionMessageHandler()
    {
    }
    // The member is named where the handler is registered, not by the constructor: a constructor that refers to
    // the receiver's function would be emitted (with the vftable) as soon as that function is.
    explicit MemberFunctionMessageHandler(bool (Receiver::*function)(const MessageType &)) : fn(function)
    {
    }
    virtual ~MemberFunctionMessageHandler()
    {
    }
    virtual bool Handle(MessageReceiver *receiver, const Message *message);

    // Only the units not yet moved to real HandleMessage overloads still name another member here.
    void SetHandlerFn(bool (Receiver::*other)(const MessageType &))
    {
        fn = other;
    }
    template <class Fn> void SetHandlerFn(Fn other)
    {
        *reinterpret_cast<Fn *>(&fn) = other;
    }

  private:
    bool (Receiver::*fn)(const MessageType &);
};

// The registry passes the receiver as its MessageReceiver: the handler converts it to the receiver class and calls
// the member stored at registration. One body per offset of that base and per member-pointer representation (the
// linker folds the rest): 0x0060C480 (offset 0), 0x004785A0 (offset 8), 0x00511350 (ScaleformManager).
template <class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType &)>
bool MemberFunctionMessageHandler<Receiver, MessageType, Handler>::Handle(MessageReceiver *receiver, const Message *message)
{
    Receiver *object = static_cast<Receiver *>(receiver);
    return (object->*fn)(*static_cast<const MessageType *>(message));
}
} // namespace Private
} // namespace Messages

// Links a message class's ClassInfo to its base's: the game-side base goes through its own guarded link to Message,
// a message derived from Message directly links straight to it.
template <class MessageType> inline void LinkClassInfoToBase(Messages::GameMessage *)
{
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard |= 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageType::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
}

// the game-side base itself: its guard is the one taken by the caller
template <> inline void LinkClassInfoToBase<Messages::GameMessage>(Messages::GameMessage *)
{
    Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
}

template <class MessageType> inline void LinkClassInfoToBase(Messages::Message *)
{
    MessageType::s_classInfo.parent = &Messages::Message::s_classInfo;
}

// The guarded link of a message class's ClassInfo to its base's; the root Message has none.
template <class MessageType> inline void LinkMessageClassInfo()
{
    if ((MessageType::GetType::s_guard & 1) == 0)
    {
        MessageType::GetType::s_guard |= 1;
        LinkClassInfoToBase<MessageType>(static_cast<MessageType *>(0));
    }
}

template <> inline void LinkMessageClassInfo<Messages::Message>()
{
}

template <class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType &)>
void MessageRegistry::RegisterHandler()
{
    typedef Messages::Private::MemberFunctionMessageHandler<Receiver, MessageType, Handler> HandlerType;
    HandlerType *h = new HandlerType(Handler);
    LinkMessageClassInfo<MessageType>();
    Register(reinterpret_cast<Receiver *>(this)->StaticClassInfo(), &MessageType::s_classInfo, h);
}

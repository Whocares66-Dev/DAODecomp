// The original translation unit of the object 0x00775F50..0x00795930 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "OpenConsoleMessage.h"
#include "ECBase/ECString.h"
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
#include "Messages/GFxValueDataStream.h"
#include <istream>
#include "IdMap.h"
#include "Messages/InputStringDataStream.h"
#include "StringMap.h"
#include "Messages/PostedMessage.h"
#include "SmartData/TokenManager.h"
#include "SmartData/IAttribute.h"
#include <deque>

Messages::ClassInfo OpenConsoleMessage::s_classInfo = {-1, 0};

unsigned int OpenConsoleMessage::GetType::s_guard;

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);

template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// From src/Messaging/0x00775F50_OpenConsoleMessage_GetType.cpp
// FUNCTION: 0x00775F50
void *OpenConsoleMessage::GetType()
{
    if ((OpenConsoleMessage::GetType::s_guard & 1) == 0)
    {
        OpenConsoleMessage::GetType::s_guard = OpenConsoleMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775F90_OpenConsoleMessage_InitType.cpp
// FUNCTION: 0x00775F90
void OpenConsoleMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00780040_OpenConsoleMessage_Clone.cpp
// FUNCTION: 0x00780040
void *OpenConsoleMessage::Clone()
{
    return new OpenConsoleMessage(*this);
}

// From src/Messaging/0x007800B0_OpenConsoleMessage_GetName.cpp
// FUNCTION: 0x007800B0
void *OpenConsoleMessage::GetName()
{
    static ECBase::ECString s_name(L"OpenConsoleMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void OpenConsoleMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void OpenConsoleMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void OpenConsoleMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void OpenConsoleMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void OpenConsoleMessage::vf20(int, int, int, int)
{
}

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

// Emitted by Messages::RegisterFactories (0x0078D1A0).
// FUNCTION: 0x00780120 MessageFactoryRegistry::RegisterText<PerformAbilityMessage>
// FUNCTION: 0x007801E0 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityMessage>
// FUNCTION: 0x007802A0 MessageFactoryRegistry::RegisterText<GiftItemMessage>
// FUNCTION: 0x00780360 Messages::BindingTextRegistry::RegisterBindingText<GiftItemMessage>
// FUNCTION: 0x00780420 MessageFactoryRegistry::RegisterText<RequestTargetMessage>
// FUNCTION: 0x007804E0 Messages::BindingTextRegistry::RegisterBindingText<RequestTargetMessage>
// FUNCTION: 0x007805A0 MessageFactoryRegistry::RegisterText<SkipDialogMessage>
// FUNCTION: 0x00780660 Messages::BindingTextRegistry::RegisterBindingText<SkipDialogMessage>
// FUNCTION: 0x00780720 MessageFactoryRegistry::RegisterText<SelectResponseMessage>
// FUNCTION: 0x007807E0 Messages::BindingTextRegistry::RegisterBindingText<SelectResponseMessage>
// FUNCTION: 0x007808A0 MessageFactoryRegistry::RegisterText<SelectCharacterMessage>
// FUNCTION: 0x00780960 Messages::BindingTextRegistry::RegisterBindingText<SelectCharacterMessage>
// FUNCTION: 0x00780A20 MessageFactoryRegistry::RegisterText<SelectNextCharacterMessage>
// FUNCTION: 0x00780AE0 Messages::BindingTextRegistry::RegisterBindingText<SelectNextCharacterMessage>
// FUNCTION: 0x00780BA0 MessageFactoryRegistry::RegisterText<SelectPreviousCharacterMessage>
// FUNCTION: 0x00780C60 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousCharacterMessage>
// FUNCTION: 0x00780D20 MessageFactoryRegistry::RegisterText<SelectPartyMemberIndexMessage>
// FUNCTION: 0x00780DE0 Messages::BindingTextRegistry::RegisterBindingText<SelectPartyMemberIndexMessage>
// FUNCTION: 0x00780EA0 MessageFactoryRegistry::RegisterText<ToggleFullPartySelectMessage>
// FUNCTION: 0x00780F60 Messages::BindingTextRegistry::RegisterBindingText<ToggleFullPartySelectMessage>
// FUNCTION: 0x00781020 MessageFactoryRegistry::RegisterText<ToggleHoldPartyMessage>
// FUNCTION: 0x007810E0 Messages::BindingTextRegistry::RegisterBindingText<ToggleHoldPartyMessage>
// FUNCTION: 0x007811A0 MessageFactoryRegistry::RegisterText<SelectPartyMemberUnderCursorMessage>
// FUNCTION: 0x00781260 Messages::BindingTextRegistry::RegisterBindingText<SelectPartyMemberUnderCursorMessage>
// FUNCTION: 0x00781320 MessageFactoryRegistry::RegisterText<SelectHostileUnderCursorMessage>
// FUNCTION: 0x007813E0 Messages::BindingTextRegistry::RegisterBindingText<SelectHostileUnderCursorMessage>
// FUNCTION: 0x007814A0 MessageFactoryRegistry::RegisterText<ShowPartyPickerMessage>
// FUNCTION: 0x00781560 Messages::BindingTextRegistry::RegisterBindingText<ShowPartyPickerMessage>
// FUNCTION: 0x00781620 MessageFactoryRegistry::RegisterText<CenterOnMainPartyMemberMessage>
// FUNCTION: 0x007816E0 Messages::BindingTextRegistry::RegisterBindingText<CenterOnMainPartyMemberMessage>
// FUNCTION: 0x007817A0 MessageFactoryRegistry::RegisterText<CenterOnObjectUnderCursorMessage>
// FUNCTION: 0x00781860 Messages::BindingTextRegistry::RegisterBindingText<CenterOnObjectUnderCursorMessage>
// FUNCTION: 0x00781920 MessageFactoryRegistry::RegisterText<CenterOnObjectMessage>
// FUNCTION: 0x007819E0 Messages::BindingTextRegistry::RegisterBindingText<CenterOnObjectMessage>
// FUNCTION: 0x00781AA0 MessageFactoryRegistry::RegisterText<SetGameModeMessage>
// FUNCTION: 0x00781B60 Messages::BindingTextRegistry::RegisterBindingText<SetGameModeMessage>
// FUNCTION: 0x00781C20 MessageFactoryRegistry::RegisterText<AcceptChantersQuestMessage>
// FUNCTION: 0x00781CE0 Messages::BindingTextRegistry::RegisterBindingText<AcceptChantersQuestMessage>
// FUNCTION: 0x00781DA0 MessageFactoryRegistry::RegisterText<ClearChanterBoardMessage>
// FUNCTION: 0x00781E60 Messages::BindingTextRegistry::RegisterBindingText<ClearChanterBoardMessage>
// FUNCTION: 0x00781F20 MessageFactoryRegistry::RegisterText<ApplyPartyPickerChangesMessage>
// FUNCTION: 0x00781FE0 Messages::BindingTextRegistry::RegisterBindingText<ApplyPartyPickerChangesMessage>
// FUNCTION: 0x007820A0 Messages::BindingTextRegistry::RegisterBindingText<WorldMapClosedMessage>
// FUNCTION: 0x00782160 Messages::BindingTextRegistry::RegisterBindingText<WorldMapPreTransitionMessage>
// FUNCTION: 0x00782220 Messages::BindingTextRegistry::RegisterBindingText<WorldMapSwapMapsMessage>
// FUNCTION: 0x007822E0 MessageFactoryRegistry::RegisterText<MakeDonationMessage>
// FUNCTION: 0x007823A0 Messages::BindingTextRegistry::RegisterBindingText<MakeDonationMessage>
// FUNCTION: 0x00782460 MessageFactoryRegistry::RegisterText<MarkCodexAsReadMessage>
// FUNCTION: 0x00782520 Messages::BindingTextRegistry::RegisterBindingText<MarkCodexAsReadMessage>
// FUNCTION: 0x007825E0 MessageFactoryRegistry::RegisterText<MarkAllCodexAsReadMessage>
// FUNCTION: 0x007826A0 Messages::BindingTextRegistry::RegisterBindingText<MarkAllCodexAsReadMessage>
// FUNCTION: 0x00782760 MessageFactoryRegistry::RegisterText<PerformDefaultActionOnTargetMessage>
// FUNCTION: 0x00782820 Messages::BindingTextRegistry::RegisterBindingText<PerformDefaultActionOnTargetMessage>
// FUNCTION: 0x007828E0 MessageFactoryRegistry::RegisterText<PerformSecondaryActionOnTargetMessage>
// FUNCTION: 0x007829A0 Messages::BindingTextRegistry::RegisterBindingText<PerformSecondaryActionOnTargetMessage>
// FUNCTION: 0x00782A60 MessageFactoryRegistry::RegisterText<PreMoveCharacterToLocationMessage>
// FUNCTION: 0x00782B20 Messages::BindingTextRegistry::RegisterBindingText<PreMoveCharacterToLocationMessage>
// FUNCTION: 0x00782BE0 MessageFactoryRegistry::RegisterText<MoveCharacterToLocationMessage>
// FUNCTION: 0x00782CA0 Messages::BindingTextRegistry::RegisterBindingText<MoveCharacterToLocationMessage>
// FUNCTION: 0x00782D60 MessageFactoryRegistry::RegisterText<ToggleRunWalkMessage>
// FUNCTION: 0x00782E20 Messages::BindingTextRegistry::RegisterBindingText<ToggleRunWalkMessage>
// FUNCTION: 0x00782EE0 MessageFactoryRegistry::RegisterText<ToggleTacticalCameraMessage>
// FUNCTION: 0x00782FA0 Messages::BindingTextRegistry::RegisterBindingText<ToggleTacticalCameraMessage>
// FUNCTION: 0x00783060 MessageFactoryRegistry::RegisterText<FocusCameraOnObject>
// FUNCTION: 0x00783120 Messages::BindingTextRegistry::RegisterBindingText<FocusCameraOnObject>
// FUNCTION: 0x007831E0 MessageFactoryRegistry::RegisterText<CursorMovedMessage>
// FUNCTION: 0x007832A0 Messages::BindingTextRegistry::RegisterBindingText<CursorMovedMessage>
// FUNCTION: 0x00783360 MessageFactoryRegistry::RegisterText<GUICursorLeftButtonDownMessage>
// FUNCTION: 0x00783420 Messages::BindingTextRegistry::RegisterBindingText<GUICursorLeftButtonDownMessage>
// FUNCTION: 0x007834E0 MessageFactoryRegistry::RegisterText<GUICursorLeftButtonUpMessage>
// FUNCTION: 0x007835A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorLeftButtonUpMessage>
// FUNCTION: 0x00783660 MessageFactoryRegistry::RegisterText<GUICursorLeftButtonDblClickMessage>
// FUNCTION: 0x00783720 Messages::BindingTextRegistry::RegisterBindingText<GUICursorLeftButtonDblClickMessage>
// FUNCTION: 0x007837E0 MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonDownMessage>
// FUNCTION: 0x007838A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMiddleButtonDownMessage>
// FUNCTION: 0x00783960 MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonUpMessage>
// FUNCTION: 0x00783A20 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMiddleButtonUpMessage>
// FUNCTION: 0x00783AE0 MessageFactoryRegistry::RegisterText<GUICursorMiddleButtonDblClickMessage>
// FUNCTION: 0x00783BA0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMiddleButtonDblClickMessage>
// FUNCTION: 0x00783C60 MessageFactoryRegistry::RegisterText<GUICursorRightButtonDownMessage>
// FUNCTION: 0x00783D20 Messages::BindingTextRegistry::RegisterBindingText<GUICursorRightButtonDownMessage>
// FUNCTION: 0x00783DE0 MessageFactoryRegistry::RegisterText<GUICursorRightButtonUpMessage>
// FUNCTION: 0x00783EA0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorRightButtonUpMessage>
// FUNCTION: 0x00783F60 MessageFactoryRegistry::RegisterText<GUICursorRightButtonDblClickMessage>
// FUNCTION: 0x00784020 Messages::BindingTextRegistry::RegisterBindingText<GUICursorRightButtonDblClickMessage>
// FUNCTION: 0x007840E0 MessageFactoryRegistry::RegisterText<GUICursorMovedMessage>
// FUNCTION: 0x007841A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorMovedMessage>
// FUNCTION: 0x00784260 MessageFactoryRegistry::RegisterText<GUICursorScrollUpMessage>
// FUNCTION: 0x00784320 Messages::BindingTextRegistry::RegisterBindingText<GUICursorScrollUpMessage>
// FUNCTION: 0x007843E0 MessageFactoryRegistry::RegisterText<GUICursorScrollDownMessage>
// FUNCTION: 0x007844A0 Messages::BindingTextRegistry::RegisterBindingText<GUICursorScrollDownMessage>
// FUNCTION: 0x00784560 MessageFactoryRegistry::RegisterText<ActivateLinearTargetModeMessage>
// FUNCTION: 0x00784620 Messages::BindingTextRegistry::RegisterBindingText<ActivateLinearTargetModeMessage>
// FUNCTION: 0x007846E0 MessageFactoryRegistry::RegisterText<ActivateAnalogTargetModeMessage>
// FUNCTION: 0x007847A0 Messages::BindingTextRegistry::RegisterBindingText<ActivateAnalogTargetModeMessage>
// FUNCTION: 0x00784860 MessageFactoryRegistry::RegisterText<SelectNextHostileTargetMessage>
// FUNCTION: 0x00784920 Messages::BindingTextRegistry::RegisterBindingText<SelectNextHostileTargetMessage>
// FUNCTION: 0x007849E0 MessageFactoryRegistry::RegisterText<SelectPreviousHostileTargetMessage>
// FUNCTION: 0x00784AA0 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousHostileTargetMessage>
// FUNCTION: 0x00784B60 MessageFactoryRegistry::RegisterText<SelectNextUsableObjectMessage>
// FUNCTION: 0x00784C20 Messages::BindingTextRegistry::RegisterBindingText<SelectNextUsableObjectMessage>
// FUNCTION: 0x00784CE0 MessageFactoryRegistry::RegisterText<SelectPreviousUsableObjectMessage>
// FUNCTION: 0x00784DA0 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousUsableObjectMessage>
// FUNCTION: 0x00784E60 MessageFactoryRegistry::RegisterText<SelectNextCreatureTargetMessage>
// FUNCTION: 0x00784F20 Messages::BindingTextRegistry::RegisterBindingText<SelectNextCreatureTargetMessage>
// FUNCTION: 0x00784FE0 MessageFactoryRegistry::RegisterText<SelectPreviousCreatureTargetMessage>
// FUNCTION: 0x007850A0 Messages::BindingTextRegistry::RegisterBindingText<SelectPreviousCreatureTargetMessage>
// FUNCTION: 0x00785160 MessageFactoryRegistry::RegisterText<IsValidTargetMessage>
// FUNCTION: 0x00785220 Messages::BindingTextRegistry::RegisterBindingText<IsValidTargetMessage>
// FUNCTION: 0x007852E0 MessageFactoryRegistry::RegisterText<SetFullScreenGUIMessage>
// FUNCTION: 0x007853A0 Messages::BindingTextRegistry::RegisterBindingText<SetFullScreenGUIMessage>
// FUNCTION: 0x00785460 MessageFactoryRegistry::RegisterText<ToggleFullScreenGUIMessage>
// FUNCTION: 0x00785520 Messages::BindingTextRegistry::RegisterBindingText<ToggleFullScreenGUIMessage>
// FUNCTION: 0x007855E0 MessageFactoryRegistry::RegisterText<DisplayLastFullScreenGUIMessage>
// FUNCTION: 0x007856A0 Messages::BindingTextRegistry::RegisterBindingText<DisplayLastFullScreenGUIMessage>
// FUNCTION: 0x00785760 MessageFactoryRegistry::RegisterText<HideFullScreenGUIMessage>
// FUNCTION: 0x00785820 Messages::BindingTextRegistry::RegisterBindingText<HideFullScreenGUIMessage>
// FUNCTION: 0x007858E0 MessageFactoryRegistry::RegisterText<ToggleMainInterfaceMessage>
// FUNCTION: 0x007859A0 Messages::BindingTextRegistry::RegisterBindingText<ToggleMainInterfaceMessage>
// FUNCTION: 0x00785A60 MessageFactoryRegistry::RegisterText<HideGUIScreenMessage>
// FUNCTION: 0x00785B20 Messages::BindingTextRegistry::RegisterBindingText<HideGUIScreenMessage>
// FUNCTION: 0x00785BE0 MessageFactoryRegistry::RegisterText<PushGUIScreenMessage>
// FUNCTION: 0x00785CA0 Messages::BindingTextRegistry::RegisterBindingText<PushGUIScreenMessage>
// FUNCTION: 0x00785D60 MessageFactoryRegistry::RegisterText<PopGUIScreenMessage>
// FUNCTION: 0x00785E20 Messages::BindingTextRegistry::RegisterBindingText<PopGUIScreenMessage>
// FUNCTION: 0x00785EE0 MessageFactoryRegistry::RegisterText<ConsumeTutorialMessage>
// FUNCTION: 0x00785FA0 Messages::BindingTextRegistry::RegisterBindingText<ConsumeTutorialMessage>
// FUNCTION: 0x00786060 MessageFactoryRegistry::RegisterText<CycleFullScreenGUILeftMessage>
// FUNCTION: 0x00786120 Messages::BindingTextRegistry::RegisterBindingText<CycleFullScreenGUILeftMessage>
// FUNCTION: 0x007861E0 MessageFactoryRegistry::RegisterText<CycleFullScreenGUIRightMessage>
// FUNCTION: 0x007862A0 Messages::BindingTextRegistry::RegisterBindingText<CycleFullScreenGUIRightMessage>
// FUNCTION: 0x00786360 MessageFactoryRegistry::RegisterText<SetSaveLoadModeMessage>
// FUNCTION: 0x00786420 Messages::BindingTextRegistry::RegisterBindingText<SetSaveLoadModeMessage>
// FUNCTION: 0x007864E0 MessageFactoryRegistry::RegisterText<SaveGameMessage>
// FUNCTION: 0x007865A0 Messages::BindingTextRegistry::RegisterBindingText<SaveGameMessage>
// FUNCTION: 0x00786660 MessageFactoryRegistry::RegisterText<LoadGameMessage>
// FUNCTION: 0x00786720 Messages::BindingTextRegistry::RegisterBindingText<LoadGameMessage>
// FUNCTION: 0x007867E0 MessageFactoryRegistry::RegisterText<ResumeGameMessage>
// FUNCTION: 0x007868A0 Messages::BindingTextRegistry::RegisterBindingText<ResumeGameMessage>
// FUNCTION: 0x00786960 MessageFactoryRegistry::RegisterText<LoadExternalSaveMessage>
// FUNCTION: 0x00786A20 Messages::BindingTextRegistry::RegisterBindingText<LoadExternalSaveMessage>
// FUNCTION: 0x00786AE0 MessageFactoryRegistry::RegisterText<DeleteSaveGameMessage>
// FUNCTION: 0x00786BA0 Messages::BindingTextRegistry::RegisterBindingText<DeleteSaveGameMessage>
// FUNCTION: 0x00786C60 MessageFactoryRegistry::RegisterText<SaveKeyFrameMessage>
// FUNCTION: 0x00786D20 Messages::BindingTextRegistry::RegisterBindingText<SaveKeyFrameMessage>
// FUNCTION: 0x00786DE0 MessageFactoryRegistry::RegisterText<RefreshHeroesMessage>
// FUNCTION: 0x00786EA0 Messages::BindingTextRegistry::RegisterBindingText<RefreshHeroesMessage>
// FUNCTION: 0x00786F60 MessageFactoryRegistry::RegisterText<RefreshHeroesForImportMessage>
// FUNCTION: 0x00787020 Messages::BindingTextRegistry::RegisterBindingText<RefreshHeroesForImportMessage>
// FUNCTION: 0x007870E0 MessageFactoryRegistry::RegisterText<SelectHeroMessage>
// FUNCTION: 0x007871A0 Messages::BindingTextRegistry::RegisterBindingText<SelectHeroMessage>
// FUNCTION: 0x00787260 MessageFactoryRegistry::RegisterText<DeleteHeroMessage>
// FUNCTION: 0x00787320 Messages::BindingTextRegistry::RegisterBindingText<DeleteHeroMessage>
// FUNCTION: 0x007873E0 MessageFactoryRegistry::RegisterText<UpdateHeroAppearanceMessage>
// FUNCTION: 0x007874A0 Messages::BindingTextRegistry::RegisterBindingText<UpdateHeroAppearanceMessage>
// FUNCTION: 0x00787560 MessageFactoryRegistry::RegisterText<ImportHeroMessage>
// FUNCTION: 0x00787620 Messages::BindingTextRegistry::RegisterBindingText<ImportHeroMessage>
// FUNCTION: 0x007876E0 Messages::BindingTextRegistry::RegisterBindingText<CharGenUpdateBeardMessage>
// FUNCTION: 0x007877A0 MessageFactoryRegistry::RegisterText<UsePlotActionMessage>
// FUNCTION: 0x00787860 Messages::BindingTextRegistry::RegisterBindingText<UsePlotActionMessage>
// FUNCTION: 0x00787920 MessageFactoryRegistry::RegisterText<CameraZoomInMessage>
// FUNCTION: 0x007879E0 Messages::BindingTextRegistry::RegisterBindingText<CameraZoomInMessage>
// FUNCTION: 0x00787AA0 MessageFactoryRegistry::RegisterText<CameraZoomOutMessage>
// FUNCTION: 0x00787B60 Messages::BindingTextRegistry::RegisterBindingText<CameraZoomOutMessage>
// FUNCTION: 0x00787C20 MessageFactoryRegistry::RegisterText<PerformAbilityOnTargetUnderCursorMessage>
// FUNCTION: 0x00787CE0 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityOnTargetUnderCursorMessage>
// FUNCTION: 0x00787DA0 MessageFactoryRegistry::RegisterText<CancelAbilityTargetingMessage>
// FUNCTION: 0x00787E60 Messages::BindingTextRegistry::RegisterBindingText<CancelAbilityTargetingMessage>
// FUNCTION: 0x00787F20 MessageFactoryRegistry::RegisterText<PerformAbilityOnSelectedTargetMessage>
// FUNCTION: 0x00787FE0 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityOnSelectedTargetMessage>
// FUNCTION: 0x007880A0 MessageFactoryRegistry::RegisterText<PerformAbilityOnPlayerMessage>
// FUNCTION: 0x00788160 Messages::BindingTextRegistry::RegisterBindingText<PerformAbilityOnPlayerMessage>
// FUNCTION: 0x00788220 MessageFactoryRegistry::RegisterText<PerformPrimaryActionOnTargetUnderCursorMessage>
// FUNCTION: 0x007882E0 Messages::BindingTextRegistry::RegisterBindingText<PerformPrimaryActionOnTargetUnderCursorMessage>
// FUNCTION: 0x007883A0 MessageFactoryRegistry::RegisterText<PerformSecondaryActionOnTargetUnderCursorMessage>
// FUNCTION: 0x00788460 Messages::BindingTextRegistry::RegisterBindingText<PerformSecondaryActionOnTargetUnderCursorMessage>
// FUNCTION: 0x00788520 MessageFactoryRegistry::RegisterText<DisplayContextMenuMessage>
// FUNCTION: 0x007885E0 Messages::BindingTextRegistry::RegisterBindingText<DisplayContextMenuMessage>
// FUNCTION: 0x007886A0 MessageFactoryRegistry::RegisterText<HideContextMenuMessage>
// FUNCTION: 0x00788760 Messages::BindingTextRegistry::RegisterBindingText<HideContextMenuMessage>
// FUNCTION: 0x00788820 MessageFactoryRegistry::RegisterText<PerformUseObjectMessage>
// FUNCTION: 0x007888E0 Messages::BindingTextRegistry::RegisterBindingText<PerformUseObjectMessage>
// FUNCTION: 0x007889A0 MessageFactoryRegistry::RegisterText<InventoryClosedMessage>
// FUNCTION: 0x00788A60 Messages::BindingTextRegistry::RegisterBindingText<InventoryClosedMessage>
// FUNCTION: 0x00788B20 MessageFactoryRegistry::RegisterText<PauseMessage>
// FUNCTION: 0x00788BE0 Messages::BindingTextRegistry::RegisterBindingText<PauseMessage>
// FUNCTION: 0x00788CA0 MessageFactoryRegistry::RegisterText<UnpauseMessage>
// FUNCTION: 0x00788D60 Messages::BindingTextRegistry::RegisterBindingText<UnpauseMessage>
// FUNCTION: 0x00788E20 MessageFactoryRegistry::RegisterText<UserTogglePauseMessage>
// FUNCTION: 0x00788EE0 Messages::BindingTextRegistry::RegisterBindingText<UserTogglePauseMessage>
// FUNCTION: 0x00788FA0 MessageFactoryRegistry::RegisterText<RefreshCreditEntriesMessage>
// FUNCTION: 0x00789060 Messages::BindingTextRegistry::RegisterBindingText<RefreshCreditEntriesMessage>
// FUNCTION: 0x00789120 MessageFactoryRegistry::RegisterText<ShowCreditsMessage>
// FUNCTION: 0x007891E0 Messages::BindingTextRegistry::RegisterBindingText<ShowCreditsMessage>
// FUNCTION: 0x007892A0 MessageFactoryRegistry::RegisterText<AcquireItemMessage>
// FUNCTION: 0x00789360 Messages::BindingTextRegistry::RegisterBindingText<AcquireItemMessage>
// FUNCTION: 0x00789420 MessageFactoryRegistry::RegisterText<AcquireAllItemsMessage>
// FUNCTION: 0x007894E0 Messages::BindingTextRegistry::RegisterBindingText<AcquireAllItemsMessage>
// FUNCTION: 0x007895A0 MessageFactoryRegistry::RegisterText<DropItemMessage>
// FUNCTION: 0x00789660 Messages::BindingTextRegistry::RegisterBindingText<DropItemMessage>
// FUNCTION: 0x00789720 MessageFactoryRegistry::RegisterText<EquipItemMessage>
// FUNCTION: 0x007897E0 Messages::BindingTextRegistry::RegisterBindingText<EquipItemMessage>
// FUNCTION: 0x007898A0 MessageFactoryRegistry::RegisterText<UnequipItemMessage>
// FUNCTION: 0x00789960 Messages::BindingTextRegistry::RegisterBindingText<UnequipItemMessage>
// FUNCTION: 0x00789A20 MessageFactoryRegistry::RegisterText<SwitchWeaponSetMessage>
// FUNCTION: 0x00789AE0 Messages::BindingTextRegistry::RegisterBindingText<SwitchWeaponSetMessage>
// FUNCTION: 0x00789BA0 MessageFactoryRegistry::RegisterText<SwitchWeaponSetNowMessage>
// FUNCTION: 0x00789C60 Messages::BindingTextRegistry::RegisterBindingText<SwitchWeaponSetNowMessage>
// FUNCTION: 0x00789D20 MessageFactoryRegistry::RegisterText<DisplayFloatyMessage>
// FUNCTION: 0x00789DE0 Messages::BindingTextRegistry::RegisterBindingText<DisplayFloatyMessage>
// FUNCTION: 0x00789EA0 MessageFactoryRegistry::RegisterText<ShowFloatyMessage>
// FUNCTION: 0x00789F60 Messages::BindingTextRegistry::RegisterBindingText<ShowFloatyMessage>
// FUNCTION: 0x0078A020 MessageFactoryRegistry::RegisterText<HideFloatyMessage>
// FUNCTION: 0x0078A0E0 Messages::BindingTextRegistry::RegisterBindingText<HideFloatyMessage>
// FUNCTION: 0x0078A1A0 MessageFactoryRegistry::RegisterText<ShowAllFloatiesMessage>
// FUNCTION: 0x0078A260 Messages::BindingTextRegistry::RegisterBindingText<ShowAllFloatiesMessage>
// FUNCTION: 0x0078A320 MessageFactoryRegistry::RegisterText<HideAllFloatiesMessage>
// FUNCTION: 0x0078A3E0 Messages::BindingTextRegistry::RegisterBindingText<HideAllFloatiesMessage>
// FUNCTION: 0x0078A4A0 MessageFactoryRegistry::RegisterText<SkipCutsceneMessage>
// FUNCTION: 0x0078A560 Messages::BindingTextRegistry::RegisterBindingText<SkipCutsceneMessage>
// FUNCTION: 0x0078A620 MessageFactoryRegistry::RegisterText<SkipMovieMessage>
// FUNCTION: 0x0078A6E0 Messages::BindingTextRegistry::RegisterBindingText<SkipMovieMessage>
// FUNCTION: 0x0078A7A0 MessageFactoryRegistry::RegisterText<RimLoadedMessage>
// FUNCTION: 0x0078A860 Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>
// FUNCTION: 0x0078A920 MessageFactoryRegistry::RegisterText<RimUnloadedMessage>
// FUNCTION: 0x0078A9E0 Messages::BindingTextRegistry::RegisterBindingText<RimUnloadedMessage>
// FUNCTION: 0x0078AAA0 MessageFactoryRegistry::RegisterText<ShutDownToStartMenuMessage>
// FUNCTION: 0x0078AB60 Messages::BindingTextRegistry::RegisterBindingText<ShutDownToStartMenuMessage>
// FUNCTION: 0x0078AC20 MessageFactoryRegistry::RegisterText<LeftThumbstickMessage>
// FUNCTION: 0x0078ACE0 Messages::BindingTextRegistry::RegisterBindingText<LeftThumbstickMessage>
// FUNCTION: 0x0078ADA0 MessageFactoryRegistry::RegisterText<RightThumbstickMessage>
// FUNCTION: 0x0078AE60 Messages::BindingTextRegistry::RegisterBindingText<RightThumbstickMessage>
// FUNCTION: 0x0078AF20 MessageFactoryRegistry::RegisterText<TeleportPlayerMessage>
// FUNCTION: 0x0078AFE0 Messages::BindingTextRegistry::RegisterBindingText<TeleportPlayerMessage>
// FUNCTION: 0x0078B0A0 MessageFactoryRegistry::RegisterText<DeathResurrectPartyMessage>
// FUNCTION: 0x0078B160 Messages::BindingTextRegistry::RegisterBindingText<DeathResurrectPartyMessage>
// FUNCTION: 0x0078B220 MessageFactoryRegistry::RegisterText<ExitToStartMenuMessage>
// FUNCTION: 0x0078B2E0 Messages::BindingTextRegistry::RegisterBindingText<ExitToStartMenuMessage>
// FUNCTION: 0x0078B3A0 MessageFactoryRegistry::RegisterText<CharGenGoBackMessage>
// FUNCTION: 0x0078B460 Messages::BindingTextRegistry::RegisterBindingText<CharGenGoBackMessage>
// FUNCTION: 0x0078B520 MessageFactoryRegistry::RegisterText<SetClientOptionMessage>
// FUNCTION: 0x0078B5E0 Messages::BindingTextRegistry::RegisterBindingText<SetClientOptionMessage>
// FUNCTION: 0x0078B6A0 MessageFactoryRegistry::RegisterText<CommitOptionsMessage>
// FUNCTION: 0x0078B760 Messages::BindingTextRegistry::RegisterBindingText<CommitOptionsMessage>
// FUNCTION: 0x0078B820 MessageFactoryRegistry::RegisterText<RestoreDefaultsMessage>
// FUNCTION: 0x0078B8E0 Messages::BindingTextRegistry::RegisterBindingText<RestoreDefaultsMessage>
// FUNCTION: 0x0078B9A0 MessageFactoryRegistry::RegisterText<NextPageMessage>
// FUNCTION: 0x0078BA60 Messages::BindingTextRegistry::RegisterBindingText<NextPageMessage>
// FUNCTION: 0x0078BB20 MessageFactoryRegistry::RegisterText<PrevPageMessage>
// FUNCTION: 0x0078BBE0 Messages::BindingTextRegistry::RegisterBindingText<PrevPageMessage>
// FUNCTION: 0x0078BCA0 MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>
// FUNCTION: 0x0078BD60 Messages::BindingTextRegistry::RegisterBindingText<TakeScreenshotMessage>
// FUNCTION: 0x0078BE20 MessageFactoryRegistry::RegisterText<EnableObjectGlowMessage>
// FUNCTION: 0x0078BEE0 Messages::BindingTextRegistry::RegisterBindingText<EnableObjectGlowMessage>
// FUNCTION: 0x0078BFA0 MessageFactoryRegistry::RegisterText<DisableObjectGlowMessage>
// FUNCTION: 0x0078C060 Messages::BindingTextRegistry::RegisterBindingText<DisableObjectGlowMessage>
// FUNCTION: 0x0078C120 MessageFactoryRegistry::RegisterText<ShowAllGuiLabelsMessage>
// FUNCTION: 0x0078C1E0 Messages::BindingTextRegistry::RegisterBindingText<ShowAllGuiLabelsMessage>
// FUNCTION: 0x0078C2A0 MessageFactoryRegistry::RegisterText<RawInputMessage>
// FUNCTION: 0x0078C360 Messages::BindingTextRegistry::RegisterBindingText<RawInputMessage>
// FUNCTION: 0x0078C420 MessageFactoryRegistry::RegisterText<EnableKeyRemappingMessage>
// FUNCTION: 0x0078C4E0 Messages::BindingTextRegistry::RegisterBindingText<EnableKeyRemappingMessage>
// FUNCTION: 0x0078C5A0 MessageFactoryRegistry::RegisterText<DisableKeyRemappingMessage>
// FUNCTION: 0x0078C660 Messages::BindingTextRegistry::RegisterBindingText<DisableKeyRemappingMessage>
// FUNCTION: 0x0078C720 MessageFactoryRegistry::RegisterText<SubmitPartyChangesMessage>
// FUNCTION: 0x0078C7E0 Messages::BindingTextRegistry::RegisterBindingText<SubmitPartyChangesMessage>
// FUNCTION: 0x0078C8A0 MessageFactoryRegistry::RegisterText<ExitPartyPickerMessage>
// FUNCTION: 0x0078C960 Messages::BindingTextRegistry::RegisterBindingText<ExitPartyPickerMessage>
// FUNCTION: 0x0078CA20 MessageFactoryRegistry::RegisterText<UnselectPartyMemberMessage>
// FUNCTION: 0x0078CAE0 Messages::BindingTextRegistry::RegisterBindingText<UnselectPartyMemberMessage>
// FUNCTION: 0x0078CBA0 MessageFactoryRegistry::RegisterText<ClearPartyPickerMessage>
// FUNCTION: 0x0078CC60 Messages::BindingTextRegistry::RegisterBindingText<ClearPartyPickerMessage>
// FUNCTION: 0x0078CD20 MessageFactoryRegistry::RegisterText<HideAbilityHeaderMessage>
// FUNCTION: 0x0078CDE0 Messages::BindingTextRegistry::RegisterBindingText<HideAbilityHeaderMessage>
// FUNCTION: 0x0078CEA0 MessageFactoryRegistry::RegisterText<ShowAbilityHeaderMessage>
// FUNCTION: 0x0078CF60 Messages::BindingTextRegistry::RegisterBindingText<ShowAbilityHeaderMessage>
// FUNCTION: 0x0078D020 MessageFactoryRegistry::RegisterText<OpenConsoleMessage>
// FUNCTION: 0x0078D0E0 Messages::BindingTextRegistry::RegisterBindingText<OpenConsoleMessage>

// FUNCTION: 0x0078D1A0
void __cdecl Messages::RegisterFactories(){
    REG_INLINE(PerformAbilityMessage) REG_INLINE(GiftItemMessage) REG_INLINE(RequestTargetMessage) REG_INLINE(
        SkipDialogMessage) REG_INLINE(SelectResponseMessage) REG_INLINE(SelectCharacterMessage)
        REG_INLINE(SelectNextCharacterMessage) REG_INLINE(SelectPreviousCharacterMessage) REG_INLINE(
            SelectPartyMemberIndexMessage) REG_INLINE(ToggleFullPartySelectMessage) REG_INLINE(ToggleHoldPartyMessage)
            REG_INLINE(SelectPartyMemberUnderCursorMessage) REG_INLINE(SelectHostileUnderCursorMessage) REG_INLINE(
                ShowPartyPickerMessage) REG_INLINE(CenterOnMainPartyMemberMessage) REG_INLINE(CenterOnObjectUnderCursorMessage)
                REG_INLINE(CenterOnObjectMessage) REG_INLINE(SetGameModeMessage) REG_INLINE(AcceptChantersQuestMessage) REG_INLINE(
                    ClearChanterBoardMessage) REG_INLINE(ApplyPartyPickerChangesMessage) REG_INLINE(WorldMapClosedMessage)
                    REG_INLINE(WorldMapPreTransitionMessage) REG_INLINE(WorldMapSwapMapsMessage) REG_INLINE(
                        MakeDonationMessage) REG_INLINE(MarkCodexAsReadMessage) REG_INLINE(MarkAllCodexAsReadMessage)
                        REG_INLINE(PerformDefaultActionOnTargetMessage) REG_INLINE(PerformSecondaryActionOnTargetMessage) REG_INLINE(
                            PreMoveCharacterToLocationMessage) REG_INLINE(MoveCharacterToLocationMessage)
                            REG_INLINE(ToggleRunWalkMessage) REG_INLINE(ToggleTacticalCameraMessage) REG_INLINE(
                                FocusCameraOnObject) REG_INLINE(CursorMovedMessage) REG_INLINE(GUICursorLeftButtonDownMessage)
                                REG_INLINE(GUICursorLeftButtonUpMessage) REG_INLINE(GUICursorLeftButtonDblClickMessage) REG_INLINE(
                                    GUICursorMiddleButtonDownMessage) REG_INLINE(GUICursorMiddleButtonUpMessage)
                                    REG_INLINE(GUICursorMiddleButtonDblClickMessage) REG_INLINE(GUICursorRightButtonDownMessage) REG_INLINE(
                                        GUICursorRightButtonUpMessage) REG_INLINE(GUICursorRightButtonDblClickMessage) REG_INLINE(GUICursorMovedMessage) REG_INLINE(GUICursorScrollUpMessage) REG_INLINE(GUICursorScrollDownMessage) REG_INLINE(ActivateLinearTargetModeMessage) REG_INLINE(ActivateAnalogTargetModeMessage) REG_INLINE(SelectNextHostileTargetMessage) REG_INLINE(SelectPreviousHostileTargetMessage) REG_INLINE(SelectNextUsableObjectMessage) REG_CALL(SelectPreviousUsableObjectMessage) REG_CALL(SelectNextCreatureTargetMessage) REG_CALL(SelectPreviousCreatureTargetMessage) REG_CALL(IsValidTargetMessage) REG_CALL(SetFullScreenGUIMessage) REG_CALL(ToggleFullScreenGUIMessage) REG_CALL(DisplayLastFullScreenGUIMessage) REG_CALL(HideFullScreenGUIMessage) REG_CALL(ToggleMainInterfaceMessage) REG_CALL(HideGUIScreenMessage) REG_CALL(PushGUIScreenMessage) REG_CALL(PopGUIScreenMessage) REG_CALL(ConsumeTutorialMessage) REG_CALL(CycleFullScreenGUILeftMessage) REG_CALL(CycleFullScreenGUIRightMessage) REG_CALL(SetSaveLoadModeMessage) REG_CALL(SaveGameMessage) REG_CALL(LoadGameMessage) REG_CALL(ResumeGameMessage)
                                        REG_CALL(LoadExternalSaveMessage) REG_CALL(DeleteSaveGameMessage) REG_CALL(
                                            SaveKeyFrameMessage) REG_CALL(RefreshHeroesMessage) REG_CALL(RefreshHeroesForImportMessage) REG_CALL(SelectHeroMessage) REG_CALL(DeleteHeroMessage)
                                            REG_CALL(UpdateHeroAppearanceMessage) REG_CALL(ImportHeroMessage) REG_CALL(CharGenUpdateBeardMessage) REG_CALL(
                                                UsePlotActionMessage) REG_CALL(CameraZoomInMessage) REG_CALL(CameraZoomOutMessage)
                                                REG_CALL(PerformAbilityOnTargetUnderCursorMessage) REG_CALL(CancelAbilityTargetingMessage) REG_CALL(
                                                    PerformAbilityOnSelectedTargetMessage) REG_CALL(PerformAbilityOnPlayerMessage)
                                                    REG_CALL(PerformPrimaryActionOnTargetUnderCursorMessage) REG_CALL(
                                                        PerformSecondaryActionOnTargetUnderCursorMessage) REG_CALL(DisplayContextMenuMessage)
                                                        REG_CALL(HideContextMenuMessage) REG_CALL(PerformUseObjectMessage) REG_CALL(
                                                            InventoryClosedMessage) REG_CALL(PauseMessage) REG_CALL(UnpauseMessage)
                                                            REG_CALL(UserTogglePauseMessage) REG_CALL(RefreshCreditEntriesMessage) REG_CALL(
                                                                ShowCreditsMessage) REG_CALL(AcquireItemMessage) REG_CALL(AcquireAllItemsMessage)
                                                                REG_CALL(DropItemMessage) REG_CALL(EquipItemMessage) REG_CALL(
                                                                    UnequipItemMessage) REG_CALL(SwitchWeaponSetMessage) REG_CALL(SwitchWeaponSetNowMessage)
                                                                    REG_CALL(DisplayFloatyMessage) REG_CALL(ShowFloatyMessage) REG_CALL(
                                                                        HideFloatyMessage) REG_CALL(ShowAllFloatiesMessage)
                                                                        REG_CALL(HideAllFloatiesMessage) REG_CALL(SkipCutsceneMessage) REG_CALL(
                                                                            SkipMovieMessage) REG_CALL(RimLoadedMessage)
                                                                            REG_CALL(RimUnloadedMessage) REG_CALL(
                                                                                ShutDownToStartMenuMessage) REG_CALL(LeftThumbstickMessage)
                                                                                REG_CALL(RightThumbstickMessage) REG_CALL(
                                                                                    TeleportPlayerMessage) REG_CALL(DeathResurrectPartyMessage)
                                                                                    REG_CALL(ExitToStartMenuMessage) REG_CALL(
                                                                                        CharGenGoBackMessage) REG_CALL(SetClientOptionMessage)
                                                                                        REG_CALL(CommitOptionsMessage) REG_CALL(
                                                                                            RestoreDefaultsMessage) REG_CALL(NextPageMessage)
                                                                                            REG_CALL(PrevPageMessage) REG_CALL(
                                                                                                TakeScreenshotMessage) REG_CALL(EnableObjectGlowMessage)
                                                                                                REG_CALL(DisableObjectGlowMessage) REG_CALL(
                                                                                                    ShowAllGuiLabelsMessage)
                                                                                                    REG_CALL(RawInputMessage) REG_CALL(
                                                                                                        EnableKeyRemappingMessage)
                                                                                                        REG_CALL(DisableKeyRemappingMessage) REG_CALL(
                                                                                                            SubmitPartyChangesMessage)
                                                                                                            REG_CALL(ExitPartyPickerMessage) REG_CALL(
                                                                                                                UnselectPartyMemberMessage)
                                                                                                                REG_CALL(
                                                                                                                    ClearPartyPickerMessage)
                                                                                                                    REG_CALL(
                                                                                                                        HideAbilityHeaderMessage)
                                                                                                                        REG_CALL(
                                                                                                                            ShowAbilityHeaderMessage)
                                                                                                                            REG_CALL(
                                                                                                                                OpenConsoleMessage)}

// FUNCTION: 0x007957D0
Messages::Message *Messages::FromBindingText(const ECBase::ECString &text)
{
    InputStringDataStream stream;
    stream.SetText(text);
    ECBase::ECString name;
    DataStream *input = &stream;
    input->ReadString(&name);
    name = EnsureMessageSuffix(name);
    BindingTextRegistry *factory = GetBindingTextRegistry();
    const wchar_t *content = name.c_str();
    unsigned int hash = Crc32Wide(content, name.size());
    Message *result = factory->CreateByHash(hash);
    if (result != 0)
    {
        result->Read(&stream);
    }
    return result;
}

// From src/Messaging/0x00524BE0_Messages_FromCallbackText.cpp

namespace Messages
{
// "Receiver.Path MessageName args": the receiver the token path names and the
// message the rest of the text builds.
PostedMessage FromCallbackText(const ECBase::ECString &text);
} // namespace Messages

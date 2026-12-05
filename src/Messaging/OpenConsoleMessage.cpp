// The original translation unit of the object 0x00775F50..0x00795930 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "OpenConsoleMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo OpenConsoleMessage::s_classInfo = {-1, 0};

unsigned int OpenConsoleMessage::GetType::s_guard;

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
    MessageFactoryRegistry *factory = GetBindingTextRegistry();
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

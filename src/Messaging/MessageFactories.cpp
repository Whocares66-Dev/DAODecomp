// The original unified translation unit of the object 0x00771540..0x0079592F
// (client/GUI message definitions, factory Create() functions, template
// registrations, RegisterMessageFactories(), and Messages::FromBindingText()).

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
#include "Messages/DataStream.h"
#include "VC8StringOperations.h"
#include <new>

Messages::ClassInfo SetGameModeMessage::s_classInfo = {-1, 0};
unsigned int SetGameModeMessage::GetType::s_guard;

// From src/Messaging/0x00771540_SetGameModeMessage_GetType.cpp
// FUNCTION: 0x00771540
void *SetGameModeMessage::GetType()
{
    if ((SetGameModeMessage::GetType::s_guard & 1) == 0)
    {
        SetGameModeMessage::GetType::s_guard = SetGameModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771580_SetGameModeMessage_InitType.cpp
// FUNCTION: 0x00771580
void SetGameModeMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00779A70_SetGameModeMessage_Clone.cpp
// FUNCTION: 0x00779A70
void *SetGameModeMessage::Clone()
{
    return new SetGameModeMessage(*this);
}

// From src/Messaging/0x00779AE0_SetGameModeMessage_GetName.cpp
// FUNCTION: 0x00779AE0
void *SetGameModeMessage::GetName()
{
    static ECBase::ECString s_name(L"SetGameModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetGameModeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetGameModeMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetGameModeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetGameModeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetGameModeMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetGameModeMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&gameMode);
}

Messages::ClassInfo PerformDefaultActionOnTargetMessage::s_classInfo = {-1, 0};
unsigned int PerformDefaultActionOnTargetMessage::GetType::s_guard;

// From src/Messaging/0x007715E0_PerformDefaultActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x007715E0
void *PerformDefaultActionOnTargetMessage::GetType()
{
    if ((PerformDefaultActionOnTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformDefaultActionOnTargetMessage::GetType::s_guard =
            PerformDefaultActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00771620_PerformDefaultActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x00771620
void PerformDefaultActionOnTargetMessage::InitType()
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

// From src/Messaging/0x00779B50_PerformDefaultActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779B50
void *PerformDefaultActionOnTargetMessage::Clone()
{
    return new PerformDefaultActionOnTargetMessage(*this);
}

// From src/Messaging/0x00779BC0_PerformDefaultActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779BC0
void *PerformDefaultActionOnTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformDefaultActionOnTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformDefaultActionOnTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformDefaultActionOnTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformDefaultActionOnTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformDefaultActionOnTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PerformSecondaryActionOnTargetMessage::s_classInfo = {-1, 0};
unsigned int PerformSecondaryActionOnTargetMessage::GetType::s_guard;

// From
// src/Messaging/0x00771680_PerformSecondaryActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x00771680
void *PerformSecondaryActionOnTargetMessage::GetType()
{
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard =
            PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x007716C0_PerformSecondaryActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x007716C0
void PerformSecondaryActionOnTargetMessage::InitType()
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

// From src/Messaging/0x00779C30_PerformSecondaryActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779C30
void *PerformSecondaryActionOnTargetMessage::Clone()
{
    return new PerformSecondaryActionOnTargetMessage(*this);
}

// From
// src/Messaging/0x00779CA0_PerformSecondaryActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779CA0
void *PerformSecondaryActionOnTargetMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"PerformSecondaryActionOnTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformSecondaryActionOnTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PreMoveCharacterToLocationMessage::s_classInfo = {-1, 0};
unsigned int PreMoveCharacterToLocationMessage::GetType::s_guard;

// From src/Messaging/0x00771720_PreMoveCharacterToLocationMessage_GetType.cpp
// FUNCTION: 0x00771720
void *PreMoveCharacterToLocationMessage::GetType()
{
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0)
    {
        PreMoveCharacterToLocationMessage::GetType::s_guard = PreMoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771760_PreMoveCharacterToLocationMessage_InitType.cpp
// FUNCTION: 0x00771760
void PreMoveCharacterToLocationMessage::InitType()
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

// From src/Messaging/0x00779D10_PreMoveCharacterToLocationMessage_Clone.cpp
// FUNCTION: 0x00779D10
void *PreMoveCharacterToLocationMessage::Clone()
{
    return new PreMoveCharacterToLocationMessage(*this);
}

// From src/Messaging/0x00779D80_PreMoveCharacterToLocationMessage_GetName.cpp
// FUNCTION: 0x00779D80
void *PreMoveCharacterToLocationMessage::GetName()
{
    static ECBase::ECString s_name(L"PreMoveCharacterToLocationMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PreMoveCharacterToLocationMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PreMoveCharacterToLocationMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PreMoveCharacterToLocationMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PreMoveCharacterToLocationMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo MoveCharacterToLocationMessage::s_classInfo = {-1, 0};
unsigned int MoveCharacterToLocationMessage::GetType::s_guard;

// From src/Messaging/0x007717C0_MoveCharacterToLocationMessage_GetType.cpp
// FUNCTION: 0x007717C0
void *MoveCharacterToLocationMessage::GetType()
{
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0)
    {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771800_MoveCharacterToLocationMessage_InitType.cpp
// FUNCTION: 0x00771800
void MoveCharacterToLocationMessage::InitType()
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

// From src/Messaging/0x00779DF0_MoveCharacterToLocationMessage_Clone.cpp
// FUNCTION: 0x00779DF0
void *MoveCharacterToLocationMessage::Clone()
{
    return new MoveCharacterToLocationMessage(*this);
}

// From src/Messaging/0x00779E60_MoveCharacterToLocationMessage_GetName.cpp
// FUNCTION: 0x00779E60
void *MoveCharacterToLocationMessage::GetName()
{
    static ECBase::ECString s_name(L"MoveCharacterToLocationMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MoveCharacterToLocationMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MoveCharacterToLocationMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MoveCharacterToLocationMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MoveCharacterToLocationMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ToggleRunWalkMessage::s_classInfo = {-1, 0};
unsigned int ToggleRunWalkMessage::GetType::s_guard;

// From src/Messaging/0x00771860_ToggleRunWalkMessage_GetType.cpp
// FUNCTION: 0x00771860
void *ToggleRunWalkMessage::GetType()
{
    if ((ToggleRunWalkMessage::GetType::s_guard & 1) == 0)
    {
        ToggleRunWalkMessage::GetType::s_guard = ToggleRunWalkMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007718A0_ToggleRunWalkMessage_InitType.cpp
// FUNCTION: 0x007718A0
void ToggleRunWalkMessage::InitType()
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

// From src/Messaging/0x00779ED0_ToggleRunWalkMessage_Clone.cpp
// FUNCTION: 0x00779ED0
void *ToggleRunWalkMessage::Clone()
{
    return new ToggleRunWalkMessage(*this);
}

// From src/Messaging/0x00779F40_ToggleRunWalkMessage_GetName.cpp
// FUNCTION: 0x00779F40
void *ToggleRunWalkMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleRunWalkMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleRunWalkMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleRunWalkMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleRunWalkMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleRunWalkMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ToggleTacticalCameraMessage::s_classInfo = {-1, 0};
unsigned int ToggleTacticalCameraMessage::GetType::s_guard;

// From src/Messaging/0x00771900_ToggleTacticalCameraMessage_GetType.cpp
// FUNCTION: 0x00771900
void *ToggleTacticalCameraMessage::GetType()
{
    if ((ToggleTacticalCameraMessage::GetType::s_guard & 1) == 0)
    {
        ToggleTacticalCameraMessage::GetType::s_guard = ToggleTacticalCameraMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771940_ToggleTacticalCameraMessage_InitType.cpp
// FUNCTION: 0x00771940
void ToggleTacticalCameraMessage::InitType()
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

// From src/Messaging/0x00779FB0_ToggleTacticalCameraMessage_Clone.cpp
// FUNCTION: 0x00779FB0
void *ToggleTacticalCameraMessage::Clone()
{
    return new ToggleTacticalCameraMessage(*this);
}

// From src/Messaging/0x0077A020_ToggleTacticalCameraMessage_GetName.cpp
// FUNCTION: 0x0077A020
void *ToggleTacticalCameraMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleTacticalCameraMessage");
    return (void *)&s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleTacticalCameraMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleTacticalCameraMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleTacticalCameraMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleTacticalCameraMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleTacticalCameraMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CursorMovedMessage::s_classInfo = {-1, 0};
unsigned int CursorMovedMessage::GetType::s_guard;

// From src/Messaging/0x007719A0_CursorMovedMessage_GetType.cpp
// FUNCTION: 0x007719A0
void *CursorMovedMessage::GetType()
{
    if ((CursorMovedMessage::GetType::s_guard & 1) == 0)
    {
        CursorMovedMessage::GetType::s_guard = CursorMovedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007719E0_CursorMovedMessage_InitType.cpp
// FUNCTION: 0x007719E0
void CursorMovedMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077A090_CursorMovedMessage_Clone.cpp
// FUNCTION: 0x0077A090
void *CursorMovedMessage::Clone()
{
    return new CursorMovedMessage(*this);
}

// From src/Messaging/0x0077A100_CursorMovedMessage_GetName.cpp
// FUNCTION: 0x0077A100
void *CursorMovedMessage::GetName()
{
    static ECBase::ECString s_name(L"CursorMovedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CursorMovedMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CursorMovedMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CursorMovedMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CursorMovedMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo NextPageMessage::s_classInfo = {-1, 0};
unsigned int NextPageMessage::GetType::s_guard;

// From src/Messaging/0x00771A40_NextPageMessage_GetType.cpp
// FUNCTION: 0x00771A40
void *NextPageMessage::GetType()
{
    if ((NextPageMessage::GetType::s_guard & 1) == 0)
    {
        NextPageMessage::GetType::s_guard = NextPageMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771A80_NextPageMessage_InitType.cpp
// FUNCTION: 0x00771A80
void NextPageMessage::InitType()
{
    if ((NextPageMessage::GetType::s_guard & 1) == 0)
    {
        NextPageMessage::GetType::s_guard = NextPageMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077A170_NextPageMessage_Clone.cpp
// FUNCTION: 0x0077A170
void *NextPageMessage::Clone()
{
    return new NextPageMessage(*this);
}

// From src/Messaging/0x0077A1E0_NextPageMessage_GetName.cpp
// FUNCTION: 0x0077A1E0
void *NextPageMessage::GetName()
{
    static ECBase::ECString s_name(L"NextPageMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void NextPageMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void NextPageMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void NextPageMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void NextPageMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PrevPageMessage::s_classInfo = {-1, 0};
unsigned int PrevPageMessage::GetType::s_guard;

// From src/Messaging/0x00771AE0_PrevPageMessage_GetType.cpp
// FUNCTION: 0x00771AE0
void *PrevPageMessage::GetType()
{
    if ((PrevPageMessage::GetType::s_guard & 1) == 0)
    {
        PrevPageMessage::GetType::s_guard = PrevPageMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771B20_PrevPageMessage_InitType.cpp
// FUNCTION: 0x00771B20
void PrevPageMessage::InitType()
{
    if ((PrevPageMessage::GetType::s_guard & 1) == 0)
    {
        PrevPageMessage::GetType::s_guard = PrevPageMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077A250_PrevPageMessage_Clone.cpp
// FUNCTION: 0x0077A250
void *PrevPageMessage::Clone()
{
    return new PrevPageMessage(*this);
}

// From src/Messaging/0x0077A2C0_PrevPageMessage_GetName.cpp
// FUNCTION: 0x0077A2C0
void *PrevPageMessage::GetName()
{
    static ECBase::ECString s_name(L"PrevPageMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PrevPageMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PrevPageMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PrevPageMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PrevPageMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorLeftButtonDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorLeftButtonDownMessage::GetType::s_guard;

// From src/Messaging/0x00771B80_GUICursorLeftButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771B80
void *GUICursorLeftButtonDownMessage::GetType()
{
    if ((GUICursorLeftButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDownMessage::GetType::s_guard = GUICursorLeftButtonDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771BC0_GUICursorLeftButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771BC0
void GUICursorLeftButtonDownMessage::InitType()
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

// From src/Messaging/0x0077A330_GUICursorLeftButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A330
void *GUICursorLeftButtonDownMessage::Clone()
{
    return new GUICursorLeftButtonDownMessage(*this);
}

// From src/Messaging/0x0077A3A0_GUICursorLeftButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A3A0
void *GUICursorLeftButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorLeftButtonDownMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDownMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDownMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorLeftButtonDownMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorLeftButtonUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorLeftButtonUpMessage::GetType::s_guard;

// From src/Messaging/0x00771C20_GUICursorLeftButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771C20
void *GUICursorLeftButtonUpMessage::GetType()
{
    if ((GUICursorLeftButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonUpMessage::GetType::s_guard = GUICursorLeftButtonUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771C60_GUICursorLeftButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771C60
void GUICursorLeftButtonUpMessage::InitType()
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

// From src/Messaging/0x0077A410_GUICursorLeftButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A410
void *GUICursorLeftButtonUpMessage::Clone()
{
    return new GUICursorLeftButtonUpMessage(*this);
}

// From src/Messaging/0x0077A480_GUICursorLeftButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A480
void *GUICursorLeftButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorLeftButtonUpMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonUpMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonUpMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorLeftButtonUpMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorLeftButtonDblClickMessage::s_classInfo = {-1, 0};
unsigned int GUICursorLeftButtonDblClickMessage::GetType::s_guard;

// From src/Messaging/0x00771CC0_GUICursorLeftButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771CC0
void *GUICursorLeftButtonDblClickMessage::GetType()
{
    if ((GUICursorLeftButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDblClickMessage::GetType::s_guard = GUICursorLeftButtonDblClickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771D00_GUICursorLeftButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771D00
void GUICursorLeftButtonDblClickMessage::InitType()
{
    if ((GUICursorLeftButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDblClickMessage::GetType::s_guard = GUICursorLeftButtonDblClickMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077A4F0_GUICursorLeftButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A4F0
void *GUICursorLeftButtonDblClickMessage::Clone()
{
    return new GUICursorLeftButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077A560_GUICursorLeftButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A560
void *GUICursorLeftButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonDblClickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorLeftButtonDblClickMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDblClickMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDblClickMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorLeftButtonDblClickMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorMiddleButtonDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMiddleButtonDownMessage::GetType::s_guard;

// From src/Messaging/0x00771D60_GUICursorMiddleButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771D60
void *GUICursorMiddleButtonDownMessage::GetType()
{
    if ((GUICursorMiddleButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDownMessage::GetType::s_guard = GUICursorMiddleButtonDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771DA0_GUICursorMiddleButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771DA0
void GUICursorMiddleButtonDownMessage::InitType()
{
    if ((GUICursorMiddleButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDownMessage::GetType::s_guard = GUICursorMiddleButtonDownMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077A5D0_GUICursorMiddleButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A5D0
void *GUICursorMiddleButtonDownMessage::Clone()
{
    return new GUICursorMiddleButtonDownMessage(*this);
}

// From src/Messaging/0x0077A640_GUICursorMiddleButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A640
void *GUICursorMiddleButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDownMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDownMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDownMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDownMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMiddleButtonDownMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorMiddleButtonUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMiddleButtonUpMessage::GetType::s_guard;

// From src/Messaging/0x00771E00_GUICursorMiddleButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771E00
void *GUICursorMiddleButtonUpMessage::GetType()
{
    if ((GUICursorMiddleButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonUpMessage::GetType::s_guard = GUICursorMiddleButtonUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771E40_GUICursorMiddleButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771E40
void GUICursorMiddleButtonUpMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077A6B0_GUICursorMiddleButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A6B0
void *GUICursorMiddleButtonUpMessage::Clone()
{
    return new GUICursorMiddleButtonUpMessage(*this);
}

// From src/Messaging/0x0077A720_GUICursorMiddleButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A720
void *GUICursorMiddleButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonUpMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonUpMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonUpMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMiddleButtonUpMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorMiddleButtonDblClickMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMiddleButtonDblClickMessage::GetType::s_guard;

// From
// src/Messaging/0x00771EA0_GUICursorMiddleButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771EA0
void *GUICursorMiddleButtonDblClickMessage::GetType()
{
    if ((GUICursorMiddleButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDblClickMessage::GetType::s_guard =
            GUICursorMiddleButtonDblClickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00771EE0_GUICursorMiddleButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771EE0
void GUICursorMiddleButtonDblClickMessage::InitType()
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

// From src/Messaging/0x0077A790_GUICursorMiddleButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A790
void *GUICursorMiddleButtonDblClickMessage::Clone()
{
    return new GUICursorMiddleButtonDblClickMessage(*this);
}

// From
// src/Messaging/0x0077A800_GUICursorMiddleButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A800
void *GUICursorMiddleButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonDblClickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDblClickMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDblClickMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDblClickMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMiddleButtonDblClickMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorRightButtonDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorRightButtonDownMessage::GetType::s_guard;

// From src/Messaging/0x00771F40_GUICursorRightButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771F40
void *GUICursorRightButtonDownMessage::GetType()
{
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonDownMessage::GetType::s_guard = GUICursorRightButtonDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771F80_GUICursorRightButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771F80
void GUICursorRightButtonDownMessage::InitType()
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

// From src/Messaging/0x0077A870_GUICursorRightButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A870
void *GUICursorRightButtonDownMessage::Clone()
{
    return new GUICursorRightButtonDownMessage(*this);
}

// From src/Messaging/0x0077A8E0_GUICursorRightButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A8E0
void *GUICursorRightButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorRightButtonDownMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDownMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDownMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorRightButtonDownMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorRightButtonUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorRightButtonUpMessage::GetType::s_guard;

// From src/Messaging/0x00771FE0_GUICursorRightButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771FE0
void *GUICursorRightButtonUpMessage::GetType()
{
    if ((GUICursorRightButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonUpMessage::GetType::s_guard = GUICursorRightButtonUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772020_GUICursorRightButtonUpMessage_InitType.cpp
// FUNCTION: 0x00772020
void GUICursorRightButtonUpMessage::InitType()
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

// From src/Messaging/0x0077A950_GUICursorRightButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A950
void *GUICursorRightButtonUpMessage::Clone()
{
    return new GUICursorRightButtonUpMessage(*this);
}

// From src/Messaging/0x0077A9C0_GUICursorRightButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A9C0
void *GUICursorRightButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorRightButtonUpMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonUpMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonUpMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorRightButtonUpMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorRightButtonDblClickMessage::s_classInfo = {-1, 0};
unsigned int GUICursorRightButtonDblClickMessage::GetType::s_guard;

// From src/Messaging/0x00772080_GUICursorRightButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00772080
void *GUICursorRightButtonDblClickMessage::GetType()
{
    if ((GUICursorRightButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonDblClickMessage::GetType::s_guard =
            GUICursorRightButtonDblClickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x007720C0_GUICursorRightButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x007720C0
void GUICursorRightButtonDblClickMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077AA30_GUICursorRightButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077AA30
void *GUICursorRightButtonDblClickMessage::Clone()
{
    return new GUICursorRightButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077AAA0_GUICursorRightButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077AAA0
void *GUICursorRightButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonDblClickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorRightButtonDblClickMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDblClickMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDblClickMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorRightButtonDblClickMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorMovedMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMovedMessage::GetType::s_guard;

// From src/Messaging/0x00772120_GUICursorMovedMessage_GetType.cpp
// FUNCTION: 0x00772120
void *GUICursorMovedMessage::GetType()
{
    if ((GUICursorMovedMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMovedMessage::GetType::s_guard = GUICursorMovedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772160_GUICursorMovedMessage_InitType.cpp
// FUNCTION: 0x00772160
void GUICursorMovedMessage::InitType()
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

// From src/Messaging/0x0077AB10_GUICursorMovedMessage_Clone.cpp
// FUNCTION: 0x0077AB10
void *GUICursorMovedMessage::Clone()
{
    return new GUICursorMovedMessage(*this);
}

// From src/Messaging/0x0077AB80_GUICursorMovedMessage_GetName.cpp
// FUNCTION: 0x0077AB80
void *GUICursorMovedMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMovedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMovedMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMovedMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMovedMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMovedMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMovedMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorScrollUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorScrollUpMessage::GetType::s_guard;

extern "C" int atexit(void(__cdecl *func)(void));

void FUN_00AD7FC0();

// From src/Messaging/0x007721C0_GUICursorScrollUpMessage_GetType.cpp
// FUNCTION: 0x007721C0
void *GUICursorScrollUpMessage::GetType()
{
    if ((GUICursorScrollUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorScrollUpMessage::GetType::s_guard = GUICursorScrollUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772200_GUICursorScrollUpMessage_InitType.cpp
// FUNCTION: 0x00772200
void GUICursorScrollUpMessage::InitType()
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

// From src/Messaging/0x0077ABF0_GUICursorScrollUpMessage_Clone.cpp
// FUNCTION: 0x0077ABF0
void *GUICursorScrollUpMessage::Clone()
{
    return new GUICursorScrollUpMessage(*this);
}

// From src/Messaging/0x0077AC60_GUICursorScrollUpMessage_GetName.cpp
// FUNCTION: 0x0077AC60
void *GUICursorScrollUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorScrollUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorScrollUpMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollUpMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollUpMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorScrollUpMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GUICursorScrollDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorScrollDownMessage::GetType::s_guard;

// From src/Messaging/0x00772260_GUICursorScrollDownMessage_GetType.cpp
// FUNCTION: 0x00772260
void *GUICursorScrollDownMessage::GetType()
{
    if ((GUICursorScrollDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorScrollDownMessage::GetType::s_guard = GUICursorScrollDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007722A0_GUICursorScrollDownMessage_InitType.cpp
// FUNCTION: 0x007722A0
void GUICursorScrollDownMessage::InitType()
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

// From src/Messaging/0x0077ACD0_GUICursorScrollDownMessage_Clone.cpp
// FUNCTION: 0x0077ACD0
void *GUICursorScrollDownMessage::Clone()
{
    return new GUICursorScrollDownMessage(*this);
}

// From src/Messaging/0x0077AD40_GUICursorScrollDownMessage_GetName.cpp
// FUNCTION: 0x0077AD40
void *GUICursorScrollDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorScrollDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorScrollDownMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollDownMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollDownMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorScrollDownMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ActivateLinearTargetModeMessage::s_classInfo = {-1, 0};
unsigned int ActivateLinearTargetModeMessage::GetType::s_guard;

// From src/Messaging/0x00772300_ActivateLinearTargetModeMessage_GetType.cpp
// FUNCTION: 0x00772300
void *ActivateLinearTargetModeMessage::GetType()
{
    if ((ActivateLinearTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateLinearTargetModeMessage::GetType::s_guard = ActivateLinearTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772340_ActivateLinearTargetModeMessage_InitType.cpp
// FUNCTION: 0x00772340
void ActivateLinearTargetModeMessage::InitType()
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

// From src/Messaging/0x0077ADB0_ActivateLinearTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077ADB0
void *ActivateLinearTargetModeMessage::Clone()
{
    return new ActivateLinearTargetModeMessage(*this);
}

// From src/Messaging/0x0077AE20_ActivateLinearTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AE20
void *ActivateLinearTargetModeMessage::GetName()
{
    static ECBase::ECString s_name(L"ActivateLinearTargetModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ActivateLinearTargetModeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateLinearTargetModeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateLinearTargetModeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ActivateLinearTargetModeMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ActivateAnalogTargetModeMessage::s_classInfo = {-1, 0};
unsigned int ActivateAnalogTargetModeMessage::GetType::s_guard;

// From src/Messaging/0x007723A0_ActivateAnalogTargetModeMessage_GetType.cpp
// FUNCTION: 0x007723A0
void *ActivateAnalogTargetModeMessage::GetType()
{
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007723E0_ActivateAnalogTargetModeMessage_InitType.cpp
// FUNCTION: 0x007723E0
void ActivateAnalogTargetModeMessage::InitType()
{
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077AE90_ActivateAnalogTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077AE90
void *ActivateAnalogTargetModeMessage::Clone()
{
    return new ActivateAnalogTargetModeMessage(*this);
}

// From src/Messaging/0x0077AF00_ActivateAnalogTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AF00
void *ActivateAnalogTargetModeMessage::GetName()
{
    static ECBase::ECString s_name(L"ActivateAnalogTargetModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ActivateAnalogTargetModeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateAnalogTargetModeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateAnalogTargetModeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ActivateAnalogTargetModeMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SkipDialogMessage::s_classInfo = {-1, 0};
unsigned int SkipDialogMessage::GetType::s_guard;

// From src/Messaging/0x00772440_SkipDialogMessage_GetType.cpp
// FUNCTION: 0x00772440
void *SkipDialogMessage::GetType()
{
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0)
    {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772480_SkipDialogMessage_InitType.cpp
// FUNCTION: 0x00772480
void SkipDialogMessage::InitType()
{
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0)
    {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x0077AF70_SkipDialogMessage_Clone.cpp
// FUNCTION: 0x0077AF70
void *SkipDialogMessage::Clone()
{
    return new SkipDialogMessage(*this);
}

// From src/Messaging/0x0077AFE0_SkipDialogMessage_GetName.cpp
// FUNCTION: 0x0077AFE0
void *SkipDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipDialogMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipDialogMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipDialogMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipDialogMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SkipDialogMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectResponseMessage::s_classInfo = {-1, 0};
unsigned int SelectResponseMessage::GetType::s_guard;

// From src/Messaging/0x007724E0_SelectResponseMessage_GetType.cpp
// FUNCTION: 0x007724E0
void *SelectResponseMessage::GetType()
{
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0)
    {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772520_SelectResponseMessage_InitType.cpp
// FUNCTION: 0x00772520
void SelectResponseMessage::InitType()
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

// From src/Messaging/0x0077B050_SelectResponseMessage_Clone.cpp
// FUNCTION: 0x0077B050
void *SelectResponseMessage::Clone()
{
    SelectResponseMessage *p = new SelectResponseMessage(*this);
    return p;
}

// From src/Messaging/0x0077B0C0_SelectResponseMessage_GetName.cpp
// FUNCTION: 0x0077B0C0
void *SelectResponseMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectResponseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectResponseMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SelectResponseMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectResponseMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectResponseMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectResponseMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SelectResponseMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&responseIndex);
}

Messages::ClassInfo RequestTargetMessage::s_classInfo = {-1, 0};
unsigned int RequestTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772580_RequestTargetMessage_GetType.cpp
// FUNCTION: 0x00772580
void *RequestTargetMessage::GetType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0)
    {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007725C0_RequestTargetMessage_InitType.cpp
// FUNCTION: 0x007725C0
void RequestTargetMessage::InitType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0)
    {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B130_RequestTargetMessage_Clone.cpp
// FUNCTION: 0x0077B130
void *RequestTargetMessage::Clone()
{
    return new RequestTargetMessage(*this);
}

// From src/Messaging/0x0077B1A0_RequestTargetMessage_GetName.cpp
// FUNCTION: 0x0077B1A0
void *RequestTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"RequestTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RequestTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RequestTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RequestTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RequestTargetMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void RequestTargetMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&targetType);
    input->ReadUInt32(&targetFlags);
}

Messages::ClassInfo PerformAbilityMessage::s_classInfo = {-1, 0};

unsigned int PerformAbilityMessage::GetType::s_guard;

// From src/Messaging/0x00772620_PerformAbilityMessage_GetType.cpp
// FUNCTION: 0x00772620
void *PerformAbilityMessage::GetType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772660_PerformAbilityMessage_InitType.cpp
// FUNCTION: 0x00772660
void PerformAbilityMessage::InitType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B210_PerformAbilityMessage_Clone.cpp
// FUNCTION: 0x0077B210
void *PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}

// From src/Messaging/0x0077B290_PerformAbilityMessage_GetName.cpp
// FUNCTION: 0x0077B290
void *PerformAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo GiftItemMessage::s_classInfo = {-1, 0};
unsigned int GiftItemMessage::GetType::s_guard;

// From src/Messaging/0x007726C0_GiftItemMessage_GetType.cpp
// FUNCTION: 0x007726C0
void *GiftItemMessage::GetType()
{
    if ((GiftItemMessage::GetType::s_guard & 1) == 0)
    {
        GiftItemMessage::GetType::s_guard = GiftItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772700_GiftItemMessage_InitType.cpp
// FUNCTION: 0x00772700
void GiftItemMessage::InitType()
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

// FUNCTION: 0x007738C0
void GiftItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&recipientId);
    input->ReadUInt32(&itemId);
}

// From src/Messaging/0x0077B300_GiftItemMessage_Clone.cpp
// FUNCTION: 0x0077B300
void *GiftItemMessage::Clone()
{
    return new GiftItemMessage(*this);
}

// From src/Messaging/0x0077B370_GiftItemMessage_GetName.cpp
// FUNCTION: 0x0077B370
void *GiftItemMessage::GetName()
{
    static ECBase::ECString s_name(L"GiftItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GiftItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GiftItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GiftItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GiftItemMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo IsValidTargetMessage::s_classInfo = {-1, 0};
unsigned int IsValidTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772760_IsValidTargetMessage_GetType.cpp
// FUNCTION: 0x00772760
void *IsValidTargetMessage::GetType()
{
    if ((IsValidTargetMessage::GetType::s_guard & 1) == 0)
    {
        IsValidTargetMessage::GetType::s_guard = IsValidTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007727A0_IsValidTargetMessage_InitType.cpp
// FUNCTION: 0x007727A0
void IsValidTargetMessage::InitType()
{
    if ((IsValidTargetMessage::GetType::s_guard & 1) == 0)
    {
        IsValidTargetMessage::GetType::s_guard = IsValidTargetMessage::GetType::s_guard | 1;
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

// FUNCTION: 0x00774030
void IsValidTargetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&isValidTarget);
}

// From src/Messaging/0x0077B3E0_IsValidTargetMessage_Clone.cpp
// FUNCTION: 0x0077B3E0
void *IsValidTargetMessage::Clone()
{
    return new IsValidTargetMessage(*this);
}

// From src/Messaging/0x0077B450_IsValidTargetMessage_GetName.cpp
// FUNCTION: 0x0077B450
void *IsValidTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"IsValidTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IsValidTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void IsValidTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void IsValidTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void IsValidTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectNextHostileTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectNextHostileTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772800_SelectNextHostileTargetMessage_GetType.cpp
// FUNCTION: 0x00772800
void *SelectNextHostileTargetMessage::GetType()
{
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772840_SelectNextHostileTargetMessage_InitType.cpp
// FUNCTION: 0x00772840
void SelectNextHostileTargetMessage::InitType()
{
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B4C0_SelectNextHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B4C0
void *SelectNextHostileTargetMessage::Clone()
{
    return new SelectNextHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B530_SelectNextHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B530
void *SelectNextHostileTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextHostileTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextHostileTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextHostileTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextHostileTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextHostileTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectPreviousHostileTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousHostileTargetMessage::GetType::s_guard;

// From src/Messaging/0x007728A0_SelectPreviousHostileTargetMessage_GetType.cpp
// FUNCTION: 0x007728A0
void *SelectPreviousHostileTargetMessage::GetType()
{
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007728E0_SelectPreviousHostileTargetMessage_InitType.cpp
// FUNCTION: 0x007728E0
void SelectPreviousHostileTargetMessage::InitType()
{
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B5A0_SelectPreviousHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B5A0
void *SelectPreviousHostileTargetMessage::Clone()
{
    return new SelectPreviousHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B610_SelectPreviousHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B610
void *SelectPreviousHostileTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousHostileTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousHostileTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousHostileTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousHostileTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousHostileTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectNextUsableObjectMessage::s_classInfo = {-1, 0};
unsigned int SelectNextUsableObjectMessage::GetType::s_guard;

// From src/Messaging/0x00772940_SelectNextUsableObjectMessage_GetType.cpp
// FUNCTION: 0x00772940
void *SelectNextUsableObjectMessage::GetType()
{
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772980_SelectNextUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772980
void SelectNextUsableObjectMessage::InitType()
{
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B680_SelectNextUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B680
void *SelectNextUsableObjectMessage::Clone()
{
    return new SelectNextUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B6F0_SelectNextUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B6F0
void *SelectNextUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextUsableObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextUsableObjectMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextUsableObjectMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextUsableObjectMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextUsableObjectMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectPreviousUsableObjectMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousUsableObjectMessage::GetType::s_guard;

// From src/Messaging/0x007729E0_SelectPreviousUsableObjectMessage_GetType.cpp
// FUNCTION: 0x007729E0
void *SelectPreviousUsableObjectMessage::GetType()
{
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772A20_SelectPreviousUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772A20
void SelectPreviousUsableObjectMessage::InitType()
{
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B760_SelectPreviousUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B760
void *SelectPreviousUsableObjectMessage::Clone()
{
    return new SelectPreviousUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B7D0_SelectPreviousUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B7D0
void *SelectPreviousUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousUsableObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousUsableObjectMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousUsableObjectMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousUsableObjectMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousUsableObjectMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousUsableObjectMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectNextCreatureTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectNextCreatureTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772A80_SelectNextCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772A80
void *SelectNextCreatureTargetMessage::GetType()
{
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772AC0_SelectNextCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772AC0
void SelectNextCreatureTargetMessage::InitType()
{
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077B840_SelectNextCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B840
void *SelectNextCreatureTargetMessage::Clone()
{
    return new SelectNextCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B8B0_SelectNextCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B8B0
void *SelectNextCreatureTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextCreatureTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCreatureTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCreatureTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCreatureTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextCreatureTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectPreviousCreatureTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousCreatureTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772B20_SelectPreviousCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772B20
void *SelectPreviousCreatureTargetMessage::GetType()
{
    if ((SelectPreviousCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCreatureTargetMessage::GetType::s_guard =
            SelectPreviousCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00772B60_SelectPreviousCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772B60
void SelectPreviousCreatureTargetMessage::InitType()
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

// From src/Messaging/0x0077B920_SelectPreviousCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B920
void *SelectPreviousCreatureTargetMessage::Clone()
{
    return new SelectPreviousCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B990_SelectPreviousCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B990
void *SelectPreviousCreatureTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousCreatureTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousCreatureTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCreatureTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCreatureTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousCreatureTargetMessage::vf20(int, int, int, int)
{
}

// From
// src/Messaging/0x00772BC0_SetFullScreenGUIMessage_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x00772BC0
SetFullScreenGUIMessage::SetFullScreenGUIMessage()
{
}

// FUNCTION: 0x007735F0
void CraftItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&recipeId);
    input->ReadUInt32(&objectId);
}

// FUNCTION: 0x00773BD0
void BuyItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
    input->ReadInt32(&count);
}

Messages::ClassInfo ToggleFullScreenGUIMessage::s_classInfo = {-1, 0};
unsigned int ToggleFullScreenGUIMessage::GetType::s_guard;

// From
// src/Messaging/0x00772C20_ToggleFullScreenGUIMessage_ToggleFullScreenGUIMessage.cpp
// FUNCTION: 0x00772C20
ToggleFullScreenGUIMessage::ToggleFullScreenGUIMessage() : Messages::GameMessage()
{
}

// From src/Messaging/0x00772C80_ToggleFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00772C80
void ToggleFullScreenGUIMessage::InitType()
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

// From
// src/Messaging/0x00772CE0_ToggleFullScreenGUIMessage_ToggleFullScreenGUIMessage_constToggleFullScreenGUIMe.cpp
// FUNCTION: 0x00772CE0
ToggleFullScreenGUIMessage::ToggleFullScreenGUIMessage(const ToggleFullScreenGUIMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0077BA00_ToggleFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BA00
void *ToggleFullScreenGUIMessage::Clone()
{
    return new ToggleFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BA70_ToggleFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BA70
void *ToggleFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleFullScreenGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleFullScreenGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void ToggleFullScreenGUIMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullScreenGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullScreenGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleFullScreenGUIMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void ToggleFullScreenGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

Messages::ClassInfo DisplayLastFullScreenGUIMessage::s_classInfo = {-1, 0};
unsigned int DisplayLastFullScreenGUIMessage::GetType::s_guard;

// From src/Messaging/0x00772D50_DisplayLastFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00772D50
void *DisplayLastFullScreenGUIMessage::GetType()
{
    if ((DisplayLastFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        DisplayLastFullScreenGUIMessage::GetType::s_guard = DisplayLastFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772D90_DisplayLastFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00772D90
void DisplayLastFullScreenGUIMessage::InitType()
{
    if ((DisplayLastFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        DisplayLastFullScreenGUIMessage::GetType::s_guard = DisplayLastFullScreenGUIMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077BAE0_DisplayLastFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BAE0
void *DisplayLastFullScreenGUIMessage::Clone()
{
    return new DisplayLastFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BB50_DisplayLastFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BB50
void *DisplayLastFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayLastFullScreenGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayLastFullScreenGUIMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayLastFullScreenGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayLastFullScreenGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayLastFullScreenGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisplayLastFullScreenGUIMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ToggleMainInterfaceMessage::s_classInfo = {-1, 0};
unsigned int ToggleMainInterfaceMessage::GetType::s_guard;

// From src/Messaging/0x00772DF0_ToggleMainInterfaceMessage_GetType.cpp
// FUNCTION: 0x00772DF0
void *ToggleMainInterfaceMessage::GetType()
{
    if ((ToggleMainInterfaceMessage::GetType::s_guard & 1) == 0)
    {
        ToggleMainInterfaceMessage::GetType::s_guard = ToggleMainInterfaceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772E30_ToggleMainInterfaceMessage_InitType.cpp
// FUNCTION: 0x00772E30
void ToggleMainInterfaceMessage::InitType()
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

// From src/Messaging/0x0077BBC0_ToggleMainInterfaceMessage_Clone.cpp
// FUNCTION: 0x0077BBC0
void *ToggleMainInterfaceMessage::Clone()
{
    return new ToggleMainInterfaceMessage(*this);
}

// From src/Messaging/0x0077BC30_ToggleMainInterfaceMessage_GetName.cpp
// FUNCTION: 0x0077BC30
void *ToggleMainInterfaceMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleMainInterfaceMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleMainInterfaceMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleMainInterfaceMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleMainInterfaceMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleMainInterfaceMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleMainInterfaceMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo HideGUIScreenMessage::s_classInfo = {-1, 0};

unsigned int HideGUIScreenMessage::GetType::s_guard;

// From src/Messaging/0x00772E90_HideGUIScreenMessage_HideGUIScreenMessage.cpp
// FUNCTION: 0x00772E90
HideGUIScreenMessage::HideGUIScreenMessage()
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void HideGUIScreenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&screenNameStr);
}

// From src/Messaging/0x00772EF0_PushGUIScreenMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00772EF0
PushGUIScreenMessage::PushGUIScreenMessage()
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void PushGUIScreenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

Messages::ClassInfo PopGUIScreenMessage::s_classInfo = {-1, 0};
unsigned int PopGUIScreenMessage::GetType::s_guard;

// From src/Messaging/0x00772F50_PopGUIScreenMessage_InitType.cpp
// FUNCTION: 0x00772F50
void PopGUIScreenMessage::InitType()
{
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PopGUIScreenMessage::GetType::s_guard = PopGUIScreenMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077BCA0_PopGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0077BCA0
void *PopGUIScreenMessage::Clone()
{
    return new PopGUIScreenMessage(*this);
}

// From src/Messaging/0x0077BD10_PopGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0077BD10
void *PopGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PopGUIScreenMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PopGUIScreenMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PopGUIScreenMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PopGUIScreenMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PopGUIScreenMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ConsumeTutorialMessage::s_classInfo = {-1, 0};
unsigned int ConsumeTutorialMessage::GetType::s_guard;

// From src/Messaging/0x00772FB0_ConsumeTutorialMessage_GetType.cpp
// FUNCTION: 0x00772FB0
void *ConsumeTutorialMessage::GetType()
{
    if ((ConsumeTutorialMessage::GetType::s_guard & 1) == 0)
    {
        ConsumeTutorialMessage::GetType::s_guard = ConsumeTutorialMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772FF0_ConsumeTutorialMessage_InitType.cpp
// FUNCTION: 0x00772FF0
void ConsumeTutorialMessage::InitType()
{
    if ((ConsumeTutorialMessage::GetType::s_guard & 1) == 0)
    {
        ConsumeTutorialMessage::GetType::s_guard = ConsumeTutorialMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077BD80_ConsumeTutorialMessage_Clone.cpp
// FUNCTION: 0x0077BD80
void *ConsumeTutorialMessage::Clone()
{
    return new ConsumeTutorialMessage(*this);
}

// From src/Messaging/0x0077BDF0_ConsumeTutorialMessage_GetName.cpp
// FUNCTION: 0x0077BDF0
void *ConsumeTutorialMessage::GetName()
{
    static ECBase::ECString s_name(L"ConsumeTutorialMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ConsumeTutorialMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ConsumeTutorialMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ConsumeTutorialMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ConsumeTutorialMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00774030
void ConsumeTutorialMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}

Messages::ClassInfo CycleFullScreenGUILeftMessage::s_classInfo = {-1, 0};
unsigned int CycleFullScreenGUILeftMessage::GetType::s_guard;

// From src/Messaging/0x00773050_CycleFullScreenGUILeftMessage_InitType.cpp
// FUNCTION: 0x00773050
void CycleFullScreenGUILeftMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077BE60_CycleFullScreenGUILeftMessage_Clone.cpp
// FUNCTION: 0x0077BE60
void *CycleFullScreenGUILeftMessage::Clone()
{
    return new CycleFullScreenGUILeftMessage(*this);
}

// From src/Messaging/0x0077BED0_CycleFullScreenGUILeftMessage_GetName.cpp
// FUNCTION: 0x0077BED0
void *CycleFullScreenGUILeftMessage::GetName()
{
    static ECBase::ECString s_name(L"CycleFullScreenGUILeftMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUILeftMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUILeftMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUILeftMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUILeftMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CycleFullScreenGUILeftMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CycleFullScreenGUIRightMessage::s_classInfo = {-1, 0};
unsigned int CycleFullScreenGUIRightMessage::GetType::s_guard;

// From src/Messaging/0x007730B0_CycleFullScreenGUIRightMessage_GetType.cpp
// FUNCTION: 0x007730B0
void *CycleFullScreenGUIRightMessage::GetType()
{
    if ((CycleFullScreenGUIRightMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUIRightMessage::GetType::s_guard = CycleFullScreenGUIRightMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007730F0_CycleFullScreenGUIRightMessage_InitType.cpp
// FUNCTION: 0x007730F0
void CycleFullScreenGUIRightMessage::InitType()
{
    if ((CycleFullScreenGUIRightMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUIRightMessage::GetType::s_guard = CycleFullScreenGUIRightMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077BF40_CycleFullScreenGUIRightMessage_Clone.cpp
// FUNCTION: 0x0077BF40
void *CycleFullScreenGUIRightMessage::Clone()
{
    return new CycleFullScreenGUIRightMessage(*this);
}

// From src/Messaging/0x0077BFB0_CycleFullScreenGUIRightMessage_GetName.cpp
// FUNCTION: 0x0077BFB0
void *CycleFullScreenGUIRightMessage::GetName()
{
    static ECBase::ECString s_name(L"CycleFullScreenGUIRightMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUIRightMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUIRightMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUIRightMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CycleFullScreenGUIRightMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SetSaveLoadModeMessage::s_classInfo = {-1, 0};
unsigned int SetSaveLoadModeMessage::GetType::s_guard;

// From src/Messaging/0x00773150_SetSaveLoadModeMessage_GetType.cpp
// FUNCTION: 0x00773150
void *SetSaveLoadModeMessage::GetType()
{
    if ((SetSaveLoadModeMessage::GetType::s_guard & 1) == 0)
    {
        SetSaveLoadModeMessage::GetType::s_guard = SetSaveLoadModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773190_SetSaveLoadModeMessage_InitType.cpp
// FUNCTION: 0x00773190
void SetSaveLoadModeMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077C020_SetSaveLoadModeMessage_Clone.cpp
// FUNCTION: 0x0077C020
void *SetSaveLoadModeMessage::Clone()
{
    return new SetSaveLoadModeMessage(*this);
}

// From src/Messaging/0x0077C090_SetSaveLoadModeMessage_GetName.cpp
// FUNCTION: 0x0077C090
void *SetSaveLoadModeMessage::GetName()
{
    static ECBase::ECString s_name(L"SetSaveLoadModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetSaveLoadModeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSaveLoadModeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSaveLoadModeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetSaveLoadModeMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetSaveLoadModeMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&saveLoadMode);
}

Messages::ClassInfo DeleteSaveGameMessage::s_classInfo = {-1, 0};
unsigned int DeleteSaveGameMessage::GetType::s_guard;

// From src/Messaging/0x007731F0_DeleteSaveGameMessage_GetType.cpp
// FUNCTION: 0x007731F0
void *DeleteSaveGameMessage::GetType()
{
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSaveGameMessage::GetType::s_guard = DeleteSaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773230_DeleteSaveGameMessage_InitType.cpp
// FUNCTION: 0x00773230
void DeleteSaveGameMessage::InitType()
{
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSaveGameMessage::GetType::s_guard = DeleteSaveGameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077C100_DeleteSaveGameMessage_Clone.cpp
// FUNCTION: 0x0077C100
void *DeleteSaveGameMessage::Clone()
{
    return new DeleteSaveGameMessage(*this);
}

// From src/Messaging/0x0077C170_DeleteSaveGameMessage_GetName.cpp
// FUNCTION: 0x0077C170
void *DeleteSaveGameMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteSaveGameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeleteSaveGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteSaveGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteSaveGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DeleteSaveGameMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void DeleteSaveGameMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&slot);
    input->ReadInt32(&saveKind);
}

Messages::ClassInfo SaveKeyFrameMessage::s_classInfo = {-1, 0};
unsigned int SaveKeyFrameMessage::GetType::s_guard;

// From src/Messaging/0x00773290_SaveKeyFrameMessage_GetType.cpp
// FUNCTION: 0x00773290
void *SaveKeyFrameMessage::GetType()
{
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0)
    {
        SaveKeyFrameMessage::GetType::s_guard = SaveKeyFrameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007732D0_SaveKeyFrameMessage_InitType.cpp
// FUNCTION: 0x007732D0
void SaveKeyFrameMessage::InitType()
{
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0)
    {
        SaveKeyFrameMessage::GetType::s_guard = SaveKeyFrameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077C1E0_SaveKeyFrameMessage_Clone.cpp
// FUNCTION: 0x0077C1E0
void *SaveKeyFrameMessage::Clone()
{
    return new SaveKeyFrameMessage(*this);
}

// From src/Messaging/0x0077C250_SaveKeyFrameMessage_GetName.cpp
// FUNCTION: 0x0077C250
void *SaveKeyFrameMessage::GetName()
{
    static ECBase::ECString s_name(L"SaveKeyFrameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SaveKeyFrameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveKeyFrameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveKeyFrameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SaveKeyFrameMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x00773330_RefreshHeroesMessage_InitType.cpp
// FUNCTION: 0x00773330
void RefreshHeroesMessage::InitType()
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

// From src/Messaging/0x00773390_RefreshHeroesForImportMessage_InitType.cpp
// FUNCTION: 0x00773390
void RefreshHeroesForImportMessage::InitType()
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

// From src/Messaging/0x007733F0_SelectHeroMessage_InitType.cpp
// FUNCTION: 0x007733F0
void SelectHeroMessage::InitType()
{
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard = SelectHeroMessage::GetType::s_guard | 1;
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshHeroesMessage::vf20(int, int, int, int)
{
}

// FUNCTION: 0x0077C2C0
void *RefreshHeroesMessage::Clone()
{
    return new RefreshHeroesMessage(*this);
}

// FUNCTION: 0x0077C330
void *RefreshHeroesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesMessage");
    return &s_name;
}

Messages::ClassInfo DeleteHeroMessage::s_classInfo = {-1, 0};
unsigned int DeleteHeroMessage::GetType::s_guard;

// From src/Messaging/0x00773450_DeleteHeroMessage_GetType.cpp
// FUNCTION: 0x00773450
void *DeleteHeroMessage::GetType()
{
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0)
    {
        DeleteHeroMessage::GetType::s_guard = DeleteHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773490_DeleteHeroMessage_InitType.cpp
// FUNCTION: 0x00773490
void DeleteHeroMessage::InitType()
{
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0)
    {
        DeleteHeroMessage::GetType::s_guard = DeleteHeroMessage::GetType::s_guard | 1;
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

// FUNCTION: 0x00775B90
void DeleteHeroMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&field_0x4);
}

// From src/Messaging/0x0077C560_DeleteHeroMessage_Clone.cpp
// FUNCTION: 0x0077C560
void *DeleteHeroMessage::Clone()
{
    return new DeleteHeroMessage(*this);
}

// From src/Messaging/0x0077C5D0_DeleteHeroMessage_GetName.cpp
// FUNCTION: 0x0077C5D0
void *DeleteHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeleteHeroMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteHeroMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteHeroMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DeleteHeroMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo UpdateHeroAppearanceMessage::s_classInfo = {-1, 0};

int UpdateHeroAppearanceMessage::GetType::s_guard;

// From src/Messaging/0x007734F0_UpdateHeroAppearanceMessage_InitType.cpp
// FUNCTION: 0x007734F0
void UpdateHeroAppearanceMessage::InitType()
{
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard = UpdateHeroAppearanceMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00773550_UpdateHeroAppearanceMessage_Read.cpp
// FUNCTION: 0x00773550
void UpdateHeroAppearanceMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadInt32(&this->heroIndex);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->saveIndex);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->refreshSaveList);
}

// From src/Messaging/0x0077C640_UpdateHeroAppearanceMessage_Clone.cpp
// FUNCTION: 0x0077C640
void *UpdateHeroAppearanceMessage::Clone()
{
    return new UpdateHeroAppearanceMessage(*this);
}

// From src/Messaging/0x0077C6C0_UpdateHeroAppearanceMessage_GetName.cpp
// FUNCTION: 0x0077C6C0
void *UpdateHeroAppearanceMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateHeroAppearanceMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UpdateHeroAppearanceMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UpdateHeroAppearanceMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UpdateHeroAppearanceMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UpdateHeroAppearanceMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ImportHeroMessage::s_classInfo = {-1, 0};
unsigned int ImportHeroMessage::GetType::s_guard;

// From src/Messaging/0x00773590_ImportHeroMessage_InitType.cpp
// FUNCTION: 0x00773590
void ImportHeroMessage::InitType()
{
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard = ImportHeroMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077C730_ImportHeroMessage_Clone.cpp
// FUNCTION: 0x0077C730
void *ImportHeroMessage::Clone()
{
    return new ImportHeroMessage(*this);
}

// From src/Messaging/0x0077C7A0_ImportHeroMessage_GetName.cpp
// FUNCTION: 0x0077C7A0
void *ImportHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"ImportHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ImportHeroMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ImportHeroMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ImportHeroMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ImportHeroMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007735F0
void ImportHeroMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&heroIndex);
    input->ReadUInt32(&saveIndex);
}

Messages::ClassInfo UsePlotActionMessage::s_classInfo = {-1, 0};
unsigned int UsePlotActionMessage::GetType::s_guard;

// From src/Messaging/0x00773620_UsePlotActionMessage_GetType.cpp
// FUNCTION: 0x00773620
void *UsePlotActionMessage::GetType()
{
    if ((UsePlotActionMessage::GetType::s_guard & 1) == 0)
    {
        UsePlotActionMessage::GetType::s_guard = UsePlotActionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773660_UsePlotActionMessage_InitType.cpp
// FUNCTION: 0x00773660
void UsePlotActionMessage::InitType()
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

// From src/Messaging/0x0077C810_UsePlotActionMessage_Clone.cpp
// FUNCTION: 0x0077C810
void *UsePlotActionMessage::Clone()
{
    return new UsePlotActionMessage(*this);
}

// From src/Messaging/0x0077C880_UsePlotActionMessage_GetName.cpp
// FUNCTION: 0x0077C880
void *UsePlotActionMessage::GetName()
{
    static ECBase::ECString s_name(L"UsePlotActionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UsePlotActionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UsePlotActionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UsePlotActionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UsePlotActionMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UsePlotActionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&plotActionIndex);
}

Messages::ClassInfo AcquireItemMessage::s_classInfo = {-1, 0};

unsigned int AcquireItemMessage::GetType::s_guard;

// From src/Messaging/0x007736C0_AcquireItemMessage_InitType.cpp
// FUNCTION: 0x007736C0
void AcquireItemMessage::InitType()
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

// FUNCTION: 0x007749C0
void AcquireItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}

// From src/Messaging/0x0077C8F0_AcquireItemMessage_Clone.cpp
// FUNCTION: 0x0077C8F0
void *AcquireItemMessage::Clone()
{
    return new AcquireItemMessage(*this);
}

// From src/Messaging/0x0077C960_AcquireItemMessage_GetName.cpp
// FUNCTION: 0x0077C960
void *AcquireItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AcquireItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AcquireItemMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo AcquireAllItemsMessage::s_classInfo = {-1, 0};
unsigned int AcquireAllItemsMessage::GetType::s_guard;

// From src/Messaging/0x00773720_AcquireAllItemsMessage_GetType.cpp
// FUNCTION: 0x00773720
void *AcquireAllItemsMessage::GetType()
{
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard = AcquireAllItemsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773760_AcquireAllItemsMessage_InitType.cpp
// FUNCTION: 0x00773760
void AcquireAllItemsMessage::InitType()
{
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard = AcquireAllItemsMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077C9D0_AcquireAllItemsMessage_Clone.cpp
// FUNCTION: 0x0077C9D0
void *AcquireAllItemsMessage::Clone()
{
    AcquireAllItemsMessage *p = new AcquireAllItemsMessage(*this);
    return p;
}

// From src/Messaging/0x0077CA40_AcquireAllItemsMessage_GetName.cpp
// FUNCTION: 0x0077CA40
void *AcquireAllItemsMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireAllItemsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AcquireAllItemsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireAllItemsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireAllItemsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AcquireAllItemsMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AcquireAllItemsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&sourceId);
}

Messages::ClassInfo DropItemMessage::s_classInfo = {-1, 0};
unsigned int DropItemMessage::GetType::s_guard;

// From src/Messaging/0x007737C0_DropItemMessage_InitType.cpp
// FUNCTION: 0x007737C0
void DropItemMessage::InitType()
{
    if ((DropItemMessage::GetType::s_guard & 1) == 0)
    {
        DropItemMessage::GetType::s_guard = DropItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077CAB0_DropItemMessage_Clone.cpp
// FUNCTION: 0x0077CAB0
void *DropItemMessage::Clone()
{
    DropItemMessage *p = new DropItemMessage(*this);
    return p;
}

// From src/Messaging/0x0077CB20_DropItemMessage_GetName.cpp
// FUNCTION: 0x0077CB20
void *DropItemMessage::GetName()
{
    static ECBase::ECString s_name(L"DropItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DropItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DropItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DropItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DropItemMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void DropItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}

Messages::ClassInfo EquipItemMessage::s_classInfo = {-1, 0};
unsigned int EquipItemMessage::GetType::s_guard;

// From src/Messaging/0x00773820_EquipItemMessage_GetType.cpp
// FUNCTION: 0x00773820
void *EquipItemMessage::GetType()
{
    if ((EquipItemMessage::GetType::s_guard & 1) == 0)
    {
        EquipItemMessage::GetType::s_guard = EquipItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773860_EquipItemMessage_InitType.cpp
// FUNCTION: 0x00773860
void EquipItemMessage::InitType()
{
    if ((EquipItemMessage::GetType::s_guard & 1) == 0)
    {
        EquipItemMessage::GetType::s_guard = EquipItemMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077CB90_EquipItemMessage_Clone.cpp
// FUNCTION: 0x0077CB90
void *EquipItemMessage::Clone()
{
    return new EquipItemMessage(*this);
}

// From src/Messaging/0x0077CC00_EquipItemMessage_GetName.cpp
// FUNCTION: 0x0077CC00
void *EquipItemMessage::GetName()
{
    static ECBase::ECString s_name(L"EquipItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EquipItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EquipItemMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EquipItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EquipItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void EquipItemMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void EquipItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&itemId);
    input->ReadUInt32(&equipSlot);
}

Messages::ClassInfo UnequipItemMessage::s_classInfo = {-1, 0};
unsigned int UnequipItemMessage::GetType::s_guard;

// From src/Messaging/0x007738F0_UnequipItemMessage_InitType.cpp
// FUNCTION: 0x007738F0
void UnequipItemMessage::InitType()
{
    if ((UnequipItemMessage::GetType::s_guard & 1) == 0)
    {
        UnequipItemMessage::GetType::s_guard = UnequipItemMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077CC70_UnequipItemMessage_Clone.cpp
// FUNCTION: 0x0077CC70
void *UnequipItemMessage::Clone()
{
    return new UnequipItemMessage(*this);
}

// From src/Messaging/0x0077CCE0_UnequipItemMessage_GetName.cpp
// FUNCTION: 0x0077CCE0
void *UnequipItemMessage::GetName()
{
    static ECBase::ECString s_name(L"UnequipItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UnequipItemMessage::vf2C(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void UnequipItemMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnequipItemMessage::vf20(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnequipItemMessage::vf28(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UnequipItemMessage::vf24(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void UnequipItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}

Messages::ClassInfo SwitchWeaponSetNowMessage::s_classInfo = {-1, 0};
unsigned int SwitchWeaponSetNowMessage::GetType::s_guard;

// From src/Messaging/0x00773950_SwitchWeaponSetNowMessage_GetType.cpp
// FUNCTION: 0x00773950
void *SwitchWeaponSetNowMessage::GetType()
{
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetNowMessage::GetType::s_guard = SwitchWeaponSetNowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773990_SwitchWeaponSetNowMessage_InitType.cpp
// FUNCTION: 0x00773990
void SwitchWeaponSetNowMessage::InitType()
{
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetNowMessage::GetType::s_guard = SwitchWeaponSetNowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077CD50_SwitchWeaponSetNowMessage_Clone.cpp
// FUNCTION: 0x0077CD50
void *SwitchWeaponSetNowMessage::Clone()
{
    return new SwitchWeaponSetNowMessage(*this);
}

// From src/Messaging/0x0077CDC0_SwitchWeaponSetNowMessage_GetName.cpp
// FUNCTION: 0x0077CDC0
void *SwitchWeaponSetNowMessage::GetName()
{
    static ECBase::ECString s_name(L"SwitchWeaponSetNowMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SwitchWeaponSetNowMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SwitchWeaponSetNowMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SwitchWeaponSetNowMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SwitchWeaponSetNowMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SwitchWeaponSetNowMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SwitchWeaponSetNowMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&weaponSet);
}

Messages::ClassInfo DisplayContextMenuMessage::s_classInfo = {-1, 0};
unsigned int DisplayContextMenuMessage::GetType::s_guard;

void FUN_00AD8230();

// From src/Messaging/0x007739F0_DisplayContextMenuMessage_GetType.cpp
// FUNCTION: 0x007739F0
void *DisplayContextMenuMessage::GetType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        DisplayContextMenuMessage::GetType::s_guard = DisplayContextMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773A30_DisplayContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773A30
void DisplayContextMenuMessage::InitType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        DisplayContextMenuMessage::GetType::s_guard = DisplayContextMenuMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077CE30_DisplayContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CE30
void *DisplayContextMenuMessage::Clone()
{
    return new DisplayContextMenuMessage(*this);
}

// From src/Messaging/0x0077CEA0_DisplayContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CEA0
void *DisplayContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayContextMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayContextMenuMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayContextMenuMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayContextMenuMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayContextMenuMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisplayContextMenuMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo HideContextMenuMessage::s_classInfo = {-1, 0};
unsigned int HideContextMenuMessage::GetType::s_guard;

// From src/Messaging/0x00773A90_HideContextMenuMessage_GetType.cpp
// FUNCTION: 0x00773A90
void *HideContextMenuMessage::GetType()
{
    if ((HideContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        HideContextMenuMessage::GetType::s_guard = HideContextMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773AD0_HideContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773AD0
void HideContextMenuMessage::InitType()
{
    if ((HideContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        HideContextMenuMessage::GetType::s_guard = HideContextMenuMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077CF10_HideContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CF10
void *HideContextMenuMessage::Clone()
{
    return new HideContextMenuMessage(*this);
}

// From src/Messaging/0x0077CF80_HideContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CF80
void *HideContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"HideContextMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideContextMenuMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideContextMenuMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideContextMenuMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideContextMenuMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PerformUseObjectMessage::s_classInfo = {-1, 0};
unsigned int PerformUseObjectMessage::GetType::s_guard;

// From src/Messaging/0x00773B30_PerformUseObjectMessage_GetType.cpp
// FUNCTION: 0x00773B30
void *PerformUseObjectMessage::GetType()
{
    if ((PerformUseObjectMessage::GetType::s_guard & 1) == 0)
    {
        PerformUseObjectMessage::GetType::s_guard = PerformUseObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773B70_PerformUseObjectMessage_InitType.cpp
// FUNCTION: 0x00773B70
void PerformUseObjectMessage::InitType()
{
    if ((PerformUseObjectMessage::GetType::s_guard & 1) == 0)
    {
        PerformUseObjectMessage::GetType::s_guard = PerformUseObjectMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077CFF0_PerformUseObjectMessage_Clone.cpp
// FUNCTION: 0x0077CFF0
void *PerformUseObjectMessage::Clone()
{
    return new PerformUseObjectMessage(*this);
}

inline PerformUseObjectMessage::PerformUseObjectMessage(const PerformUseObjectMessage &other)
    : Messages::GameMessage(other)
{
    actorId = other.actorId;
    targetId = other.targetId;
    actionType = other.actionType;
}

// From src/Messaging/0x0077D070_PerformUseObjectMessage_GetName.cpp
// FUNCTION: 0x0077D070
void *PerformUseObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformUseObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformUseObjectMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformUseObjectMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformUseObjectMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformUseObjectMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00773BD0
void PerformUseObjectMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&actorId);
    input->ReadUInt32(&targetId);
    input->ReadInt32(&actionType);
}

Messages::ClassInfo InventoryClosedMessage::s_classInfo = {-1, 0};
unsigned int InventoryClosedMessage::GetType::s_guard;

// From src/Messaging/0x00773C10_InventoryClosedMessage_InitType.cpp
// FUNCTION: 0x00773C10
void InventoryClosedMessage::InitType()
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

// From src/Messaging/0x0077D0E0_InventoryClosedMessage_Clone.cpp
// FUNCTION: 0x0077D0E0
void *InventoryClosedMessage::Clone()
{
    return new InventoryClosedMessage(*this);
}

// From src/Messaging/0x0077D150_InventoryClosedMessage_GetName.cpp
// FUNCTION: 0x0077D150
void *InventoryClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"InventoryClosedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void InventoryClosedMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void InventoryClosedMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void InventoryClosedMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void InventoryClosedMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void InventoryClosedMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectCharacterMessage::s_classInfo = {-1, 0};
unsigned int SelectCharacterMessage::GetType::s_guard;

// From src/Messaging/0x00773C70_SelectCharacterMessage_GetType.cpp
// FUNCTION: 0x00773C70
void *SelectCharacterMessage::GetType()
{
    if ((SelectCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectCharacterMessage::GetType::s_guard = SelectCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773CB0_SelectCharacterMessage_InitType.cpp
// FUNCTION: 0x00773CB0
void SelectCharacterMessage::InitType()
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

// From src/Messaging/0x0077D1C0_SelectCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D1C0
void *SelectCharacterMessage::Clone()
{
    return new SelectCharacterMessage(*this);
}

// From src/Messaging/0x0077D230_SelectCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D230
void *SelectCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectCharacterMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectCharacterMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SelectCharacterMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectCharacterMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectCharacterMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectCharacterMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SelectCharacterMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&characterId);
}

Messages::ClassInfo SelectNextCharacterMessage::s_classInfo = {-1, 0};
unsigned int SelectNextCharacterMessage::GetType::s_guard;

// From src/Messaging/0x00773D10_SelectNextCharacterMessage_GetType.cpp
// FUNCTION: 0x00773D10
void *SelectNextCharacterMessage::GetType()
{
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773D50_SelectNextCharacterMessage_InitType.cpp
// FUNCTION: 0x00773D50
void SelectNextCharacterMessage::InitType()
{
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077D2A0_SelectNextCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D2A0
void *SelectNextCharacterMessage::Clone()
{
    return new SelectNextCharacterMessage(*this);
}

// From src/Messaging/0x0077D310_SelectNextCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D310
void *SelectNextCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextCharacterMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCharacterMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCharacterMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCharacterMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCharacterMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextCharacterMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectPreviousCharacterMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousCharacterMessage::GetType::s_guard;

// From src/Messaging/0x00773DB0_SelectPreviousCharacterMessage_GetType.cpp
// FUNCTION: 0x00773DB0
void *SelectPreviousCharacterMessage::GetType()
{
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773DF0_SelectPreviousCharacterMessage_InitType.cpp
// FUNCTION: 0x00773DF0
void SelectPreviousCharacterMessage::InitType()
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

// From src/Messaging/0x0077D380_SelectPreviousCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D380
void *SelectPreviousCharacterMessage::Clone()
{
    Messages::Message *p = new SelectPreviousCharacterMessage(*this);
    return p;
}

// From src/Messaging/0x0077D3F0_SelectPreviousCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D3F0
void *SelectPreviousCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousCharacterMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousCharacterMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCharacterMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCharacterMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousCharacterMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ToggleFullPartySelectMessage::s_classInfo = {-1, 0};
unsigned int ToggleFullPartySelectMessage::GetType::s_guard;

// From src/Messaging/0x00773E50_ToggleFullPartySelectMessage_GetType.cpp
// FUNCTION: 0x00773E50
void *ToggleFullPartySelectMessage::GetType()
{
    if ((ToggleFullPartySelectMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullPartySelectMessage::GetType::s_guard = ToggleFullPartySelectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773E90_ToggleFullPartySelectMessage_InitType.cpp
// FUNCTION: 0x00773E90
void ToggleFullPartySelectMessage::InitType()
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

// From src/Messaging/0x0077D460_ToggleFullPartySelectMessage_Clone.cpp
// FUNCTION: 0x0077D460
void *ToggleFullPartySelectMessage::Clone()
{
    return new ToggleFullPartySelectMessage(*this);
}

// From src/Messaging/0x0077D4D0_ToggleFullPartySelectMessage_GetName.cpp
// FUNCTION: 0x0077D4D0
void *ToggleFullPartySelectMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleFullPartySelectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleFullPartySelectMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullPartySelectMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullPartySelectMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleFullPartySelectMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ToggleHoldPartyMessage::s_classInfo = {-1, 0};
unsigned int ToggleHoldPartyMessage::GetType::s_guard;

// From src/Messaging/0x00773EF0_ToggleHoldPartyMessage_GetType.cpp
// FUNCTION: 0x00773EF0
void *ToggleHoldPartyMessage::GetType()
{
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0)
    {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773F30_ToggleHoldPartyMessage_InitType.cpp
// FUNCTION: 0x00773F30
void ToggleHoldPartyMessage::InitType()
{
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0)
    {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077D540_ToggleHoldPartyMessage_Clone.cpp
// FUNCTION: 0x0077D540
void *ToggleHoldPartyMessage::Clone()
{
    return new ToggleHoldPartyMessage(*this);
}

// From src/Messaging/0x0077D5B0_ToggleHoldPartyMessage_GetName.cpp
// FUNCTION: 0x0077D5B0
void *ToggleHoldPartyMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleHoldPartyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleHoldPartyMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleHoldPartyMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleHoldPartyMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleHoldPartyMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectPartyMemberUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int SelectPartyMemberUnderCursorMessage::GetType::s_guard;

// From src/Messaging/0x00773F90_SelectPartyMemberUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00773F90
void *SelectPartyMemberUnderCursorMessage::GetType()
{
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard =
            SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00773FD0_SelectPartyMemberUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00773FD0
void SelectPartyMemberUnderCursorMessage::InitType()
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

// From src/Messaging/0x0077D620_SelectPartyMemberUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D620
void *SelectPartyMemberUnderCursorMessage::Clone()
{
    return new SelectPartyMemberUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D690_SelectPartyMemberUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D690
void *SelectPartyMemberUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPartyMemberUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPartyMemberUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPartyMemberUnderCursorMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00774030
void SelectPartyMemberUnderCursorMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}

Messages::ClassInfo SelectHostileUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int SelectHostileUnderCursorMessage::GetType::s_guard;

// From src/Messaging/0x00774050_SelectHostileUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774050
void *SelectHostileUnderCursorMessage::GetType()
{
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774090_SelectHostileUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774090
void SelectHostileUnderCursorMessage::InitType()
{
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077D700_SelectHostileUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D700
void *SelectHostileUnderCursorMessage::Clone()
{
    return new SelectHostileUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D770_SelectHostileUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D770
void *SelectHostileUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHostileUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectHostileUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHostileUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHostileUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectHostileUnderCursorMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CenterOnObjectUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int CenterOnObjectUnderCursorMessage::GetType::s_guard;

// From src/Messaging/0x007740F0_CenterOnObjectUnderCursorMessage_GetType.cpp
// FUNCTION: 0x007740F0
void *CenterOnObjectUnderCursorMessage::GetType()
{
    if ((CenterOnObjectUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnObjectUnderCursorMessage::GetType::s_guard = CenterOnObjectUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774130_CenterOnObjectUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774130
void CenterOnObjectUnderCursorMessage::InitType()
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

// From src/Messaging/0x0077D7E0_CenterOnObjectUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D7E0
void *CenterOnObjectUnderCursorMessage::Clone()
{
    return new CenterOnObjectUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D850_CenterOnObjectUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D850
void *CenterOnObjectUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnObjectUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CenterOnObjectUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CenterOnObjectUnderCursorMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CenterOnMainPartyMemberMessage::s_classInfo = {-1, 0};
unsigned int CenterOnMainPartyMemberMessage::GetType::s_guard;

// From src/Messaging/0x00774190_CenterOnMainPartyMemberMessage_GetType.cpp
// FUNCTION: 0x00774190
void *CenterOnMainPartyMemberMessage::GetType()
{
    if ((CenterOnMainPartyMemberMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnMainPartyMemberMessage::GetType::s_guard = CenterOnMainPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007741D0_CenterOnMainPartyMemberMessage_InitType.cpp
// FUNCTION: 0x007741D0
void CenterOnMainPartyMemberMessage::InitType()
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

// From src/Messaging/0x0077D8C0_CenterOnMainPartyMemberMessage_Clone.cpp
// FUNCTION: 0x0077D8C0
void *CenterOnMainPartyMemberMessage::Clone()
{
    return new CenterOnMainPartyMemberMessage(*this);
}

// From src/Messaging/0x0077D930_CenterOnMainPartyMemberMessage_GetName.cpp
// FUNCTION: 0x0077D930
void *CenterOnMainPartyMemberMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnMainPartyMemberMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CenterOnMainPartyMemberMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnMainPartyMemberMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnMainPartyMemberMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CenterOnMainPartyMemberMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CenterOnObjectMessage::s_classInfo = {-1, 0};
unsigned int CenterOnObjectMessage::GetType::s_guard;

// From src/Messaging/0x00774230_CenterOnObjectMessage_GetType.cpp
// FUNCTION: 0x00774230
void *CenterOnObjectMessage::GetType()
{
    if ((CenterOnObjectMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnObjectMessage::GetType::s_guard = CenterOnObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774270_CenterOnObjectMessage_InitType.cpp
// FUNCTION: 0x00774270
void CenterOnObjectMessage::InitType()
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

// From src/Messaging/0x0077D9A0_CenterOnObjectMessage_Clone.cpp
// FUNCTION: 0x0077D9A0
void *CenterOnObjectMessage::Clone()
{
    return new CenterOnObjectMessage(*this);
}

// From src/Messaging/0x0077DA10_CenterOnObjectMessage_GetName.cpp
// FUNCTION: 0x0077DA10
void *CenterOnObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CenterOnObjectMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CenterOnObjectMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CenterOnObjectMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void CenterOnObjectMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&objectId);
}

Messages::ClassInfo AcceptChantersQuestMessage::s_classInfo = {-1, 0};
unsigned int AcceptChantersQuestMessage::GetType::s_guard;

// From src/Messaging/0x007742D0_AcceptChantersQuestMessage_GetType.cpp
// FUNCTION: 0x007742D0
void *AcceptChantersQuestMessage::GetType()
{
    if ((AcceptChantersQuestMessage::GetType::s_guard & 1) == 0)
    {
        AcceptChantersQuestMessage::GetType::s_guard = AcceptChantersQuestMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774310_AcceptChantersQuestMessage_InitType.cpp
// FUNCTION: 0x00774310
void AcceptChantersQuestMessage::InitType()
{
    if ((AcceptChantersQuestMessage::GetType::s_guard & 1) == 0)
    {
        AcceptChantersQuestMessage::GetType::s_guard = AcceptChantersQuestMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077DA80_AcceptChantersQuestMessage_Clone.cpp
// FUNCTION: 0x0077DA80
void *AcceptChantersQuestMessage::Clone()
{
    return new AcceptChantersQuestMessage(*this);
}

// From src/Messaging/0x0077DAF0_AcceptChantersQuestMessage_GetName.cpp
// FUNCTION: 0x0077DAF0
void *AcceptChantersQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"AcceptChantersQuestMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AcceptChantersQuestMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcceptChantersQuestMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcceptChantersQuestMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AcceptChantersQuestMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AcceptChantersQuestMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&questIndex);
}

Messages::ClassInfo ClearChanterBoardMessage::s_classInfo = {-1, 0};
unsigned int ClearChanterBoardMessage::GetType::s_guard;

// From src/Messaging/0x00774370_ClearChanterBoardMessage_GetType.cpp
// FUNCTION: 0x00774370
void *ClearChanterBoardMessage::GetType()
{
    if ((ClearChanterBoardMessage::GetType::s_guard & 1) == 0)
    {
        ClearChanterBoardMessage::GetType::s_guard = ClearChanterBoardMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007743B0_ClearChanterBoardMessage_InitType.cpp
// FUNCTION: 0x007743B0
void ClearChanterBoardMessage::InitType()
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

// From src/Messaging/0x0077DB60_ClearChanterBoardMessage_Clone.cpp
// FUNCTION: 0x0077DB60
void *ClearChanterBoardMessage::Clone()
{
    return new ClearChanterBoardMessage(*this);
}

// From src/Messaging/0x0077DBD0_ClearChanterBoardMessage_GetName.cpp
// FUNCTION: 0x0077DBD0
void *ClearChanterBoardMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearChanterBoardMessage");
    return (void *)&s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearChanterBoardMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearChanterBoardMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearChanterBoardMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearChanterBoardMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ClearChanterBoardMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ApplyPartyPickerChangesMessage::s_classInfo = {-1, 0};
unsigned int ApplyPartyPickerChangesMessage::GetType::s_guard;

// From src/Messaging/0x00774410_ApplyPartyPickerChangesMessage_GetType.cpp
// FUNCTION: 0x00774410
void *ApplyPartyPickerChangesMessage::GetType()
{
    if ((ApplyPartyPickerChangesMessage::GetType::s_guard & 1) == 0)
    {
        ApplyPartyPickerChangesMessage::GetType::s_guard = ApplyPartyPickerChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774450_ApplyPartyPickerChangesMessage_InitType.cpp
// FUNCTION: 0x00774450
void ApplyPartyPickerChangesMessage::InitType()
{
    if ((ApplyPartyPickerChangesMessage::GetType::s_guard & 1) == 0)
    {
        ApplyPartyPickerChangesMessage::GetType::s_guard = ApplyPartyPickerChangesMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077DC40_ApplyPartyPickerChangesMessage_Clone.cpp
// FUNCTION: 0x0077DC40
void *ApplyPartyPickerChangesMessage::Clone()
{
    return new ApplyPartyPickerChangesMessage(*this);
}

// From src/Messaging/0x0077DCB0_ApplyPartyPickerChangesMessage_GetName.cpp
// FUNCTION: 0x0077DCB0
void *ApplyPartyPickerChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"ApplyPartyPickerChangesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ApplyPartyPickerChangesMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ApplyPartyPickerChangesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ApplyPartyPickerChangesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ApplyPartyPickerChangesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ApplyPartyPickerChangesMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo MakeDonationMessage::s_classInfo = {-1, 0};
unsigned int MakeDonationMessage::GetType::s_guard;

// From src/Messaging/0x007744B0_MakeDonationMessage_GetType.cpp
// FUNCTION: 0x007744B0
void *MakeDonationMessage::GetType()
{
    if ((MakeDonationMessage::GetType::s_guard & 1) == 0)
    {
        MakeDonationMessage::GetType::s_guard = MakeDonationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007744F0_MakeDonationMessage_InitType.cpp
// FUNCTION: 0x007744F0
void MakeDonationMessage::InitType()
{
    if ((MakeDonationMessage::GetType::s_guard & 1) == 0)
    {
        MakeDonationMessage::GetType::s_guard = MakeDonationMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077DD20_MakeDonationMessage_Clone.cpp
// FUNCTION: 0x0077DD20
void *MakeDonationMessage::Clone()
{
    return new MakeDonationMessage(*this);
}

// From src/Messaging/0x0077DD90_MakeDonationMessage_GetName.cpp
// FUNCTION: 0x0077DD90
void *MakeDonationMessage::GetName()
{
    static ECBase::ECString s_name(L"MakeDonationMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MakeDonationMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void MakeDonationMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MakeDonationMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MakeDonationMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MakeDonationMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void MakeDonationMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&donationAmount);
}

Messages::ClassInfo MarkCodexAsReadMessage::s_classInfo = {-1, 0};
unsigned int MarkCodexAsReadMessage::GetType::s_guard;

// From
// src/Messaging/0x00774550_MarkCodexAsReadMessage_MarkCodexAsReadMessage.cpp
// FUNCTION: 0x00774550
MarkCodexAsReadMessage::MarkCodexAsReadMessage()
{
}

// From src/Messaging/0x007745B0_MarkCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007745B0
void *MarkCodexAsReadMessage::GetType()
{
    if ((MarkCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkCodexAsReadMessage::GetType::s_guard = MarkCodexAsReadMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007745F0_MarkCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x007745F0
void MarkCodexAsReadMessage::InitType()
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

// From
// src/Messaging/0x00774650_MarkCodexAsReadMessage_MarkCodexAsReadMessage_constMarkCodexAsReadMessage.cpp
// FUNCTION: 0x00774650
MarkCodexAsReadMessage::MarkCodexAsReadMessage(const MarkCodexAsReadMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0077DE00_MarkCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DE00
void *MarkCodexAsReadMessage::Clone()
{
    return new MarkCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DE70_MarkCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DE70
void *MarkCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkCodexAsReadMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MarkCodexAsReadMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void MarkCodexAsReadMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkCodexAsReadMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkCodexAsReadMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MarkCodexAsReadMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void MarkCodexAsReadMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

Messages::ClassInfo MarkAllCodexAsReadMessage::s_classInfo = {-1, 0};
unsigned int MarkAllCodexAsReadMessage::GetType::s_guard;

// From src/Messaging/0x007746C0_MarkAllCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007746C0
void *MarkAllCodexAsReadMessage::GetType()
{
    if ((MarkAllCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkAllCodexAsReadMessage::GetType::s_guard = MarkAllCodexAsReadMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774700_MarkAllCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x00774700
void MarkAllCodexAsReadMessage::InitType()
{
    if ((MarkAllCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkAllCodexAsReadMessage::GetType::s_guard = MarkAllCodexAsReadMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077DEE0_MarkAllCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DEE0
void *MarkAllCodexAsReadMessage::Clone()
{
    return new MarkAllCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DF50_MarkAllCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DF50
void *MarkAllCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkAllCodexAsReadMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MarkAllCodexAsReadMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkAllCodexAsReadMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkAllCodexAsReadMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MarkAllCodexAsReadMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PauseMessage::s_classInfo = {-1, 0};
unsigned int PauseMessage::GetType::s_guard;

// From src/Messaging/0x00774760_PauseMessage_GetType.cpp
// FUNCTION: 0x00774760
void *PauseMessage::GetType()
{
    if ((PauseMessage::GetType::s_guard & 1) == 0)
    {
        PauseMessage::GetType::s_guard = PauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007747A0_PauseMessage_InitType.cpp
// FUNCTION: 0x007747A0
void PauseMessage::InitType()
{
    if ((PauseMessage::GetType::s_guard & 1) == 0)
    {
        PauseMessage::GetType::s_guard = PauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077DFC0_PauseMessage_Clone.cpp
// FUNCTION: 0x0077DFC0
void *PauseMessage::Clone()
{
    return new PauseMessage(*this);
}

// From src/Messaging/0x0077E030_PauseMessage_GetName.cpp
// FUNCTION: 0x0077E030
void *PauseMessage::GetName()
{
    static ECBase::ECString s_name(L"PauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PauseMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PauseMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PauseMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PauseMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo UnpauseMessage::s_classInfo = {-1, 0};
unsigned int UnpauseMessage::GetType::s_guard;

// From src/Messaging/0x00774800_UnpauseMessage_GetType.cpp
// FUNCTION: 0x00774800
void *UnpauseMessage::GetType()
{
    if ((UnpauseMessage::GetType::s_guard & 1) == 0)
    {
        UnpauseMessage::GetType::s_guard = UnpauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774840_UnpauseMessage_InitType.cpp
// FUNCTION: 0x00774840
void UnpauseMessage::InitType()
{
    if ((UnpauseMessage::GetType::s_guard & 1) == 0)
    {
        UnpauseMessage::GetType::s_guard = UnpauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077E0A0_UnpauseMessage_Clone.cpp
// FUNCTION: 0x0077E0A0
void *UnpauseMessage::Clone()
{
    return new UnpauseMessage(*this);
}

// From src/Messaging/0x0077E110_UnpauseMessage_GetName.cpp
// FUNCTION: 0x0077E110
void *UnpauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UnpauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UnpauseMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnpauseMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnpauseMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UnpauseMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo UserTogglePauseMessage::s_classInfo = {-1, 0};

unsigned int UserTogglePauseMessage::GetType::s_guard;

// From src/Messaging/0x007748A0_UserTogglePauseMessage_InitType.cpp
// FUNCTION: 0x007748A0
void UserTogglePauseMessage::InitType()
{
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0)
    {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00774900_RefreshCreditEntriesMessage_InitType.cpp
// FUNCTION: 0x00774900
void RefreshCreditEntriesMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00774960_ShowCreditsMessage_InitType.cpp
// FUNCTION: 0x00774960
void ShowCreditsMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077E180_UserTogglePauseMessage_Clone.cpp
// FUNCTION: 0x0077E180
void *UserTogglePauseMessage::Clone()
{
    return new UserTogglePauseMessage(*this);
}

// From src/Messaging/0x0077E1F0_UserTogglePauseMessage_GetName.cpp
// FUNCTION: 0x0077E1F0
void *UserTogglePauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UserTogglePauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UserTogglePauseMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UserTogglePauseMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UserTogglePauseMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UserTogglePauseMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UserTogglePauseMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo RimLoadedMessage::s_classInfo = {-1, 0};

unsigned int RimLoadedMessage::GetType::s_guard;

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimLoadedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(reinterpret_cast<ECBase::ECString *>(rimName.storage));
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimUnloadedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(reinterpret_cast<ECBase::ECString *>(name.storage));
}

// From src/Messaging/0x007749E0_RimLoadedMessage_RimLoadedMessage.cpp
// FUNCTION: 0x007749E0
RimLoadedMessage::RimLoadedMessage()
{
}

// From src/Messaging/0x00774A40_RimLoadedMessage_InitType.cpp
// FUNCTION: 0x00774A40
void RimLoadedMessage::InitType()
{
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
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

// From
// src/Messaging/0x00774AA0_RimLoadedMessage_RimLoadedMessage_constRimLoadedMessage.cpp
// FUNCTION: 0x00774AA0
RimLoadedMessage::RimLoadedMessage(const RimLoadedMessage &other) : Messages::GameMessage(other), rimName(other.rimName)
{
}

// From src/Messaging/0x0077E420_RimLoadedMessage_Clone.cpp
// FUNCTION: 0x0077E420
void *RimLoadedMessage::Clone()
{
    return new RimLoadedMessage(*this);
}

// From src/Messaging/0x0077E490_RimLoadedMessage_GetName.cpp
// FUNCTION: 0x0077E490
void *RimLoadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimLoadedMessage");
    return &s_name;
}

Messages::ClassInfo RimUnloadedMessage::s_classInfo = {-1, 0};
unsigned int RimUnloadedMessage::GetType::s_guard;

// From src/Messaging/0x00774B10_RimUnloadedMessage_RimUnloadedMessage.cpp
// FUNCTION: 0x00774B10
RimUnloadedMessage::RimUnloadedMessage()
{
}

// From src/Messaging/0x00774B70_RimUnloadedMessage_InitType.cpp
// FUNCTION: 0x00774B70
void RimUnloadedMessage::InitType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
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

// From
// src/Messaging/0x00774BD0_RimUnloadedMessage_RimUnloadedMessage_constRimUnloadedMessage.cpp
// FUNCTION: 0x00774BD0
RimUnloadedMessage::RimUnloadedMessage(const RimUnloadedMessage &other) : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0077E500_RimUnloadedMessage_Clone.cpp
// FUNCTION: 0x0077E500
void *RimUnloadedMessage::Clone()
{
    return new RimUnloadedMessage(*this);
}

// From src/Messaging/0x0077E570_RimUnloadedMessage_GetName.cpp
// FUNCTION: 0x0077E570
void *RimUnloadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimUnloadedMessage");
    return &s_name;
}

Messages::ClassInfo CameraZoomInMessage::s_classInfo = {-1, 0};

unsigned int CameraZoomInMessage::GetType::s_guard;

// From src/Messaging/0x00774C40_CameraZoomInMessage_InitType.cpp
// FUNCTION: 0x00774C40
void CameraZoomInMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00774CA0_CameraZoomOutMessage_InitType.cpp
// FUNCTION: 0x00774CA0
void CameraZoomOutMessage::InitType()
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

// From
// src/Messaging/0x00774D00_PerformAbilityOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774D00
void PerformAbilityOnTargetUnderCursorMessage::InitType()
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

// From src/Messaging/0x0077E5E0_CameraZoomInMessage_Clone.cpp
// FUNCTION: 0x0077E5E0
void *CameraZoomInMessage::Clone()
{
    return new CameraZoomInMessage(*this);
}

// From src/Messaging/0x0077E650_CameraZoomInMessage_GetName.cpp
// FUNCTION: 0x0077E650
void *CameraZoomInMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"CameraZoomInMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomInMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomInMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomInMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomInMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CameraZoomInMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CancelAbilityTargetingMessage::s_classInfo = {-1, 0};
unsigned int CancelAbilityTargetingMessage::GetType::s_guard;

// From src/Messaging/0x00774D60_CancelAbilityTargetingMessage_GetType.cpp
// FUNCTION: 0x00774D60
void *CancelAbilityTargetingMessage::GetType()
{
    if ((CancelAbilityTargetingMessage::GetType::s_guard & 1) == 0)
    {
        CancelAbilityTargetingMessage::GetType::s_guard = CancelAbilityTargetingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774DA0_CancelAbilityTargetingMessage_InitType.cpp
// FUNCTION: 0x00774DA0
void CancelAbilityTargetingMessage::InitType()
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

// From src/Messaging/0x0077E880_CancelAbilityTargetingMessage_Clone.cpp
// FUNCTION: 0x0077E880
void *CancelAbilityTargetingMessage::Clone()
{
    return new CancelAbilityTargetingMessage(*this);
}

// From src/Messaging/0x0077E8F0_CancelAbilityTargetingMessage_GetName.cpp
// FUNCTION: 0x0077E8F0
void *CancelAbilityTargetingMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelAbilityTargetingMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CancelAbilityTargetingMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CancelAbilityTargetingMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CancelAbilityTargetingMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CancelAbilityTargetingMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard;

// From
// src/Messaging/0x00774E00_PerformSecondaryActionOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774E00
void *PerformSecondaryActionOnTargetUnderCursorMessage::GetType()
{
    if ((PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard =
            PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00774E40_PerformSecondaryActionOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774E40
void PerformSecondaryActionOnTargetUnderCursorMessage::InitType()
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

// From
// src/Messaging/0x0077E960_PerformSecondaryActionOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E960
void *PerformSecondaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformSecondaryActionOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0077E9D0_PerformSecondaryActionOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E9D0
void *PerformSecondaryActionOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PerformAbilityOnSelectedTargetMessage::s_classInfo = {-1, 0};
int PerformAbilityOnSelectedTargetMessage::GetType::s_guard;

// From
// src/Messaging/0x00774EA0_PerformAbilityOnSelectedTargetMessage_GetType.cpp
// FUNCTION: 0x00774EA0
void *PerformAbilityOnSelectedTargetMessage::GetType()
{
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard =
            PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00774EE0_PerformAbilityOnSelectedTargetMessage_InitType.cpp
// FUNCTION: 0x00774EE0
void PerformAbilityOnSelectedTargetMessage::InitType()
{
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard =
            PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077EA40_PerformAbilityOnSelectedTargetMessage_Clone.cpp
// FUNCTION: 0x0077EA40
void *PerformAbilityOnSelectedTargetMessage::Clone()
{
    return new PerformAbilityOnSelectedTargetMessage(*this);
}

// From
// src/Messaging/0x0077EAB0_PerformAbilityOnSelectedTargetMessage_GetName.cpp
// FUNCTION: 0x0077EAB0
void *PerformAbilityOnSelectedTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnSelectedTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityOnSelectedTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnSelectedTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnSelectedTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityOnSelectedTargetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PerformAbilityOnPlayerMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityOnPlayerMessage::GetType::s_guard;

// From src/Messaging/0x00774F40_PerformAbilityOnPlayerMessage_GetType.cpp
// FUNCTION: 0x00774F40
void *PerformAbilityOnPlayerMessage::GetType()
{
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774F80_PerformAbilityOnPlayerMessage_InitType.cpp
// FUNCTION: 0x00774F80
void PerformAbilityOnPlayerMessage::InitType()
{
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077EB20_PerformAbilityOnPlayerMessage_Clone.cpp
// FUNCTION: 0x0077EB20
void *PerformAbilityOnPlayerMessage::Clone()
{
    return new PerformAbilityOnPlayerMessage(*this);
}

// From src/Messaging/0x0077EB90_PerformAbilityOnPlayerMessage_GetName.cpp
// FUNCTION: 0x0077EB90
void *PerformAbilityOnPlayerMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnPlayerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityOnPlayerMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnPlayerMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnPlayerMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityOnPlayerMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void PerformAbilityOnPlayerMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&playerId);
}

Messages::ClassInfo DisplayFloatyMessage::s_classInfo = {-1, 0};
unsigned int DisplayFloatyMessage::GetType::s_guard;

// From src/Messaging/0x00774FE0_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x00774FE0
DisplayFloatyMessage::DisplayFloatyMessage() : objectId(0)
{
    style = 0;
    colour = 0;
    duration = 0.0f;
}

Messages::ClassInfo ShowFloatyMessage::s_classInfo = {-1, 0};

unsigned int ShowFloatyMessage::GetType::s_guard;

// From src/Messaging/0x00775050_ShowFloatyMessage_GetType.cpp
// FUNCTION: 0x00775050
void *ShowFloatyMessage::GetType()
{
    if ((ShowFloatyMessage::GetType::s_guard & 1) == 0)
    {
        ShowFloatyMessage::GetType::s_guard = ShowFloatyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775090_ShowFloatyMessage_InitType.cpp
// FUNCTION: 0x00775090
void ShowFloatyMessage::InitType()
{
    if ((ShowFloatyMessage::GetType::s_guard & 1) == 0)
    {
        ShowFloatyMessage::GetType::s_guard = ShowFloatyMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007750F0_HideFloatyMessage_GetType.cpp
// FUNCTION: 0x007750F0
void *HideFloatyMessage::GetType()
{
    if ((HideFloatyMessage::GetType::s_guard & 1) == 0)
    {
        HideFloatyMessage::GetType::s_guard = HideFloatyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775130_HideFloatyMessage_InitType.cpp
// FUNCTION: 0x00775130
void HideFloatyMessage::InitType()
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

// From src/Messaging/0x0077EC00_ShowFloatyMessage_Clone.cpp
// FUNCTION: 0x0077EC00
void *ShowFloatyMessage::Clone()
{
    ShowFloatyMessage *p = new ShowFloatyMessage(*this);
    return p;
}

// From src/Messaging/0x0077EC70_ShowFloatyMessage_GetName.cpp
// FUNCTION: 0x0077EC70
void *ShowFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowFloatyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowFloatyMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowFloatyMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowFloatyMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowFloatyMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowFloatyMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&floatyId);
}

Messages::ClassInfo ShowAllFloatiesMessage::s_classInfo = {-1, 0};
int ShowAllFloatiesMessage::GetType::s_guard;

// From src/Messaging/0x00775190_ShowAllFloatiesMessage_GetType.cpp
// FUNCTION: 0x00775190
void *ShowAllFloatiesMessage::GetType()
{
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007751D0_ShowAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x007751D0
void ShowAllFloatiesMessage::InitType()
{
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077EDC0_ShowAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EDC0
void *ShowAllFloatiesMessage::Clone()
{
    return new ShowAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EE30_ShowAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EE30
void *ShowAllFloatiesMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAllFloatiesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowAllFloatiesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void ShowAllFloatiesMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllFloatiesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllFloatiesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowAllFloatiesMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowAllFloatiesMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&showFloaties);
}

Messages::ClassInfo HideAllFloatiesMessage::s_classInfo = {-1, 0};
unsigned int HideAllFloatiesMessage::GetType::s_guard;

// From src/Messaging/0x00775230_HideAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x00775230
void HideAllFloatiesMessage::InitType()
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

// From src/Messaging/0x0077EEA0_HideAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EEA0
void *HideAllFloatiesMessage::Clone()
{
    return new HideAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EF10_HideAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EF10
void *HideAllFloatiesMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAllFloatiesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideAllFloatiesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAllFloatiesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAllFloatiesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideAllFloatiesMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SkipCutsceneMessage::s_classInfo = {-1, 0};
unsigned int SkipCutsceneMessage::GetType::s_guard;

// From src/Messaging/0x00775290_SkipCutsceneMessage_GetType.cpp
// FUNCTION: 0x00775290
void *SkipCutsceneMessage::GetType()
{
    if ((SkipCutsceneMessage::GetType::s_guard & 1) == 0)
    {
        SkipCutsceneMessage::GetType::s_guard = SkipCutsceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007752D0_SkipCutsceneMessage_InitType.cpp
// FUNCTION: 0x007752D0
void SkipCutsceneMessage::InitType()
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

// From src/Messaging/0x0077EF80_SkipCutsceneMessage_Clone.cpp
// FUNCTION: 0x0077EF80
void *SkipCutsceneMessage::Clone()
{
    return new SkipCutsceneMessage(*this);
}

// From src/Messaging/0x0077EFF0_SkipCutsceneMessage_GetName.cpp
// FUNCTION: 0x0077EFF0
void *SkipCutsceneMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipCutsceneMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipCutsceneMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipCutsceneMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipCutsceneMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipCutsceneMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SkipCutsceneMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SkipMovieMessage::s_classInfo = {-1, 0};

unsigned int SkipMovieMessage::GetType::s_guard;

// From src/Messaging/0x00775330_SkipMovieMessage_InitType.cpp
// FUNCTION: 0x00775330
void SkipMovieMessage::InitType()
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

// From src/Messaging/0x00775390_ShutDownToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775390
void ShutDownToStartMenuMessage::InitType()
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

// From src/Messaging/0x0077F060_SkipMovieMessage_Clone.cpp
// FUNCTION: 0x0077F060
void *SkipMovieMessage::Clone()
{
    return new SkipMovieMessage(*this);
}

// From src/Messaging/0x0077F0D0_SkipMovieMessage_GetName.cpp
// FUNCTION: 0x0077F0D0
void *SkipMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipMovieMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipMovieMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipMovieMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipMovieMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipMovieMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SkipMovieMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo LeftThumbstickMessage::s_classInfo = {-1, 0};

unsigned int LeftThumbstickMessage::GetType::s_guard;

// From src/Messaging/0x007753F0_LeftThumbstickMessage_GetType.cpp
// FUNCTION: 0x007753F0
void *LeftThumbstickMessage::GetType()
{
    if ((LeftThumbstickMessage::GetType::s_guard & 1) == 0)
    {
        LeftThumbstickMessage::GetType::s_guard = LeftThumbstickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775430_LeftThumbstickMessage_InitType.cpp
// FUNCTION: 0x00775430
void LeftThumbstickMessage::InitType()
{
    if ((LeftThumbstickMessage::GetType::s_guard & 1) == 0)
    {
        LeftThumbstickMessage::GetType::s_guard = LeftThumbstickMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00775490_RightThumbstickMessage_GetType.cpp
// FUNCTION: 0x00775490
void *RightThumbstickMessage::GetType()
{
    if ((RightThumbstickMessage::GetType::s_guard & 1) == 0)
    {
        RightThumbstickMessage::GetType::s_guard = RightThumbstickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007754D0_RightThumbstickMessage_InitType.cpp
// FUNCTION: 0x007754D0
void RightThumbstickMessage::InitType()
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

// From src/Messaging/0x0077F220_LeftThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F220
void *LeftThumbstickMessage::Clone()
{
    return new LeftThumbstickMessage(*this);
}

// From src/Messaging/0x0077F290_LeftThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F290
void *LeftThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"LeftThumbstickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LeftThumbstickMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LeftThumbstickMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LeftThumbstickMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LeftThumbstickMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo TeleportPlayerMessage::s_classInfo = {-1, 0};
unsigned int TeleportPlayerMessage::GetType::s_guard;

// From src/Messaging/0x00775530_TeleportPlayerMessage_GetType.cpp
// FUNCTION: 0x00775530
void *TeleportPlayerMessage::GetType()
{
    if ((TeleportPlayerMessage::GetType::s_guard & 1) == 0)
    {
        TeleportPlayerMessage::GetType::s_guard = TeleportPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775570_TeleportPlayerMessage_InitType.cpp
// FUNCTION: 0x00775570
void TeleportPlayerMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x0077F3E0_TeleportPlayerMessage_Clone.cpp
// FUNCTION: 0x0077F3E0
void *TeleportPlayerMessage::Clone()
{
    return new TeleportPlayerMessage(*this);
}

// From src/Messaging/0x0077F450_TeleportPlayerMessage_GetName.cpp
// FUNCTION: 0x0077F450
void *TeleportPlayerMessage::GetName()
{
    static ECBase::ECString s_name(L"TeleportPlayerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TeleportPlayerMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TeleportPlayerMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TeleportPlayerMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TeleportPlayerMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void TeleportPlayerMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo DeathResurrectPartyMessage::s_classInfo = {-1, 0};
unsigned int DeathResurrectPartyMessage::GetType::s_guard;

// From src/Messaging/0x007755D0_DeathResurrectPartyMessage_GetType.cpp
// FUNCTION: 0x007755D0
void *DeathResurrectPartyMessage::GetType()
{
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0)
    {
        DeathResurrectPartyMessage::GetType::s_guard = DeathResurrectPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775610_DeathResurrectPartyMessage_InitType.cpp
// FUNCTION: 0x00775610
void DeathResurrectPartyMessage::InitType()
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

// From src/Messaging/0x0077F4C0_DeathResurrectPartyMessage_Clone.cpp
// FUNCTION: 0x0077F4C0
void *DeathResurrectPartyMessage::Clone()
{
    return new DeathResurrectPartyMessage(*this);
}

// From src/Messaging/0x0077F530_DeathResurrectPartyMessage_GetName.cpp
// FUNCTION: 0x0077F530
void *DeathResurrectPartyMessage::GetName()
{
    static ECBase::ECString s_name(L"DeathResurrectPartyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeathResurrectPartyMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeathResurrectPartyMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeathResurrectPartyMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeathResurrectPartyMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DeathResurrectPartyMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ExitToStartMenuMessage::s_classInfo = {-1, 0};
unsigned int ExitToStartMenuMessage::GetType::s_guard;

// From src/Messaging/0x00775670_ExitToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775670
void ExitToStartMenuMessage::InitType()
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

// From src/Messaging/0x0077F5A0_ExitToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F5A0
void *ExitToStartMenuMessage::Clone()
{
    return new ExitToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F610_ExitToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F610
void *ExitToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ExitToStartMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitToStartMenuMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitToStartMenuMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitToStartMenuMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitToStartMenuMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ExitToStartMenuMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SetClientOptionMessage::s_classInfo = {-1, 0};
unsigned int SetClientOptionMessage::GetType::s_guard;

// From
// src/Messaging/0x007756D0_SetClientOptionMessage_SetClientOptionMessage.cpp
// FUNCTION: 0x007756D0
SetClientOptionMessage::SetClientOptionMessage()
{
}

// From src/Messaging/0x00775740_SetClientOptionMessage_InitType.cpp
// FUNCTION: 0x00775740
void SetClientOptionMessage::InitType()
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

// From src/Messaging/0x007757A0_SetClientOptionMessage_Read.cpp
// FUNCTION: 0x007757A0
void SetClientOptionMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadString(&this->name);
    ((Messages::DataStream *)stream)->ReadString(&this->value);
}

// From
// src/Messaging/0x007757D0_SetClientOptionMessage_SetClientOptionMessage_constSetClientOptionMessage.cpp
// FUNCTION: 0x007757D0
SetClientOptionMessage::SetClientOptionMessage(const SetClientOptionMessage &other)
    : Messages::GameMessage(other), name(other.name), value(other.value)
{
}

// From
// src/Messaging/0x00775850_SetClientOptionMessage_SetClientOptionMessage.cpp
// The constructors store the vftable; the original destructor omits that store.
class __declspec(novtable) SetClientOptionMessage;

// FUNCTION: 0x00775850
SetClientOptionMessage::~SetClientOptionMessage()
{
}

// From src/Messaging/0x0077F680_SetClientOptionMessage_Clone.cpp
// FUNCTION: 0x0077F680
void *SetClientOptionMessage::Clone()
{
    return new SetClientOptionMessage(*this);
}

// From src/Messaging/0x0077F6F0_SetClientOptionMessage_GetName.cpp
// FUNCTION: 0x0077F6F0
void *SetClientOptionMessage::GetName()
{
    static ECBase::ECString s_name(L"SetClientOptionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetClientOptionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetClientOptionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetClientOptionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetClientOptionMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo RestoreDefaultsMessage::s_classInfo = {-1, 0};
unsigned int RestoreDefaultsMessage::GetType::s_guard;

// From src/Messaging/0x007758C0_RestoreDefaultsMessage_InitType.cpp
// FUNCTION: 0x007758C0
void RestoreDefaultsMessage::InitType()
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

// From src/Messaging/0x0077F780_RestoreDefaultsMessage_Clone.cpp
// FUNCTION: 0x0077F780
void *RestoreDefaultsMessage::Clone()
{
    return new RestoreDefaultsMessage(*this);
}

// From src/Messaging/0x0077F7F0_RestoreDefaultsMessage_GetName.cpp
// FUNCTION: 0x0077F7F0
void *RestoreDefaultsMessage::GetName()
{
    static ECBase::ECString s_name(L"RestoreDefaultsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RestoreDefaultsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void RestoreDefaultsMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RestoreDefaultsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RestoreDefaultsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RestoreDefaultsMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RestoreDefaultsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&tabIndex);
}

Messages::ClassInfo CharGenGoBackMessage::s_classInfo = {-1, 0};
unsigned int CharGenGoBackMessage::GetType::s_guard;

// From src/Messaging/0x00775920_CharGenGoBackMessage_GetType.cpp
// FUNCTION: 0x00775920
void *CharGenGoBackMessage::GetType()
{
    if ((CharGenGoBackMessage::GetType::s_guard & 1) == 0)
    {
        CharGenGoBackMessage::GetType::s_guard = CharGenGoBackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775960_CharGenGoBackMessage_InitType.cpp
// FUNCTION: 0x00775960
void CharGenGoBackMessage::InitType()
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

// From src/Messaging/0x0077F860_CharGenGoBackMessage_Clone.cpp
// FUNCTION: 0x0077F860
void *CharGenGoBackMessage::Clone()
{
    return new CharGenGoBackMessage(*this);
}

// From src/Messaging/0x0077F8D0_CharGenGoBackMessage_GetName.cpp
// FUNCTION: 0x0077F8D0
void *CharGenGoBackMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenGoBackMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenGoBackMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenGoBackMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenGoBackMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenGoBackMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo HideAbilityHeaderMessage::s_classInfo = {-1, 0};
unsigned int HideAbilityHeaderMessage::GetType::s_guard;

// From src/Messaging/0x007759C0_HideAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x007759C0
void HideAbilityHeaderMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00775A20
void HideAbilityHeaderMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt16(&abilityHeaderId);
    input->ReadUInt8(&abilityType);
}

// From src/Messaging/0x0077F940_HideAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077F940
void *HideAbilityHeaderMessage::Clone()
{
    return new HideAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077F9B0_HideAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077F9B0
void *HideAbilityHeaderMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAbilityHeaderMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideAbilityHeaderMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAbilityHeaderMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAbilityHeaderMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideAbilityHeaderMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ShowAbilityHeaderMessage::s_classInfo = {-1, 0};
unsigned int ShowAbilityHeaderMessage::GetType::s_guard;

// From src/Messaging/0x00775A50_ShowAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x00775A50
void *ShowAbilityHeaderMessage::GetType()
{
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        ShowAbilityHeaderMessage::GetType::s_guard = ShowAbilityHeaderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775A90_ShowAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x00775A90
void ShowAbilityHeaderMessage::InitType()
{
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        ShowAbilityHeaderMessage::GetType::s_guard = ShowAbilityHeaderMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077FA20_ShowAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077FA20
void *ShowAbilityHeaderMessage::Clone()
{
    return new ShowAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077FA90_ShowAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077FA90
void *ShowAbilityHeaderMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAbilityHeaderMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowAbilityHeaderMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAbilityHeaderMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAbilityHeaderMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowAbilityHeaderMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00775A20
void ShowAbilityHeaderMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt16(&abilityHeaderId);
    input->ReadUInt8(&abilityType);
}

Messages::ClassInfo ShowAllGuiLabelsMessage::s_classInfo = {-1, 0};
unsigned int ShowAllGuiLabelsMessage::GetType::s_guard;

// From src/Messaging/0x00775AF0_ShowAllGuiLabelsMessage_GetType.cpp
// FUNCTION: 0x00775AF0
void *ShowAllGuiLabelsMessage::GetType()
{
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllGuiLabelsMessage::GetType::s_guard = ShowAllGuiLabelsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775B30_ShowAllGuiLabelsMessage_InitType.cpp
// FUNCTION: 0x00775B30
void ShowAllGuiLabelsMessage::InitType()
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

// From src/Messaging/0x0077FB00_ShowAllGuiLabelsMessage_Clone.cpp
// FUNCTION: 0x0077FB00
void *ShowAllGuiLabelsMessage::Clone()
{
    return new ShowAllGuiLabelsMessage(*this);
}

// From src/Messaging/0x0077FB70_ShowAllGuiLabelsMessage_GetName.cpp
// FUNCTION: 0x0077FB70
void *ShowAllGuiLabelsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAllGuiLabelsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowAllGuiLabelsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllGuiLabelsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllGuiLabelsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowAllGuiLabelsMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ShowAllGuiLabelsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&showLabels);
}

Messages::ClassInfo RawInputMessage::s_classInfo = {-1, 0};
unsigned int RawInputMessage::GetType::s_guard;

void *operator new(unsigned int size);

// From src/Messaging/0x00775BB0_RawInputMessage_GetType.cpp
// FUNCTION: 0x00775BB0
void *RawInputMessage::GetType()
{
    if ((RawInputMessage::GetType::s_guard & 1) == 0)
    {
        RawInputMessage::GetType::s_guard = RawInputMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775BF0_RawInputMessage_InitType.cpp
// FUNCTION: 0x00775BF0
void RawInputMessage::InitType()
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
    if ((int)s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077FBE0_RawInputMessage_Clone.cpp
// FUNCTION: 0x0077FBE0
void *RawInputMessage::Clone()
{
    return new RawInputMessage(*this);
}

// From src/Messaging/0x0077FC50_RawInputMessage_GetName.cpp
// FUNCTION: 0x0077FC50
void *RawInputMessage::GetName()
{
    static ECBase::ECString s_name(L"RawInputMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RawInputMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RawInputMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RawInputMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RawInputMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void RawInputMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&inputWord);
}

Messages::ClassInfo EnableKeyRemappingMessage::s_classInfo = {-1, 0};
unsigned int EnableKeyRemappingMessage::GetType::s_guard;

// From
// src/Messaging/0x00775C50_EnableKeyRemappingMessage_EnableKeyRemappingMessage.cpp
// FUNCTION: 0x00775C50
EnableKeyRemappingMessage::EnableKeyRemappingMessage()
{
    bindingSlot = 0;
}

// From src/Messaging/0x00775CB0_EnableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775CB0
void *EnableKeyRemappingMessage::GetType()
{
    if ((EnableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        EnableKeyRemappingMessage::GetType::s_guard = EnableKeyRemappingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775CF0_EnableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775CF0
void EnableKeyRemappingMessage::InitType()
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
    if ((int)s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x00775D80_EnableKeyRemappingMessage_EnableKeyRemappingMessage_constEnableKeyRemappingMessa.cpp
// FUNCTION: 0x00775D80
EnableKeyRemappingMessage::EnableKeyRemappingMessage(const EnableKeyRemappingMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
    bindingSlot = other.bindingSlot;
}

// From src/Messaging/0x0077FCC0_EnableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FCC0
void *EnableKeyRemappingMessage::Clone()
{
    return new EnableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FD30_EnableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FD30
void *EnableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"EnableKeyRemappingMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableKeyRemappingMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableKeyRemappingMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableKeyRemappingMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void EnableKeyRemappingMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00775D50
void EnableKeyRemappingMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&name);
    input->ReadUInt32(&bindingSlot);
}

Messages::ClassInfo AreaTransitionMessage::s_classInfo = {-1, 0};
unsigned int AreaTransitionMessage::GetType::s_guard;

// FUNCTION: 0x00775D50
void AreaTransitionMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&fromAreaTag);
    input->ReadUInt32(&toPinIndex);
}

Messages::ClassInfo DisableKeyRemappingMessage::s_classInfo = {-1, 0};
unsigned int DisableKeyRemappingMessage::GetType::s_guard;

// From src/Messaging/0x00775DF0_DisableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775DF0
void *DisableKeyRemappingMessage::GetType()
{
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        DisableKeyRemappingMessage::GetType::s_guard = DisableKeyRemappingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775E30_DisableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775E30
void DisableKeyRemappingMessage::InitType()
{
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        DisableKeyRemappingMessage::GetType::s_guard = DisableKeyRemappingMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077FDA0_DisableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FDA0
void *DisableKeyRemappingMessage::Clone()
{
    return new DisableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FE10_DisableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FE10
void *DisableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"DisableKeyRemappingMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableKeyRemappingMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableKeyRemappingMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableKeyRemappingMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisableKeyRemappingMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SubmitPartyChangesMessage::s_classInfo = {-1, 0};

unsigned int SubmitPartyChangesMessage::GetType::s_guard;

// From src/Messaging/0x00775E90_SubmitPartyChangesMessage_InitType.cpp
// FUNCTION: 0x00775E90
void SubmitPartyChangesMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00775EF0_ClearPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00775EF0
void ClearPartyPickerMessage::InitType()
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

// From src/Messaging/0x0077FE80_SubmitPartyChangesMessage_Clone.cpp
// FUNCTION: 0x0077FE80
void *SubmitPartyChangesMessage::Clone()
{
    return new SubmitPartyChangesMessage(*this);
}

// From src/Messaging/0x0077FEF0_SubmitPartyChangesMessage_GetName.cpp
// FUNCTION: 0x0077FEF0
void *SubmitPartyChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"SubmitPartyChangesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SubmitPartyChangesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SubmitPartyChangesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SubmitPartyChangesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SubmitPartyChangesMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo OpenConsoleMessage::s_classInfo = {-1, 0};

unsigned int OpenConsoleMessage::GetType::s_guard;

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

// From src/Messaging/0x0077C3A0_RefreshHeroesForImportMessage_Clone.cpp
// FUNCTION: 0x0077C3A0
void *RefreshHeroesForImportMessage::Clone()
{
    return new RefreshHeroesForImportMessage(*this);
}

// From src/Messaging/0x0077C410_RefreshHeroesForImportMessage_GetName.cpp
// FUNCTION: 0x0077C410
void *RefreshHeroesForImportMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesForImportMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesForImportMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesForImportMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesForImportMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshHeroesForImportMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x0077C480_SelectHeroMessage_Clone.cpp
// FUNCTION: 0x0077C480
void *SelectHeroMessage::Clone()
{
    return new SelectHeroMessage(*this);
}

// From src/Messaging/0x0077C4F0_SelectHeroMessage_GetName.cpp
// FUNCTION: 0x0077C4F0
void *SelectHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectHeroMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHeroMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHeroMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectHeroMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SelectHeroMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&heroIndex);
}

Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo = {-1, 0};

unsigned int RefreshCreditEntriesMessage::GetType::s_guard;

// From src/Messaging/0x0077E260_RefreshCreditEntriesMessage_Clone.cpp
// FUNCTION: 0x0077E260
void *RefreshCreditEntriesMessage::Clone()
{
    return new RefreshCreditEntriesMessage(*this);
}

// From src/Messaging/0x0077E2D0_RefreshCreditEntriesMessage_GetName.cpp
// FUNCTION: 0x0077E2D0
void *RefreshCreditEntriesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshCreditEntriesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshCreditEntriesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshCreditEntriesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshCreditEntriesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshCreditEntriesMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ShowCreditsMessage::s_classInfo = {-1, 0};
unsigned int ShowCreditsMessage::GetType::s_guard;

// From src/Messaging/0x0077E340_ShowCreditsMessage_Clone.cpp
// FUNCTION: 0x0077E340
void *ShowCreditsMessage::Clone()
{
    return new ShowCreditsMessage(*this);
}

// From src/Messaging/0x0077E3B0_ShowCreditsMessage_GetName.cpp
// FUNCTION: 0x0077E3B0
void *ShowCreditsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCreditsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowCreditsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCreditsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCreditsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowCreditsMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowCreditsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&creditsFileIndex);
}

Messages::ClassInfo CameraZoomOutMessage::s_classInfo = {-1, 0};
unsigned int CameraZoomOutMessage::GetType::s_guard;

// From src/Messaging/0x0077E6C0_CameraZoomOutMessage_Clone.cpp
// FUNCTION: 0x0077E6C0
void *CameraZoomOutMessage::Clone()
{
    return new CameraZoomOutMessage(*this);
}

// From src/Messaging/0x0077E730_CameraZoomOutMessage_GetName.cpp
// FUNCTION: 0x0077E730
void *CameraZoomOutMessage::GetName()
{
    static ECBase::ECString s_name(L"CameraZoomOutMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomOutMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomOutMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomOutMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CameraZoomOutMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo PerformAbilityOnTargetUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard;

// From
// src/Messaging/0x0077E7A0_PerformAbilityOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E7A0
void *PerformAbilityOnTargetUnderCursorMessage::Clone()
{
    return new PerformAbilityOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0077E810_PerformAbilityOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E810
void *PerformAbilityOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnTargetUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityOnTargetUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnTargetUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnTargetUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityOnTargetUnderCursorMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo HideFloatyMessage::s_classInfo = {-1, 0};
unsigned int HideFloatyMessage::GetType::s_guard;

// From src/Messaging/0x0077ECE0_HideFloatyMessage_Clone.cpp
// FUNCTION: 0x0077ECE0
void *HideFloatyMessage::Clone()
{
    return new HideFloatyMessage(*this);
}

// From src/Messaging/0x0077ED50_HideFloatyMessage_GetName.cpp
// FUNCTION: 0x0077ED50
void *HideFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFloatyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFloatyMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFloatyMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFloatyMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFloatyMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideFloatyMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ShutDownToStartMenuMessage::s_classInfo = {-1, 0};
unsigned int ShutDownToStartMenuMessage::GetType::s_guard;

// From src/Messaging/0x0077F140_ShutDownToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F140
void *ShutDownToStartMenuMessage::Clone()
{
    return new ShutDownToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F1B0_ShutDownToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F1B0
void *ShutDownToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ShutDownToStartMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShutDownToStartMenuMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShutDownToStartMenuMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShutDownToStartMenuMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShutDownToStartMenuMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo RightThumbstickMessage::s_classInfo = {-1, 0};
unsigned int RightThumbstickMessage::GetType::s_guard;

// From src/Messaging/0x0077F300_RightThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F300
void *RightThumbstickMessage::Clone()
{
    return new RightThumbstickMessage(*this);
}

// From src/Messaging/0x0077F370_RightThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F370
void *RightThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"RightThumbstickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RightThumbstickMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RightThumbstickMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RightThumbstickMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RightThumbstickMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RightThumbstickMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ClearPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ClearPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x0077FF60_ClearPartyPickerMessage_Clone.cpp
// FUNCTION: 0x0077FF60
void *ClearPartyPickerMessage::Clone()
{
    return new ClearPartyPickerMessage(*this);
}

// From src/Messaging/0x0077FFD0_ClearPartyPickerMessage_GetName.cpp
// FUNCTION: 0x0077FFD0
void *ClearPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearPartyPickerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearPartyPickerMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearPartyPickerMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearPartyPickerMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearPartyPickerMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ClearPartyPickerMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo SelectPartyMemberIndexMessage::s_classInfo = {-1, 0};

unsigned int SelectPartyMemberIndexMessage::GetType::s_guard;

extern "C" int atexit(void(__cdecl *func)(void));

void FUN_00AD7FC0();

int __cdecl atexit(void(__cdecl *func)(void));

__forceinline void LinkGameMessageParent()
{
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

Messages::ClassInfo PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo = {-1, 0};

unsigned int PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard;

void FUN_00AD8230();

// namespace

// namespace

Messages::ClassInfo EnableObjectGlowMessage::s_classInfo = {-1, 0};

unsigned int EnableObjectGlowMessage::GetType::s_guard;

Messages::ClassInfo DisableObjectGlowMessage::s_classInfo = {-1, 0};

unsigned int DisableObjectGlowMessage::GetType::s_guard;

void *operator new(unsigned int size);

Messages::ClassInfo ExitPartyPickerMessage::s_classInfo = {-1, 0};

unsigned int ExitPartyPickerMessage::GetType::s_guard;

Messages::ClassInfo UnselectPartyMemberMessage::s_classInfo = {-1, 0};

unsigned int UnselectPartyMemberMessage::GetType::s_guard;

class MessageStream
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void ReadField(void *field);
};

// From src/Messaging/0x00775FF0_PerformAbilityMessage_Create.cpp
// FUNCTION: 0x00775FF0
void *PerformAbilityMessage::Create()
{
    return new PerformAbilityMessage();
}

// From src/Messaging/0x00776070_GiftItemMessage_Create.cpp
// FUNCTION: 0x00776070
void *GiftItemMessage::Create()
{
    return new GiftItemMessage();
}

// From src/Messaging/0x007760F0_RequestTargetMessage_Create.cpp
// FUNCTION: 0x007760F0
void *RequestTargetMessage::Create()
{
    return new RequestTargetMessage();
}

// From src/Messaging/0x00776170_SkipDialogMessage_Create.cpp
// FUNCTION: 0x00776170
Messages::Message *SkipDialogMessage::Create()
{
    return new SkipDialogMessage();
}

// From src/Messaging/0x007761D0_SelectResponseMessage_Create.cpp
// FUNCTION: 0x007761D0
void *SelectResponseMessage::Create()
{
    SelectResponseMessage *p = new SelectResponseMessage();
    return p;
}

// From src/Messaging/0x00776250_SelectCharacterMessage_Create.cpp
// FUNCTION: 0x00776250
void *SelectCharacterMessage::Create(void)
{
    return new SelectCharacterMessage();
}

// From src/Messaging/0x007762D0_SelectNextCharacterMessage_Create.cpp
// FUNCTION: 0x007762D0
void *SelectNextCharacterMessage::Create()
{
    return new SelectNextCharacterMessage();
}

// From src/Messaging/0x00776330_SelectPreviousCharacterMessage_Create.cpp
// FUNCTION: 0x00776330
void *SelectPreviousCharacterMessage::Create()
{
    return new SelectPreviousCharacterMessage();
}

// From src/Messaging/0x00776390_SelectPartyMemberIndexMessage_Create.cpp
// FUNCTION: 0x00776390
void *SelectPartyMemberIndexMessage::Create()
{
    SelectPartyMemberIndexMessage *p = new SelectPartyMemberIndexMessage();
    if (p)
    {
        p->partyMemberIndex = 0;
        p->toggleSelection = false;
    }
    return p;
}

// From src/Messaging/0x00776410_ToggleFullPartySelectMessage_Create.cpp
// FUNCTION: 0x00776410
Messages::Message *ToggleFullPartySelectMessage::Create()
{
    return new ToggleFullPartySelectMessage();
}

// From src/Messaging/0x00776470_ToggleHoldPartyMessage_Create.cpp
// FUNCTION: 0x00776470
void *ToggleHoldPartyMessage::Create()
{
    return new ToggleHoldPartyMessage();
}

// From src/Messaging/0x007764D0_SelectPartyMemberUnderCursorMessage_Create.cpp
// FUNCTION: 0x007764D0
void *SelectPartyMemberUnderCursorMessage::Create()
{
    return new SelectPartyMemberUnderCursorMessage();
}

// From src/Messaging/0x00776550_SelectHostileUnderCursorMessage_Create.cpp
// FUNCTION: 0x00776550
void *SelectHostileUnderCursorMessage::Create()
{
    return new SelectHostileUnderCursorMessage();
}

// From src/Messaging/0x007765B0_ShowPartyPickerMessage_Create.cpp
// FUNCTION: 0x007765B0
void *ShowPartyPickerMessage::Create()
{
    return new ShowPartyPickerMessage();
}

// From src/Messaging/0x00776610_CenterOnMainPartyMemberMessage_Create.cpp
// FUNCTION: 0x00776610
Messages::Message *CenterOnMainPartyMemberMessage::Create()
{
    return new CenterOnMainPartyMemberMessage();
}

// From src/Messaging/0x00776670_CenterOnObjectUnderCursorMessage_Create.cpp
// FUNCTION: 0x00776670
Messages::Message *CenterOnObjectUnderCursorMessage::Create()
{
    return new CenterOnObjectUnderCursorMessage();
}

// From src/Messaging/0x007766D0_CenterOnObjectMessage_Create.cpp
// FUNCTION: 0x007766D0
void *CenterOnObjectMessage::Create()
{
    return new CenterOnObjectMessage();
}

// From src/Messaging/0x00776750_SetGameModeMessage_Create.cpp
// FUNCTION: 0x00776750
void *SetGameModeMessage::Create()
{
    return new SetGameModeMessage();
}

// From src/Messaging/0x007767D0_AcceptChantersQuestMessage_Create.cpp
// FUNCTION: 0x007767D0
void *AcceptChantersQuestMessage::Create()
{
    return new AcceptChantersQuestMessage();
}

// From src/Messaging/0x00776850_ClearChanterBoardMessage_Create.cpp
// FUNCTION: 0x00776850
void *ClearChanterBoardMessage::Create()
{
    return new ClearChanterBoardMessage();
}

// From src/Messaging/0x007768B0_ApplyPartyPickerChangesMessage_Create.cpp
// FUNCTION: 0x007768B0
void *ApplyPartyPickerChangesMessage::Create()
{
    return new ApplyPartyPickerChangesMessage();
}

// From src/Messaging/0x00776910_WorldMapClosedMessage_Create.cpp
// FUNCTION: 0x00776910
void *WorldMapClosedMessage::Create()
{
    return new WorldMapClosedMessage();
}

// From src/Messaging/0x00776990_WorldMapSwapMapsMessage_Create.cpp
// FUNCTION: 0x00776990
Messages::Message *WorldMapSwapMapsMessage::Create()
{
    return new WorldMapSwapMapsMessage();
}

// From src/Messaging/0x007769F0_MakeDonationMessage_Create.cpp
// FUNCTION: 0x007769F0
void *MakeDonationMessage::Create()
{
    return new MakeDonationMessage();
}

// From src/Messaging/0x00776A70_MarkCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776A70
void *MarkCodexAsReadMessage::Create()
{
    return new MarkCodexAsReadMessage();
}

// From src/Messaging/0x00776AE0_MarkAllCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776AE0
void *MarkAllCodexAsReadMessage::Create()
{
    return new MarkAllCodexAsReadMessage();
}

// From src/Messaging/0x00776B40_PerformDefaultActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776B40
void *PerformDefaultActionOnTargetMessage::Create()
{
    return new PerformDefaultActionOnTargetMessage();
}

// From
// src/Messaging/0x00776BA0_PerformSecondaryActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776BA0
void *PerformSecondaryActionOnTargetMessage::Create()
{
    return new PerformSecondaryActionOnTargetMessage();
}

// From src/Messaging/0x00776C00_PreMoveCharacterToLocationMessage_Create.cpp
// FUNCTION: 0x00776C00
Messages::Message *PreMoveCharacterToLocationMessage::Create()
{
    return new PreMoveCharacterToLocationMessage();
}

// From src/Messaging/0x00776C60_MoveCharacterToLocationMessage_Create.cpp
// FUNCTION: 0x00776C60
void *MoveCharacterToLocationMessage::Create()
{
    return new MoveCharacterToLocationMessage();
}

// From src/Messaging/0x00776CC0_ToggleRunWalkMessage_Create.cpp
// FUNCTION: 0x00776CC0
void *ToggleRunWalkMessage::Create()
{
    return new ToggleRunWalkMessage();
}

// From src/Messaging/0x00776D20_ToggleTacticalCameraMessage_Create.cpp
// FUNCTION: 0x00776D20
void *ToggleTacticalCameraMessage::Create()
{
    return new ToggleTacticalCameraMessage();
}

// From src/Messaging/0x00776D80_FocusCameraOnObject_Create.cpp
// FUNCTION: 0x00776D80
void *FocusCameraOnObject::Create()
{
    return new FocusCameraOnObject();
}

// From src/Messaging/0x00776E00_CursorMovedMessage_Create.cpp
// FUNCTION: 0x00776E00
Messages::Message *CursorMovedMessage::Create()
{
    return new CursorMovedMessage();
}

// From src/Messaging/0x00776E60_GUICursorLeftButtonDownMessage_Create.cpp
// FUNCTION: 0x00776E60
void *GUICursorLeftButtonDownMessage::Create()
{
    return new GUICursorLeftButtonDownMessage();
}

// From src/Messaging/0x00776EC0_GUICursorLeftButtonUpMessage_Create.cpp
// FUNCTION: 0x00776EC0
Messages::Message *GUICursorLeftButtonUpMessage::Create()
{
    return new GUICursorLeftButtonUpMessage();
}

// From src/Messaging/0x00776F20_GUICursorLeftButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00776F20
Messages::Message *GUICursorLeftButtonDblClickMessage::Create()
{
    return new GUICursorLeftButtonDblClickMessage();
}

// From src/Messaging/0x00776F80_GUICursorMiddleButtonDownMessage_Create.cpp
// FUNCTION: 0x00776F80
Messages::Message *GUICursorMiddleButtonDownMessage::Create()
{
    return new GUICursorMiddleButtonDownMessage();
}

// From src/Messaging/0x00776FE0_GUICursorMiddleButtonUpMessage_Create.cpp
// FUNCTION: 0x00776FE0
void *GUICursorMiddleButtonUpMessage::Create()
{
    return new GUICursorMiddleButtonUpMessage();
}

// From src/Messaging/0x00777040_GUICursorMiddleButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777040
Messages::Message *GUICursorMiddleButtonDblClickMessage::Create()
{
    return new GUICursorMiddleButtonDblClickMessage();
}

// From src/Messaging/0x007770A0_GUICursorRightButtonDownMessage_Create.cpp
// FUNCTION: 0x007770A0
void *GUICursorRightButtonDownMessage::Create()
{
    return new GUICursorRightButtonDownMessage();
}

// From src/Messaging/0x00777100_GUICursorRightButtonUpMessage_Create.cpp
// FUNCTION: 0x00777100
void *GUICursorRightButtonUpMessage::Create()
{
    return new GUICursorRightButtonUpMessage();
}

// From src/Messaging/0x00777160_GUICursorRightButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777160
void *GUICursorRightButtonDblClickMessage::Create()
{
    return new GUICursorRightButtonDblClickMessage();
}

// From src/Messaging/0x007771C0_GUICursorMovedMessage_Create.cpp
// FUNCTION: 0x007771C0
void *GUICursorMovedMessage::Create()
{
    return new GUICursorMovedMessage();
}

// From src/Messaging/0x00777220_GUICursorScrollUpMessage_Create.cpp
// FUNCTION: 0x00777220
Messages::Message *GUICursorScrollUpMessage::Create()
{
    return new GUICursorScrollUpMessage();
}

// From src/Messaging/0x00777280_GUICursorScrollDownMessage_Create.cpp
// FUNCTION: 0x00777280
void *GUICursorScrollDownMessage::Create()
{
    return new GUICursorScrollDownMessage();
}

// From src/Messaging/0x007772E0_ActivateLinearTargetModeMessage_Create.cpp
// FUNCTION: 0x007772E0
Messages::Message *ActivateLinearTargetModeMessage::Create()
{
    return new ActivateLinearTargetModeMessage();
}

// From src/Messaging/0x00777340_ActivateAnalogTargetModeMessage_Create.cpp
// FUNCTION: 0x00777340
Messages::Message *ActivateAnalogTargetModeMessage::Create()
{
    return new ActivateAnalogTargetModeMessage();
}

// From src/Messaging/0x007773A0_SelectNextHostileTargetMessage_Create.cpp
// FUNCTION: 0x007773A0
Messages::Message *SelectNextHostileTargetMessage::Create()
{
    return new SelectNextHostileTargetMessage();
}

// From src/Messaging/0x00777400_SelectPreviousHostileTargetMessage_Create.cpp
// FUNCTION: 0x00777400
Messages::GameMessage *SelectPreviousHostileTargetMessage::Create()
{
    return new SelectPreviousHostileTargetMessage();
}

// From src/Messaging/0x00777460_SelectNextUsableObjectMessage_Create.cpp
// FUNCTION: 0x00777460
void *SelectNextUsableObjectMessage::Create()
{
    return new SelectNextUsableObjectMessage();
}

// From src/Messaging/0x007774C0_SelectPreviousUsableObjectMessage_Create.cpp
// FUNCTION: 0x007774C0
void *SelectPreviousUsableObjectMessage::Create()
{
    return new SelectPreviousUsableObjectMessage();
}

// From src/Messaging/0x00777520_SelectNextCreatureTargetMessage_Create.cpp
// FUNCTION: 0x00777520
Messages::Message *SelectNextCreatureTargetMessage::Create()
{
    return new SelectNextCreatureTargetMessage();
}

// From src/Messaging/0x00777580_SelectPreviousCreatureTargetMessage_Create.cpp
// FUNCTION: 0x00777580
Messages::Message *SelectPreviousCreatureTargetMessage::Create()
{
    return new SelectPreviousCreatureTargetMessage();
}

// From src/Messaging/0x007775E0_IsValidTargetMessage_Create.cpp
// FUNCTION: 0x007775E0
void *IsValidTargetMessage::Create()
{
    return new IsValidTargetMessage();
}

// From src/Messaging/0x00777660_SetFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777660
void *SetFullScreenGUIMessage::Create()
{
    return new SetFullScreenGUIMessage();
}

// From src/Messaging/0x007776D0_ToggleFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x007776D0
void *ToggleFullScreenGUIMessage::Create()
{
    return new ToggleFullScreenGUIMessage();
}

// From src/Messaging/0x00777740_DisplayLastFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777740
void *DisplayLastFullScreenGUIMessage::Create()
{
    return new DisplayLastFullScreenGUIMessage();
}

// From src/Messaging/0x007777A0_HideFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x007777A0
void *HideFullScreenGUIMessage::Create()
{
    return new HideFullScreenGUIMessage();
}

// From src/Messaging/0x00777800_ToggleMainInterfaceMessage_Create.cpp
// FUNCTION: 0x00777800
void *ToggleMainInterfaceMessage::Create()
{
    return new ToggleMainInterfaceMessage();
}

// From src/Messaging/0x00777860_HideGUIScreenMessage_Create.cpp
// FUNCTION: 0x00777860
void *HideGUIScreenMessage::Create()
{
    return new HideGUIScreenMessage();
}

// From src/Messaging/0x007778D0_PushGUIScreenMessage_Create.cpp
// FUNCTION: 0x007778D0
void *PushGUIScreenMessage::Create()
{
    return new PushGUIScreenMessage();
}

// From src/Messaging/0x00777940_PopGUIScreenMessage_Create.cpp
// FUNCTION: 0x00777940
Messages::Message *PopGUIScreenMessage::Create()
{
    return new PopGUIScreenMessage();
}

// From src/Messaging/0x007779A0_ConsumeTutorialMessage_Create.cpp
// FUNCTION: 0x007779A0
void *ConsumeTutorialMessage::Create()
{
    return new ConsumeTutorialMessage();
}

// From src/Messaging/0x00777A20_CycleFullScreenGUILeftMessage_Create.cpp
// FUNCTION: 0x00777A20
void *CycleFullScreenGUILeftMessage::Create()
{
    return new CycleFullScreenGUILeftMessage();
}

// From src/Messaging/0x00777A80_CycleFullScreenGUIRightMessage_Create.cpp
// FUNCTION: 0x00777A80
void *CycleFullScreenGUIRightMessage::Create()
{
    return new CycleFullScreenGUIRightMessage();
}

// From src/Messaging/0x00777AE0_SetSaveLoadModeMessage_Create.cpp
// FUNCTION: 0x00777AE0
void *SetSaveLoadModeMessage::Create()
{
    return new SetSaveLoadModeMessage();
}

// From src/Messaging/0x00777B60_SaveGameMessage_Create.cpp
// FUNCTION: 0x00777B60
void *SaveGameMessage::Create()
{
    return new SaveGameMessage();
}

// From src/Messaging/0x00777BD0_LoadGameMessage_Create.cpp
// FUNCTION: 0x00777BD0
void *LoadGameMessage::Create()
{
    return new LoadGameMessage();
}

// From src/Messaging/0x00777C50_ResumeGameMessage_Create.cpp
// FUNCTION: 0x00777C50
void *ResumeGameMessage::Create()
{
    return new ResumeGameMessage();
}

// From src/Messaging/0x00777CB0_LoadExternalSaveMessage_Create.cpp
// FUNCTION: 0x00777CB0
void *LoadExternalSaveMessage::Create()
{
    return new LoadExternalSaveMessage();
}

// From src/Messaging/0x00777D20_DeleteSaveGameMessage_Create.cpp
// FUNCTION: 0x00777D20
void *DeleteSaveGameMessage::Create()
{
    return new DeleteSaveGameMessage();
}

// From src/Messaging/0x00777DA0_SaveKeyFrameMessage_Create.cpp
// FUNCTION: 0x00777DA0
SaveKeyFrameMessage *SaveKeyFrameMessage::Create()
{
    return new SaveKeyFrameMessage();
}

// From src/Messaging/0x00777E00_RefreshHeroesMessage_Create.cpp
// FUNCTION: 0x00777E00
Messages::Message *RefreshHeroesMessage::Create()
{
    return new RefreshHeroesMessage();
}

// From src/Messaging/0x00777E60_RefreshHeroesForImportMessage_Create.cpp
// FUNCTION: 0x00777E60
void *RefreshHeroesForImportMessage::Create()
{
    return new RefreshHeroesForImportMessage();
}

// From src/Messaging/0x00777EC0_SelectHeroMessage_Create.cpp
// FUNCTION: 0x00777EC0
void *SelectHeroMessage::Create(void)
{
    return new SelectHeroMessage();
}

// From src/Messaging/0x00777F40_DeleteHeroMessage_Create.cpp
// FUNCTION: 0x00777F40
void *DeleteHeroMessage::Create(void)
{
    return new DeleteHeroMessage();
}

// From src/Messaging/0x00777FC0_UpdateHeroAppearanceMessage_Create.cpp
// FUNCTION: 0x00777FC0
void *UpdateHeroAppearanceMessage::Create()
{
    return new UpdateHeroAppearanceMessage();
}

// From src/Messaging/0x00778040_ImportHeroMessage_Create.cpp
// FUNCTION: 0x00778040
void *ImportHeroMessage::Create()
{
    return new ImportHeroMessage();
}

// From src/Messaging/0x007780C0_CharGenUpdateBeardMessage_Create.cpp
__forceinline CharGenUpdateBeardMessage::CharGenUpdateBeardMessage()
{
    beardValue = 0;
}

// FUNCTION: 0x007780C0
void *CharGenUpdateBeardMessage::Create()
{
    return new CharGenUpdateBeardMessage();
}

// From src/Messaging/0x00778130_UsePlotActionMessage_Create.cpp
// FUNCTION: 0x00778130
void *UsePlotActionMessage::Create()
{
    return new UsePlotActionMessage();
}

// From src/Messaging/0x007781B0_CameraZoomInMessage_Create.cpp
// FUNCTION: 0x007781B0
Messages::Message *CameraZoomInMessage::Create()
{
    return new CameraZoomInMessage();
}

// From src/Messaging/0x00778210_CameraZoomOutMessage_Create.cpp
// FUNCTION: 0x00778210
void *CameraZoomOutMessage::Create()
{
    return new CameraZoomOutMessage();
}

// From
// src/Messaging/0x00778270_PerformAbilityOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778270
void *PerformAbilityOnTargetUnderCursorMessage::Create()
{
    return new PerformAbilityOnTargetUnderCursorMessage();
}

// From src/Messaging/0x007782D0_CancelAbilityTargetingMessage_Create.cpp
// FUNCTION: 0x007782D0
Messages::Message *CancelAbilityTargetingMessage::Create()
{
    return new CancelAbilityTargetingMessage();
}

// From
// src/Messaging/0x00778330_PerformAbilityOnSelectedTargetMessage_Create.cpp
// FUNCTION: 0x00778330
Messages::Message *PerformAbilityOnSelectedTargetMessage::Create()
{
    return new PerformAbilityOnSelectedTargetMessage();
}

// From src/Messaging/0x00778390_PerformAbilityOnPlayerMessage_Create.cpp
// FUNCTION: 0x00778390
void *PerformAbilityOnPlayerMessage::Create()
{
    return new PerformAbilityOnPlayerMessage();
}

// From
// src/Messaging/0x00778410_PerformPrimaryActionOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778410
Messages::Message *PerformPrimaryActionOnTargetUnderCursorMessage::Create()
{
    return new PerformPrimaryActionOnTargetUnderCursorMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf20(int, int, int, int)
{
}

// From
// src/Messaging/0x00778470_PerformSecondaryActionOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778470
Messages::Message *PerformSecondaryActionOnTargetUnderCursorMessage::Create()
{
    return new PerformSecondaryActionOnTargetUnderCursorMessage();
}

// From src/Messaging/0x007784D0_DisplayContextMenuMessage_Create.cpp
// FUNCTION: 0x007784D0
DisplayContextMenuMessage *DisplayContextMenuMessage::Create()
{
    return new DisplayContextMenuMessage();
}

// From src/Messaging/0x00778530_HideContextMenuMessage_Create.cpp
// FUNCTION: 0x00778530
void *HideContextMenuMessage::Create()
{
    return new HideContextMenuMessage();
}

// From src/Messaging/0x00778590_PerformUseObjectMessage_Create.cpp
// FUNCTION: 0x00778590
void *PerformUseObjectMessage::Create()
{
    return new PerformUseObjectMessage();
}

// From src/Messaging/0x00778610_InventoryClosedMessage_Create.cpp
// FUNCTION: 0x00778610
Messages::Message *InventoryClosedMessage::Create()
{
    return new InventoryClosedMessage();
}

// From src/Messaging/0x00778670_PauseMessage_Create.cpp
// FUNCTION: 0x00778670
void *PauseMessage::Create()
{
    return new PauseMessage();
}

// From src/Messaging/0x007786D0_UnpauseMessage_Create.cpp
// FUNCTION: 0x007786D0
void *UnpauseMessage::Create()
{
    return new UnpauseMessage();
}

// From src/Messaging/0x00778730_UserTogglePauseMessage_Create.cpp
// FUNCTION: 0x00778730
void *UserTogglePauseMessage::Create()
{
    return new UserTogglePauseMessage();
}

// From src/Messaging/0x00778790_RefreshCreditEntriesMessage_Create.cpp
// FUNCTION: 0x00778790
Messages::Message *RefreshCreditEntriesMessage::Create()
{
    return new RefreshCreditEntriesMessage();
}

// From src/Messaging/0x007787F0_ShowCreditsMessage_Create.cpp
// FUNCTION: 0x007787F0
void *ShowCreditsMessage::Create(void)
{
    return new ShowCreditsMessage();
}

// From src/Messaging/0x00778870_AcquireItemMessage_Create.cpp
// FUNCTION: 0x00778870
void *AcquireItemMessage::Create()
{
    return new AcquireItemMessage();
}

// From src/Messaging/0x007788F0_AcquireAllItemsMessage_Create.cpp
// FUNCTION: 0x007788F0
void *AcquireAllItemsMessage::Create()
{
    return new AcquireAllItemsMessage();
}

// From src/Messaging/0x00778970_DropItemMessage_Create.cpp
// FUNCTION: 0x00778970
void *DropItemMessage::Create()
{
    DropItemMessage *p = new DropItemMessage();
    return p;
}

// From src/Messaging/0x007789F0_EquipItemMessage_Create.cpp
// FUNCTION: 0x007789F0
void *EquipItemMessage::Create()
{
    return new EquipItemMessage();
}

// From src/Messaging/0x00778A70_UnequipItemMessage_Create.cpp
// FUNCTION: 0x00778A70
void *UnequipItemMessage::Create()
{
    return new UnequipItemMessage();
}

// From src/Messaging/0x00778AF0_SwitchWeaponSetMessage_Create.cpp
// FUNCTION: 0x00778AF0
void *SwitchWeaponSetMessage::Create()
{
    return new SwitchWeaponSetMessage();
}

// From src/Messaging/0x00778B70_SwitchWeaponSetNowMessage_Create.cpp
// FUNCTION: 0x00778B70
void *__cdecl SwitchWeaponSetNowMessage::Create()
{
    return new SwitchWeaponSetNowMessage();
}

// From src/Messaging/0x00778BF0_DisplayFloatyMessage_Create.cpp
// FUNCTION: 0x00778BF0
void *DisplayFloatyMessage::Create()
{
    return new DisplayFloatyMessage();
}

class __declspec(novtable) DisplayFloatyMessage;

// From src/Messaging/0x00778C60_ShowFloatyMessage_Create.cpp
// FUNCTION: 0x00778C60
Messages::GameMessage *ShowFloatyMessage::Create()
{
    return new ShowFloatyMessage();
}

// From src/Messaging/0x00778CE0_HideFloatyMessage_Create.cpp
// FUNCTION: 0x00778CE0
void *HideFloatyMessage::Create()
{
    return new HideFloatyMessage();
}

// From src/Messaging/0x00778D40_ShowAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778D40
void *ShowAllFloatiesMessage::Create()
{
    return new ShowAllFloatiesMessage();
}

// From src/Messaging/0x00778DC0_HideAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778DC0
Messages::Message *HideAllFloatiesMessage::Create()
{
    return new HideAllFloatiesMessage();
}

// From src/Messaging/0x00778E20_SkipCutsceneMessage_Create.cpp
// FUNCTION: 0x00778E20
Messages::Message *SkipCutsceneMessage::Create()
{
    return new SkipCutsceneMessage();
}

// From src/Messaging/0x00778E80_SkipMovieMessage_Create.cpp
// FUNCTION: 0x00778E80
Messages::Message *SkipMovieMessage::Create()
{
    return new SkipMovieMessage();
}

// From src/Messaging/0x00778EE0_RimLoadedMessage_Create.cpp
// FUNCTION: 0x00778EE0
void *RimLoadedMessage::Create()
{
    return new RimLoadedMessage();
}

// From src/Messaging/0x00778F50_RimUnloadedMessage_Create.cpp
// FUNCTION: 0x00778F50
void *RimUnloadedMessage::Create()
{
    return new RimUnloadedMessage();
}

// From src/Messaging/0x00778FC0_ShutDownToStartMenuMessage_Create.cpp
// FUNCTION: 0x00778FC0
void *ShutDownToStartMenuMessage::Create()
{
    return new ShutDownToStartMenuMessage();
}

// From src/Messaging/0x00779020_LeftThumbstickMessage_Create.cpp
// FUNCTION: 0x00779020
Messages::Message *LeftThumbstickMessage::Create()
{
    return new LeftThumbstickMessage();
}

// From src/Messaging/0x00779080_RightThumbstickMessage_Create.cpp
// FUNCTION: 0x00779080
Messages::Message *RightThumbstickMessage::Create()
{
    return new RightThumbstickMessage();
}

// From src/Messaging/0x007790E0_TeleportPlayerMessage_Create.cpp
// FUNCTION: 0x007790E0
void *TeleportPlayerMessage::Create()
{
    return new TeleportPlayerMessage();
}

// From src/Messaging/0x00779140_DeathResurrectPartyMessage_Create.cpp
// FUNCTION: 0x00779140
void *DeathResurrectPartyMessage::Create()
{
    return new DeathResurrectPartyMessage();
}

// From src/Messaging/0x007791A0_ExitToStartMenuMessage_Create.cpp
// FUNCTION: 0x007791A0
void *ExitToStartMenuMessage::Create()
{
    return new ExitToStartMenuMessage();
}

// From src/Messaging/0x00779200_CharGenGoBackMessage_Create.cpp
// FUNCTION: 0x00779200
void *CharGenGoBackMessage::Create()
{
    return new CharGenGoBackMessage();
}

// From
// src/Messaging/0x00775850_SetClientOptionMessage_SetClientOptionMessage.cpp
// The constructors store the vftable; the original destructor omits that store.
class __declspec(novtable) SetClientOptionMessage;

// From src/Messaging/0x00779260_SetClientOptionMessage_Create.cpp
// FUNCTION: 0x00779260
void *SetClientOptionMessage::Create()
{
    return new SetClientOptionMessage();
}

// From src/Messaging/0x007792D0_CommitOptionsMessage_Create.cpp
// FUNCTION: 0x007792D0
void *CommitOptionsMessage::Create()
{
    return new CommitOptionsMessage();
}

// From src/Messaging/0x00779330_RestoreDefaultsMessage_Create.cpp
// FUNCTION: 0x00779330
void *RestoreDefaultsMessage::Create()
{
    return new RestoreDefaultsMessage();
}

// From src/Messaging/0x007793B0_NextPageMessage_Create.cpp
// FUNCTION: 0x007793B0
Messages::Message *NextPageMessage::Create()
{
    return new NextPageMessage();
}

// From src/Messaging/0x00779410_PrevPageMessage_Create.cpp
// FUNCTION: 0x00779410
void *PrevPageMessage::Create()
{
    return new PrevPageMessage();
}

// The original destructor omits the derived vftable store.
class __declspec(novtable) TakeScreenshotMessage;

// From src/Messaging/0x00779470_TakeScreenshotMessage_Create.cpp
// FUNCTION: 0x00779470
void *TakeScreenshotMessage::Create()
{
    return new TakeScreenshotMessage();
}

// From src/Messaging/0x007794E0_EnableObjectGlowMessage_Create.cpp
// FUNCTION: 0x007794E0
Messages::Message *EnableObjectGlowMessage::Create()
{
    return new EnableObjectGlowMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableObjectGlowMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableObjectGlowMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableObjectGlowMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableObjectGlowMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void EnableObjectGlowMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x00779540_DisableObjectGlowMessage_Create.cpp
// FUNCTION: 0x00779540
Messages::Message *DisableObjectGlowMessage::Create()
{
    return new DisableObjectGlowMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableObjectGlowMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableObjectGlowMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableObjectGlowMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableObjectGlowMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisableObjectGlowMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x007795A0_ShowAllGuiLabelsMessage_Create.cpp
// FUNCTION: 0x007795A0
void *ShowAllGuiLabelsMessage::Create()
{
    return new ShowAllGuiLabelsMessage();
}

// From src/Messaging/0x00779620_RawInputMessage_Create.cpp
// FUNCTION: 0x00779620
void *RawInputMessage::Create()
{
    return new RawInputMessage();
}

// From src/Messaging/0x007796A0_EnableKeyRemappingMessage_Create.cpp
// FUNCTION: 0x007796A0
void *EnableKeyRemappingMessage::Create()
{
    return new EnableKeyRemappingMessage();
}

// From src/Messaging/0x00779710_DisableKeyRemappingMessage_Create.cpp
// FUNCTION: 0x00779710
Messages::Message *DisableKeyRemappingMessage::Create()
{
    return new DisableKeyRemappingMessage();
}

// From src/Messaging/0x00779770_SubmitPartyChangesMessage_Create.cpp
// FUNCTION: 0x00779770
Messages::Message *SubmitPartyChangesMessage::Create()
{
    return new SubmitPartyChangesMessage();
}

// From src/Messaging/0x007797D0_ExitPartyPickerMessage_Create.cpp
// FUNCTION: 0x007797D0
void *ExitPartyPickerMessage::Create()
{
    return new ExitPartyPickerMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitPartyPickerMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitPartyPickerMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitPartyPickerMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ExitPartyPickerMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x00779830_UnselectPartyMemberMessage_Create.cpp
// FUNCTION: 0x00779830
void *UnselectPartyMemberMessage::Create()
{
    return new UnselectPartyMemberMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UnselectPartyMemberMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnselectPartyMemberMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnselectPartyMemberMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UnselectPartyMemberMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x007798B0_ClearPartyPickerMessage_Create.cpp
// FUNCTION: 0x007798B0
void *ClearPartyPickerMessage::Create()
{
    return new ClearPartyPickerMessage();
}

// From src/Messaging/0x00779910_HideAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779910
void *HideAbilityHeaderMessage::Create()
{
    return new HideAbilityHeaderMessage();
}

// From src/Messaging/0x00779990_ShowAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779990
void *ShowAbilityHeaderMessage::Create()
{
    return new ShowAbilityHeaderMessage();
}

// From src/Messaging/0x00779A10_OpenConsoleMessage_Create.cpp
// FUNCTION: 0x00779A10
void *OpenConsoleMessage::Create()
{
    return new OpenConsoleMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPartyMemberIndexMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberIndexMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberIndexMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPartyMemberIndexMessage::vf20(int, int, int, int)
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

// The original unified translation unit of the object 0x00771540..0x0079592F
// (client/GUI message definitions, factory Create() functions, template
// registrations, RegisterMessageFactories(), and Messages::FromBindingText()).

#include "PCH/GUIPCH.h"
#include "OpenConsoleMessage.h"
#include "ECBase/ECString.h"
#include "Messages/ClassInfo.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "MessageRegistry.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "Messages/MessageFactoryRegistry.h"
#include "WorldMapClosedMessage.h"
#include "WorldMapPreTransitionMessage.h"
#include "WorldMapSwapMapsMessage.h"
#include "AreaTransitionMessage.h"
#include "CraftItemMessage.h"
#include "CharGenUpdateBeardMessage.h"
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
#include <hash_map>
#include <istream>
#include <deque>
#include "Messages/DataStream.h"
#include "Messages/InputStringDataStream.h"
#include <new>

Messages::ClassInfo SetGameModeMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00779A10_OpenConsoleMessage_Create.cpp
// FUNCTION: 0x00779A10
Messages::Message *OpenConsoleMessage::Create()
{
    return new OpenConsoleMessage();
}

// From src/Messaging/0x00771540_SetGameModeMessage_GetType.cpp
// FUNCTION: 0x00771540
Messages::ClassInfo *SetGameModeMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771580_SetGameModeMessage_InitType.cpp
// FUNCTION: 0x00771580
void SetGameModeMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779A70_SetGameModeMessage_Clone.cpp
// FUNCTION: 0x00779A70
Messages::Message *SetGameModeMessage::Clone()
{
    return new SetGameModeMessage(*this);
}

// From src/Messaging/0x00779AE0_SetGameModeMessage_GetName.cpp
// FUNCTION: 0x00779AE0
ECBase::ECString *SetGameModeMessage::GetName()
{
    static ECBase::ECString s_name(L"SetGameModeMessage");
    return &s_name;
}

Messages::ClassInfo PerformDefaultActionOnTargetMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007715E0_PerformDefaultActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x007715E0
Messages::ClassInfo *PerformDefaultActionOnTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x00771620_PerformDefaultActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x00771620
void PerformDefaultActionOnTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779B50_PerformDefaultActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779B50
Messages::Message *PerformDefaultActionOnTargetMessage::Clone()
{
    return new PerformDefaultActionOnTargetMessage(*this);
}

// From src/Messaging/0x00779BC0_PerformDefaultActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779BC0
ECBase::ECString *PerformDefaultActionOnTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformDefaultActionOnTargetMessage");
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
void SetGameModeMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&gameMode);
}

Messages::ClassInfo PerformSecondaryActionOnTargetMessage::s_classInfo = {-1, 0};

// From
// src/Messaging/0x00771680_PerformSecondaryActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x00771680
Messages::ClassInfo *PerformSecondaryActionOnTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x007716C0_PerformSecondaryActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x007716C0
void PerformSecondaryActionOnTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779C30_PerformSecondaryActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779C30
Messages::Message *PerformSecondaryActionOnTargetMessage::Clone()
{
    return new PerformSecondaryActionOnTargetMessage(*this);
}

// From
// src/Messaging/0x00779CA0_PerformSecondaryActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779CA0
ECBase::ECString *PerformSecondaryActionOnTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformSecondaryActionOnTargetMessage");
    return &s_name;
}

Messages::ClassInfo PreMoveCharacterToLocationMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771720_PreMoveCharacterToLocationMessage_GetType.cpp
// FUNCTION: 0x00771720
Messages::ClassInfo *PreMoveCharacterToLocationMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771760_PreMoveCharacterToLocationMessage_InitType.cpp
// FUNCTION: 0x00771760
void PreMoveCharacterToLocationMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779D10_PreMoveCharacterToLocationMessage_Clone.cpp
// FUNCTION: 0x00779D10
Messages::Message *PreMoveCharacterToLocationMessage::Clone()
{
    return new PreMoveCharacterToLocationMessage(*this);
}

// From src/Messaging/0x00779D80_PreMoveCharacterToLocationMessage_GetName.cpp
// FUNCTION: 0x00779D80
ECBase::ECString *PreMoveCharacterToLocationMessage::GetName()
{
    static ECBase::ECString s_name(L"PreMoveCharacterToLocationMessage");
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

Messages::ClassInfo MoveCharacterToLocationMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007717C0_MoveCharacterToLocationMessage_GetType.cpp
// FUNCTION: 0x007717C0
Messages::ClassInfo *MoveCharacterToLocationMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771800_MoveCharacterToLocationMessage_InitType.cpp
// FUNCTION: 0x00771800
void MoveCharacterToLocationMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779DF0_MoveCharacterToLocationMessage_Clone.cpp
// FUNCTION: 0x00779DF0
Messages::Message *MoveCharacterToLocationMessage::Clone()
{
    return new MoveCharacterToLocationMessage(*this);
}

// From src/Messaging/0x00779E60_MoveCharacterToLocationMessage_GetName.cpp
// FUNCTION: 0x00779E60
ECBase::ECString *MoveCharacterToLocationMessage::GetName()
{
    static ECBase::ECString s_name(L"MoveCharacterToLocationMessage");
    return &s_name;
}

Messages::ClassInfo ToggleRunWalkMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771860_ToggleRunWalkMessage_GetType.cpp
// FUNCTION: 0x00771860
Messages::ClassInfo *ToggleRunWalkMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007718A0_ToggleRunWalkMessage_InitType.cpp
// FUNCTION: 0x007718A0
void ToggleRunWalkMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779ED0_ToggleRunWalkMessage_Clone.cpp
// FUNCTION: 0x00779ED0
Messages::Message *ToggleRunWalkMessage::Clone()
{
    return new ToggleRunWalkMessage(*this);
}

// From src/Messaging/0x00779F40_ToggleRunWalkMessage_GetName.cpp
// FUNCTION: 0x00779F40
ECBase::ECString *ToggleRunWalkMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleRunWalkMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetMessage::Read(Messages::DataStream *)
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

Messages::ClassInfo ToggleTacticalCameraMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771900_ToggleTacticalCameraMessage_GetType.cpp
// FUNCTION: 0x00771900
Messages::ClassInfo *ToggleTacticalCameraMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771940_ToggleTacticalCameraMessage_InitType.cpp
// FUNCTION: 0x00771940
void ToggleTacticalCameraMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00779FB0_ToggleTacticalCameraMessage_Clone.cpp
// FUNCTION: 0x00779FB0
Messages::Message *ToggleTacticalCameraMessage::Clone()
{
    return new ToggleTacticalCameraMessage(*this);
}

// From src/Messaging/0x0077A020_ToggleTacticalCameraMessage_GetName.cpp
// FUNCTION: 0x0077A020
ECBase::ECString *ToggleTacticalCameraMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleTacticalCameraMessage");
    return &s_name;
}

Messages::ClassInfo CursorMovedMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007719A0_CursorMovedMessage_GetType.cpp
// FUNCTION: 0x007719A0
Messages::ClassInfo *CursorMovedMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007719E0_CursorMovedMessage_InitType.cpp
// FUNCTION: 0x007719E0
void CursorMovedMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A090_CursorMovedMessage_Clone.cpp
// FUNCTION: 0x0077A090
Messages::Message *CursorMovedMessage::Clone()
{
    return new CursorMovedMessage(*this);
}

// From src/Messaging/0x0077A100_CursorMovedMessage_GetName.cpp
// FUNCTION: 0x0077A100
ECBase::ECString *CursorMovedMessage::GetName()
{
    static ECBase::ECString s_name(L"CursorMovedMessage");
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

Messages::ClassInfo NextPageMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771A40_NextPageMessage_GetType.cpp
// FUNCTION: 0x00771A40
Messages::ClassInfo *NextPageMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771A80_NextPageMessage_InitType.cpp
// FUNCTION: 0x00771A80
void NextPageMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A170_NextPageMessage_Clone.cpp
// FUNCTION: 0x0077A170
Messages::Message *NextPageMessage::Clone()
{
    return new NextPageMessage(*this);
}

// From src/Messaging/0x0077A1E0_NextPageMessage_GetName.cpp
// FUNCTION: 0x0077A1E0
ECBase::ECString *NextPageMessage::GetName()
{
    static ECBase::ECString s_name(L"NextPageMessage");
    return &s_name;
}

Messages::ClassInfo PrevPageMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771AE0_PrevPageMessage_GetType.cpp
// FUNCTION: 0x00771AE0
Messages::ClassInfo *PrevPageMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771B20_PrevPageMessage_InitType.cpp
// FUNCTION: 0x00771B20
void PrevPageMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A250_PrevPageMessage_Clone.cpp
// FUNCTION: 0x0077A250
Messages::Message *PrevPageMessage::Clone()
{
    return new PrevPageMessage(*this);
}

// From src/Messaging/0x0077A2C0_PrevPageMessage_GetName.cpp
// FUNCTION: 0x0077A2C0
ECBase::ECString *PrevPageMessage::GetName()
{
    static ECBase::ECString s_name(L"PrevPageMessage");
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

Messages::ClassInfo GUICursorLeftButtonDownMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771B80_GUICursorLeftButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771B80
Messages::ClassInfo *GUICursorLeftButtonDownMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771BC0_GUICursorLeftButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771BC0
void GUICursorLeftButtonDownMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A330_GUICursorLeftButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A330
Messages::Message *GUICursorLeftButtonDownMessage::Clone()
{
    return new GUICursorLeftButtonDownMessage(*this);
}

// From src/Messaging/0x0077A3A0_GUICursorLeftButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A3A0
ECBase::ECString *GUICursorLeftButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonDownMessage");
    return &s_name;
}

Messages::ClassInfo GUICursorLeftButtonUpMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771C20_GUICursorLeftButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771C20
Messages::ClassInfo *GUICursorLeftButtonUpMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771C60_GUICursorLeftButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771C60
void GUICursorLeftButtonUpMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A410_GUICursorLeftButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A410
Messages::Message *GUICursorLeftButtonUpMessage::Clone()
{
    return new GUICursorLeftButtonUpMessage(*this);
}

// From src/Messaging/0x0077A480_GUICursorLeftButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A480
ECBase::ECString *GUICursorLeftButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonUpMessage");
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

Messages::ClassInfo GUICursorLeftButtonDblClickMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771CC0_GUICursorLeftButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771CC0
Messages::ClassInfo *GUICursorLeftButtonDblClickMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771D00_GUICursorLeftButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771D00
void GUICursorLeftButtonDblClickMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A4F0_GUICursorLeftButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A4F0
Messages::Message *GUICursorLeftButtonDblClickMessage::Clone()
{
    return new GUICursorLeftButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077A560_GUICursorLeftButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A560
ECBase::ECString *GUICursorLeftButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonDblClickMessage");
    return &s_name;
}

Messages::ClassInfo GUICursorMiddleButtonDownMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771D60_GUICursorMiddleButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771D60
Messages::ClassInfo *GUICursorMiddleButtonDownMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771DA0_GUICursorMiddleButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771DA0
void GUICursorMiddleButtonDownMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A5D0_GUICursorMiddleButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A5D0
Messages::Message *GUICursorMiddleButtonDownMessage::Clone()
{
    return new GUICursorMiddleButtonDownMessage(*this);
}

// From src/Messaging/0x0077A640_GUICursorMiddleButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A640
ECBase::ECString *GUICursorMiddleButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleTacticalCameraMessage::Read(Messages::DataStream *)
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

Messages::ClassInfo GUICursorMiddleButtonUpMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771E00_GUICursorMiddleButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771E00
Messages::ClassInfo *GUICursorMiddleButtonUpMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771E40_GUICursorMiddleButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771E40
void GUICursorMiddleButtonUpMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A6B0_GUICursorMiddleButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A6B0
Messages::Message *GUICursorMiddleButtonUpMessage::Clone()
{
    return new GUICursorMiddleButtonUpMessage(*this);
}

// From
// src/Messaging/0x00775850_SetClientOptionMessage_SetClientOptionMessage.cpp
// From src/Messaging/0x0077A720_GUICursorMiddleButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A720
ECBase::ECString *GUICursorMiddleButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonUpMessage");
    return &s_name;
}

Messages::ClassInfo GUICursorMiddleButtonDblClickMessage::s_classInfo = {-1, 0};

// From
// src/Messaging/0x00771EA0_GUICursorMiddleButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771EA0
Messages::ClassInfo *GUICursorMiddleButtonDblClickMessage::GetType() const
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x00771EE0_GUICursorMiddleButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771EE0
void GUICursorMiddleButtonDblClickMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A790_GUICursorMiddleButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A790
Messages::Message *GUICursorMiddleButtonDblClickMessage::Clone()
{
    return new GUICursorMiddleButtonDblClickMessage(*this);
}

// From
// src/Messaging/0x0077A800_GUICursorMiddleButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A800
ECBase::ECString *GUICursorMiddleButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonDblClickMessage");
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

Messages::ClassInfo GUICursorRightButtonDownMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771F40_GUICursorRightButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771F40
Messages::ClassInfo *GUICursorRightButtonDownMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00771F80_GUICursorRightButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771F80
void GUICursorRightButtonDownMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A870_GUICursorRightButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A870
Messages::Message *GUICursorRightButtonDownMessage::Clone()
{
    return new GUICursorRightButtonDownMessage(*this);
}

// From src/Messaging/0x0077A8E0_GUICursorRightButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A8E0
ECBase::ECString *GUICursorRightButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonDownMessage");
    return &s_name;
}

Messages::ClassInfo GUICursorRightButtonUpMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00771FE0_GUICursorRightButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771FE0
Messages::ClassInfo *GUICursorRightButtonUpMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772020_GUICursorRightButtonUpMessage_InitType.cpp
// FUNCTION: 0x00772020
void GUICursorRightButtonUpMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077A950_GUICursorRightButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A950
Messages::Message *GUICursorRightButtonUpMessage::Clone()
{
    return new GUICursorRightButtonUpMessage(*this);
}

// From src/Messaging/0x0077A9C0_GUICursorRightButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A9C0
ECBase::ECString *GUICursorRightButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonUpMessage");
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

Messages::ClassInfo GUICursorRightButtonDblClickMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00772080_GUICursorRightButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00772080
Messages::ClassInfo *GUICursorRightButtonDblClickMessage::GetType() const
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x007720C0_GUICursorRightButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x007720C0
void GUICursorRightButtonDblClickMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077AA30_GUICursorRightButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077AA30
Messages::Message *GUICursorRightButtonDblClickMessage::Clone()
{
    return new GUICursorRightButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077AAA0_GUICursorRightButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077AAA0
ECBase::ECString *GUICursorRightButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonDblClickMessage");
    return &s_name;
}

Messages::ClassInfo GUICursorMovedMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00772120_GUICursorMovedMessage_GetType.cpp
// FUNCTION: 0x00772120
Messages::ClassInfo *GUICursorMovedMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772160_GUICursorMovedMessage_InitType.cpp
// FUNCTION: 0x00772160
void GUICursorMovedMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077AB10_GUICursorMovedMessage_Clone.cpp
// FUNCTION: 0x0077AB10
Messages::Message *GUICursorMovedMessage::Clone()
{
    return new GUICursorMovedMessage(*this);
}

// From src/Messaging/0x0077AB80_GUICursorMovedMessage_GetName.cpp
// FUNCTION: 0x0077AB80
ECBase::ECString *GUICursorMovedMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMovedMessage");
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

Messages::ClassInfo GUICursorScrollUpMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007721C0_GUICursorScrollUpMessage_GetType.cpp
// FUNCTION: 0x007721C0
Messages::ClassInfo *GUICursorScrollUpMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772200_GUICursorScrollUpMessage_InitType.cpp
// FUNCTION: 0x00772200
void GUICursorScrollUpMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077ABF0_GUICursorScrollUpMessage_Clone.cpp
// FUNCTION: 0x0077ABF0
Messages::Message *GUICursorScrollUpMessage::Clone()
{
    return new GUICursorScrollUpMessage(*this);
}

// From src/Messaging/0x0077AC60_GUICursorScrollUpMessage_GetName.cpp
// FUNCTION: 0x0077AC60
ECBase::ECString *GUICursorScrollUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorScrollUpMessage");
    return &s_name;
}

Messages::ClassInfo GUICursorScrollDownMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00772260_GUICursorScrollDownMessage_GetType.cpp
// FUNCTION: 0x00772260
Messages::ClassInfo *GUICursorScrollDownMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007722A0_GUICursorScrollDownMessage_InitType.cpp
// FUNCTION: 0x007722A0
void GUICursorScrollDownMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077ACD0_GUICursorScrollDownMessage_Clone.cpp
// FUNCTION: 0x0077ACD0
Messages::Message *GUICursorScrollDownMessage::Clone()
{
    return new GUICursorScrollDownMessage(*this);
}

// From src/Messaging/0x0077AD40_GUICursorScrollDownMessage_GetName.cpp
// FUNCTION: 0x0077AD40
ECBase::ECString *GUICursorScrollDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorScrollDownMessage");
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

Messages::ClassInfo ActivateLinearTargetModeMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00772300_ActivateLinearTargetModeMessage_GetType.cpp
// FUNCTION: 0x00772300
Messages::ClassInfo *ActivateLinearTargetModeMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772340_ActivateLinearTargetModeMessage_InitType.cpp
// FUNCTION: 0x00772340
void ActivateLinearTargetModeMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077ADB0_ActivateLinearTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077ADB0
Messages::Message *ActivateLinearTargetModeMessage::Clone()
{
    return new ActivateLinearTargetModeMessage(*this);
}

// From src/Messaging/0x0077AE20_ActivateLinearTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AE20
ECBase::ECString *ActivateLinearTargetModeMessage::GetName()
{
    static ECBase::ECString s_name(L"ActivateLinearTargetModeMessage");
    return &s_name;
}

Messages::ClassInfo ActivateAnalogTargetModeMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007723A0_ActivateAnalogTargetModeMessage_GetType.cpp
// FUNCTION: 0x007723A0
Messages::ClassInfo *ActivateAnalogTargetModeMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007723E0_ActivateAnalogTargetModeMessage_InitType.cpp
// FUNCTION: 0x007723E0
void ActivateAnalogTargetModeMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077AE90_ActivateAnalogTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077AE90
Messages::Message *ActivateAnalogTargetModeMessage::Clone()
{
    return new ActivateAnalogTargetModeMessage(*this);
}

// From src/Messaging/0x0077AF00_ActivateAnalogTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AF00
ECBase::ECString *ActivateAnalogTargetModeMessage::GetName()
{
    static ECBase::ECString s_name(L"ActivateAnalogTargetModeMessage");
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

Messages::ClassInfo SkipDialogMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00772440_SkipDialogMessage_GetType.cpp
// FUNCTION: 0x00772440
Messages::ClassInfo *SkipDialogMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772480_SkipDialogMessage_InitType.cpp
// FUNCTION: 0x00772480
void SkipDialogMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077AF70_SkipDialogMessage_Clone.cpp
// FUNCTION: 0x0077AF70
Messages::Message *SkipDialogMessage::Clone()
{
    return new SkipDialogMessage(*this);
}

// From src/Messaging/0x0077AFE0_SkipDialogMessage_GetName.cpp
// FUNCTION: 0x0077AFE0
ECBase::ECString *SkipDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipDialogMessage");
    return &s_name;
}

// From src/Messaging/0x007724E0_SelectResponseMessage_GetType.cpp
// FUNCTION: 0x007724E0
Messages::ClassInfo *SelectResponseMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772520_SelectResponseMessage_InitType.cpp
// FUNCTION: 0x00772520
void SelectResponseMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B050_SelectResponseMessage_Clone.cpp
// FUNCTION: 0x0077B050
Messages::Message *SelectResponseMessage::Clone()
{
    SelectResponseMessage *p = new SelectResponseMessage(*this);
    return p;
}

// From src/Messaging/0x0077B0C0_SelectResponseMessage_GetName.cpp
// FUNCTION: 0x0077B0C0
ECBase::ECString *SelectResponseMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectResponseMessage");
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

// From src/Messaging/0x00772580_RequestTargetMessage_GetType.cpp
// FUNCTION: 0x00772580
Messages::ClassInfo *RequestTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007725C0_RequestTargetMessage_InitType.cpp
// FUNCTION: 0x007725C0
void RequestTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B130_RequestTargetMessage_Clone.cpp
// FUNCTION: 0x0077B130
Messages::Message *RequestTargetMessage::Clone()
{
    return new RequestTargetMessage(*this);
}

// From src/Messaging/0x0077B1A0_RequestTargetMessage_GetName.cpp
// FUNCTION: 0x0077B1A0
ECBase::ECString *RequestTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"RequestTargetMessage");
    return &s_name;
}

// From src/Messaging/0x00772620_PerformAbilityMessage_GetType.cpp
// FUNCTION: 0x00772620
Messages::ClassInfo *PerformAbilityMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772660_PerformAbilityMessage_InitType.cpp
// FUNCTION: 0x00772660
void PerformAbilityMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B210_PerformAbilityMessage_Clone.cpp
// FUNCTION: 0x0077B210
Messages::Message *PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}

// From src/Messaging/0x0077B290_PerformAbilityMessage_GetName.cpp
// FUNCTION: 0x0077B290
ECBase::ECString *PerformAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDownMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x007726C0_GiftItemMessage_GetType.cpp
// FUNCTION: 0x007726C0
Messages::ClassInfo *GiftItemMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772700_GiftItemMessage_InitType.cpp
// FUNCTION: 0x00772700
void GiftItemMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B300_GiftItemMessage_Clone.cpp
// FUNCTION: 0x0077B300
Messages::Message *GiftItemMessage::Clone()
{
    return new GiftItemMessage(*this);
}

// From src/Messaging/0x0077B370_GiftItemMessage_GetName.cpp
// FUNCTION: 0x0077B370
ECBase::ECString *GiftItemMessage::GetName()
{
    static ECBase::ECString s_name(L"GiftItemMessage");
    return &s_name;
}

// From src/Messaging/0x00772760_IsValidTargetMessage_GetType.cpp
// FUNCTION: 0x00772760
Messages::ClassInfo *IsValidTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007727A0_IsValidTargetMessage_InitType.cpp
// FUNCTION: 0x007727A0
void IsValidTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B3E0_IsValidTargetMessage_Clone.cpp
// FUNCTION: 0x0077B3E0
Messages::Message *IsValidTargetMessage::Clone()
{
    return new IsValidTargetMessage(*this);
}

// From src/Messaging/0x0077B450_IsValidTargetMessage_GetName.cpp
// FUNCTION: 0x0077B450
ECBase::ECString *IsValidTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"IsValidTargetMessage");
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

// From src/Messaging/0x00772800_SelectNextHostileTargetMessage_GetType.cpp
// FUNCTION: 0x00772800
Messages::ClassInfo *SelectNextHostileTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772840_SelectNextHostileTargetMessage_InitType.cpp
// FUNCTION: 0x00772840
void SelectNextHostileTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B4C0_SelectNextHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B4C0
Messages::Message *SelectNextHostileTargetMessage::Clone()
{
    return new SelectNextHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B530_SelectNextHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B530
ECBase::ECString *SelectNextHostileTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextHostileTargetMessage");
    return &s_name;
}

// From src/Messaging/0x007728A0_SelectPreviousHostileTargetMessage_GetType.cpp
// FUNCTION: 0x007728A0
Messages::ClassInfo *SelectPreviousHostileTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007728E0_SelectPreviousHostileTargetMessage_InitType.cpp
// FUNCTION: 0x007728E0
void SelectPreviousHostileTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B5A0_SelectPreviousHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B5A0
Messages::Message *SelectPreviousHostileTargetMessage::Clone()
{
    return new SelectPreviousHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B610_SelectPreviousHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B610
ECBase::ECString *SelectPreviousHostileTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousHostileTargetMessage");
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

// From src/Messaging/0x00772940_SelectNextUsableObjectMessage_GetType.cpp
// FUNCTION: 0x00772940
Messages::ClassInfo *SelectNextUsableObjectMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772980_SelectNextUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772980
void SelectNextUsableObjectMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B680_SelectNextUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B680
Messages::Message *SelectNextUsableObjectMessage::Clone()
{
    return new SelectNextUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B6F0_SelectNextUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B6F0
ECBase::ECString *SelectNextUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextUsableObjectMessage");
    return &s_name;
}

// From src/Messaging/0x007729E0_SelectPreviousUsableObjectMessage_GetType.cpp
// FUNCTION: 0x007729E0
Messages::ClassInfo *SelectPreviousUsableObjectMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772A20_SelectPreviousUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772A20
void SelectPreviousUsableObjectMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B760_SelectPreviousUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B760
Messages::Message *SelectPreviousUsableObjectMessage::Clone()
{
    return new SelectPreviousUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B7D0_SelectPreviousUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B7D0
ECBase::ECString *SelectPreviousUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousUsableObjectMessage");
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

// From src/Messaging/0x00772A80_SelectNextCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772A80
Messages::ClassInfo *SelectNextCreatureTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772AC0_SelectNextCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772AC0
void SelectNextCreatureTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B840_SelectNextCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B840
Messages::Message *SelectNextCreatureTargetMessage::Clone()
{
    return new SelectNextCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B8B0_SelectNextCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B8B0
ECBase::ECString *SelectNextCreatureTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextCreatureTargetMessage");
    return &s_name;
}

// From src/Messaging/0x00772B20_SelectPreviousCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772B20
Messages::ClassInfo *SelectPreviousCreatureTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x00772B60_SelectPreviousCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772B60
void SelectPreviousCreatureTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077B920_SelectPreviousCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B920
Messages::Message *SelectPreviousCreatureTargetMessage::Clone()
{
    return new SelectPreviousCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B990_SelectPreviousCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B990
ECBase::ECString *SelectPreviousCreatureTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousCreatureTargetMessage");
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

// From
// src/Messaging/0x00772BC0_SetFullScreenGUIMessage_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x00772BC0
SetFullScreenGUIMessage::SetFullScreenGUIMessage()
{
}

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
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BA00_ToggleFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BA00
Messages::Message *ToggleFullScreenGUIMessage::Clone()
{
    return new ToggleFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BA70_ToggleFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BA70
ECBase::ECString *ToggleFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleFullScreenGUIMessage");
    return &s_name;
}

// FUNCTION: 0x00772CE0 ToggleFullScreenGUIMessage::ToggleFullScreenGUIMessage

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

// From src/Messaging/0x00772D50_DisplayLastFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00772D50
Messages::ClassInfo *DisplayLastFullScreenGUIMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772D90_DisplayLastFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00772D90
void DisplayLastFullScreenGUIMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BAE0_DisplayLastFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BAE0
Messages::Message *DisplayLastFullScreenGUIMessage::Clone()
{
    return new DisplayLastFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BB50_DisplayLastFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BB50
ECBase::ECString *DisplayLastFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayLastFullScreenGUIMessage");
    return &s_name;
}

// From src/Messaging/0x00772DF0_ToggleMainInterfaceMessage_GetType.cpp
// FUNCTION: 0x00772DF0
Messages::ClassInfo *ToggleMainInterfaceMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00772E30_ToggleMainInterfaceMessage_InitType.cpp
// FUNCTION: 0x00772E30
void ToggleMainInterfaceMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BBC0_ToggleMainInterfaceMessage_Clone.cpp
// FUNCTION: 0x0077BBC0
Messages::Message *ToggleMainInterfaceMessage::Clone()
{
    return new ToggleMainInterfaceMessage(*this);
}

// From src/Messaging/0x0077BC30_ToggleMainInterfaceMessage_GetName.cpp
// FUNCTION: 0x0077BC30
ECBase::ECString *ToggleMainInterfaceMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleMainInterfaceMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMovedMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00772E90_HideGUIScreenMessage_HideGUIScreenMessage.cpp
// FUNCTION: 0x00772E90
HideGUIScreenMessage::HideGUIScreenMessage()
{
}

// From src/Messaging/0x00772EF0_PushGUIScreenMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00772EF0
PushGUIScreenMessage::PushGUIScreenMessage()
{
}

// From src/Messaging/0x00772F50_PopGUIScreenMessage_InitType.cpp
// FUNCTION: 0x00772F50
void PopGUIScreenMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BCA0_PopGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0077BCA0
Messages::Message *PopGUIScreenMessage::Clone()
{
    return new PopGUIScreenMessage(*this);
}

// From src/Messaging/0x0077BD10_PopGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0077BD10
ECBase::ECString *PopGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PopGUIScreenMessage");
    return &s_name;
}

// From src/Messaging/0x00772FB0_ConsumeTutorialMessage_GetType.cpp
// FUNCTION: 0x00772FB0
Messages::ClassInfo *ConsumeTutorialMessage::GetType() const
{
    return StaticClassInfo();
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

// From src/Messaging/0x00772FF0_ConsumeTutorialMessage_InitType.cpp
// FUNCTION: 0x00772FF0
void ConsumeTutorialMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BD80_ConsumeTutorialMessage_Clone.cpp
// FUNCTION: 0x0077BD80
Messages::Message *ConsumeTutorialMessage::Clone()
{
    return new ConsumeTutorialMessage(*this);
}

// From src/Messaging/0x0077BDF0_ConsumeTutorialMessage_GetName.cpp
// FUNCTION: 0x0077BDF0
ECBase::ECString *ConsumeTutorialMessage::GetName()
{
    static ECBase::ECString s_name(L"ConsumeTutorialMessage");
    return &s_name;
}

// From src/Messaging/0x00773050_CycleFullScreenGUILeftMessage_InitType.cpp
// FUNCTION: 0x00773050
void CycleFullScreenGUILeftMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BE60_CycleFullScreenGUILeftMessage_Clone.cpp
// FUNCTION: 0x0077BE60
Messages::Message *CycleFullScreenGUILeftMessage::Clone()
{
    return new CycleFullScreenGUILeftMessage(*this);
}

// From src/Messaging/0x0077BED0_CycleFullScreenGUILeftMessage_GetName.cpp
// FUNCTION: 0x0077BED0
ECBase::ECString *CycleFullScreenGUILeftMessage::GetName()
{
    static ECBase::ECString s_name(L"CycleFullScreenGUILeftMessage");
    return &s_name;
}

// From src/Messaging/0x007730B0_CycleFullScreenGUIRightMessage_GetType.cpp
// FUNCTION: 0x007730B0
Messages::ClassInfo *CycleFullScreenGUIRightMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007730F0_CycleFullScreenGUIRightMessage_InitType.cpp
// FUNCTION: 0x007730F0
void CycleFullScreenGUIRightMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077BF40_CycleFullScreenGUIRightMessage_Clone.cpp
// FUNCTION: 0x0077BF40
Messages::Message *CycleFullScreenGUIRightMessage::Clone()
{
    return new CycleFullScreenGUIRightMessage(*this);
}

// From src/Messaging/0x0077BFB0_CycleFullScreenGUIRightMessage_GetName.cpp
// FUNCTION: 0x0077BFB0
ECBase::ECString *CycleFullScreenGUIRightMessage::GetName()
{
    static ECBase::ECString s_name(L"CycleFullScreenGUIRightMessage");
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

// From src/Messaging/0x00773150_SetSaveLoadModeMessage_GetType.cpp
// FUNCTION: 0x00773150
Messages::ClassInfo *SetSaveLoadModeMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773190_SetSaveLoadModeMessage_InitType.cpp
// FUNCTION: 0x00773190
void SetSaveLoadModeMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C020_SetSaveLoadModeMessage_Clone.cpp
// FUNCTION: 0x0077C020
Messages::Message *SetSaveLoadModeMessage::Clone()
{
    return new SetSaveLoadModeMessage(*this);
}

// From src/Messaging/0x0077C090_SetSaveLoadModeMessage_GetName.cpp
// FUNCTION: 0x0077C090
ECBase::ECString *SetSaveLoadModeMessage::GetName()
{
    static ECBase::ECString s_name(L"SetSaveLoadModeMessage");
    return &s_name;
}

// From src/Messaging/0x007731F0_DeleteSaveGameMessage_GetType.cpp
// FUNCTION: 0x007731F0
Messages::ClassInfo *DeleteSaveGameMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773230_DeleteSaveGameMessage_InitType.cpp
// FUNCTION: 0x00773230
void DeleteSaveGameMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C100_DeleteSaveGameMessage_Clone.cpp
// FUNCTION: 0x0077C100
Messages::Message *DeleteSaveGameMessage::Clone()
{
    return new DeleteSaveGameMessage(*this);
}

// From src/Messaging/0x0077C170_DeleteSaveGameMessage_GetName.cpp
// FUNCTION: 0x0077C170
ECBase::ECString *DeleteSaveGameMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteSaveGameMessage");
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

// From src/Messaging/0x00773290_SaveKeyFrameMessage_GetType.cpp
// FUNCTION: 0x00773290
Messages::ClassInfo *SaveKeyFrameMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007732D0_SaveKeyFrameMessage_InitType.cpp
// FUNCTION: 0x007732D0
void SaveKeyFrameMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C1E0_SaveKeyFrameMessage_Clone.cpp
// FUNCTION: 0x0077C1E0
Messages::Message *SaveKeyFrameMessage::Clone()
{
    return new SaveKeyFrameMessage(*this);
}

// From src/Messaging/0x0077C250_SaveKeyFrameMessage_GetName.cpp
// FUNCTION: 0x0077C250
ECBase::ECString *SaveKeyFrameMessage::GetName()
{
    static ECBase::ECString s_name(L"SaveKeyFrameMessage");
    return &s_name;
}

// From src/Messaging/0x00773330_RefreshHeroesMessage_InitType.cpp
// FUNCTION: 0x00773330
void RefreshHeroesMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x0077C2C0
Messages::Message *RefreshHeroesMessage::Clone()
{
    return new RefreshHeroesMessage(*this);
}

// FUNCTION: 0x0077C330
ECBase::ECString *RefreshHeroesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesMessage");
    return &s_name;
}

// From src/Messaging/0x00773390_RefreshHeroesForImportMessage_InitType.cpp
// FUNCTION: 0x00773390
void RefreshHeroesForImportMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C3A0_RefreshHeroesForImportMessage_Clone.cpp
// FUNCTION: 0x0077C3A0
Messages::Message *RefreshHeroesForImportMessage::Clone()
{
    return new RefreshHeroesForImportMessage(*this);
}

// From src/Messaging/0x0077C410_RefreshHeroesForImportMessage_GetName.cpp
// FUNCTION: 0x0077C410
ECBase::ECString *RefreshHeroesForImportMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesForImportMessage");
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

// From src/Messaging/0x007733F0_SelectHeroMessage_InitType.cpp
// FUNCTION: 0x007733F0
void SelectHeroMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C480_SelectHeroMessage_Clone.cpp
// FUNCTION: 0x0077C480
Messages::Message *SelectHeroMessage::Clone()
{
    return new SelectHeroMessage(*this);
}

// From src/Messaging/0x0077C4F0_SelectHeroMessage_GetName.cpp
// FUNCTION: 0x0077C4F0
ECBase::ECString *SelectHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHeroMessage");
    return &s_name;
}

// From src/Messaging/0x00773450_DeleteHeroMessage_GetType.cpp
// FUNCTION: 0x00773450
Messages::ClassInfo *DeleteHeroMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773490_DeleteHeroMessage_InitType.cpp
// FUNCTION: 0x00773490
void DeleteHeroMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C560_DeleteHeroMessage_Clone.cpp
// FUNCTION: 0x0077C560
Messages::Message *DeleteHeroMessage::Clone()
{
    return new DeleteHeroMessage(*this);
}

// From src/Messaging/0x0077C5D0_DeleteHeroMessage_GetName.cpp
// FUNCTION: 0x0077C5D0
ECBase::ECString *DeleteHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteHeroMessage");
    return &s_name;
}

// From src/Messaging/0x007734F0_UpdateHeroAppearanceMessage_InitType.cpp
// FUNCTION: 0x007734F0
void UpdateHeroAppearanceMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C640_UpdateHeroAppearanceMessage_Clone.cpp
// FUNCTION: 0x0077C640
Messages::Message *UpdateHeroAppearanceMessage::Clone()
{
    return new UpdateHeroAppearanceMessage(*this);
}

// From src/Messaging/0x0077C6C0_UpdateHeroAppearanceMessage_GetName.cpp
// FUNCTION: 0x0077C6C0
ECBase::ECString *UpdateHeroAppearanceMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateHeroAppearanceMessage");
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

// From src/Messaging/0x00773550_UpdateHeroAppearanceMessage_Read.cpp
// FUNCTION: 0x00773550
void UpdateHeroAppearanceMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&this->heroIndex);
    stream->ReadUInt32(&this->saveIndex);
    stream->ReadUInt32(&this->refreshSaveList);
}

// From src/Messaging/0x00773590_ImportHeroMessage_InitType.cpp
// FUNCTION: 0x00773590
void ImportHeroMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C730_ImportHeroMessage_Clone.cpp
// FUNCTION: 0x0077C730
Messages::Message *ImportHeroMessage::Clone()
{
    return new ImportHeroMessage(*this);
}

// From src/Messaging/0x0077C7A0_ImportHeroMessage_GetName.cpp
// FUNCTION: 0x0077C7A0
ECBase::ECString *ImportHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"ImportHeroMessage");
    return &s_name;
}

// FUNCTION: 0x007735F0
void CraftItemMessage::Read(Messages::DataStream *input)
{
    input->ReadInt32(&recipeId);
    input->ReadUInt32(&objectId);
}

// From src/Messaging/0x00773620_UsePlotActionMessage_GetType.cpp
// FUNCTION: 0x00773620
Messages::ClassInfo *UsePlotActionMessage::GetType() const
{
    return StaticClassInfo();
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
void SelectResponseMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&responseIndex);
}

Messages::ClassInfo RequestTargetMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00773660_UsePlotActionMessage_InitType.cpp
// FUNCTION: 0x00773660
void UsePlotActionMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C810_UsePlotActionMessage_Clone.cpp
// FUNCTION: 0x0077C810
Messages::Message *UsePlotActionMessage::Clone()
{
    return new UsePlotActionMessage(*this);
}

// From src/Messaging/0x0077C880_UsePlotActionMessage_GetName.cpp
// FUNCTION: 0x0077C880
ECBase::ECString *UsePlotActionMessage::GetName()
{
    static ECBase::ECString s_name(L"UsePlotActionMessage");
    return &s_name;
}

// From src/Messaging/0x007736C0_AcquireItemMessage_InitType.cpp
// FUNCTION: 0x007736C0
void AcquireItemMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C8F0_AcquireItemMessage_Clone.cpp
// FUNCTION: 0x0077C8F0
Messages::Message *AcquireItemMessage::Clone()
{
    return new AcquireItemMessage(*this);
}

// From src/Messaging/0x0077C960_AcquireItemMessage_GetName.cpp
// FUNCTION: 0x0077C960
ECBase::ECString *AcquireItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireItemMessage");
    return &s_name;
}

// From src/Messaging/0x00773720_AcquireAllItemsMessage_GetType.cpp
// FUNCTION: 0x00773720
Messages::ClassInfo *AcquireAllItemsMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773760_AcquireAllItemsMessage_InitType.cpp
// FUNCTION: 0x00773760
void AcquireAllItemsMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077C9D0_AcquireAllItemsMessage_Clone.cpp
// FUNCTION: 0x0077C9D0
Messages::Message *AcquireAllItemsMessage::Clone()
{
    AcquireAllItemsMessage *p = new AcquireAllItemsMessage(*this);
    return p;
}

// From src/Messaging/0x0077CA40_AcquireAllItemsMessage_GetName.cpp
// FUNCTION: 0x0077CA40
ECBase::ECString *AcquireAllItemsMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireAllItemsMessage");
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
void RequestTargetMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&targetType);
    input->ReadUInt32(&targetFlags);
}

Messages::ClassInfo PerformAbilityMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007737C0_DropItemMessage_InitType.cpp
// FUNCTION: 0x007737C0
void DropItemMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CAB0_DropItemMessage_Clone.cpp
// FUNCTION: 0x0077CAB0
Messages::Message *DropItemMessage::Clone()
{
    DropItemMessage *p = new DropItemMessage(*this);
    return p;
}

// From src/Messaging/0x0077CB20_DropItemMessage_GetName.cpp
// FUNCTION: 0x0077CB20
ECBase::ECString *DropItemMessage::GetName()
{
    static ECBase::ECString s_name(L"DropItemMessage");
    return &s_name;
}

// From src/Messaging/0x00773820_EquipItemMessage_GetType.cpp
// FUNCTION: 0x00773820
Messages::ClassInfo *EquipItemMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773860_EquipItemMessage_InitType.cpp
// FUNCTION: 0x00773860
void EquipItemMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CB90_EquipItemMessage_Clone.cpp
// FUNCTION: 0x0077CB90
Messages::Message *EquipItemMessage::Clone()
{
    return new EquipItemMessage(*this);
}

// From src/Messaging/0x0077CC00_EquipItemMessage_GetName.cpp
// FUNCTION: 0x0077CC00
ECBase::ECString *EquipItemMessage::GetName()
{
    static ECBase::ECString s_name(L"EquipItemMessage");
    return &s_name;
}

// FUNCTION: 0x007738C0
void GiftItemMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&recipientId);
    input->ReadUInt32(&itemId);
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

// From src/Messaging/0x007738F0_UnequipItemMessage_InitType.cpp
// FUNCTION: 0x007738F0
void UnequipItemMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CC70_UnequipItemMessage_Clone.cpp
// FUNCTION: 0x0077CC70
Messages::Message *UnequipItemMessage::Clone()
{
    return new UnequipItemMessage(*this);
}

// From src/Messaging/0x0077CCE0_UnequipItemMessage_GetName.cpp
// FUNCTION: 0x0077CCE0
ECBase::ECString *UnequipItemMessage::GetName()
{
    static ECBase::ECString s_name(L"UnequipItemMessage");
    return &s_name;
}

// From src/Messaging/0x00773950_SwitchWeaponSetNowMessage_GetType.cpp
// FUNCTION: 0x00773950
Messages::ClassInfo *SwitchWeaponSetNowMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773990_SwitchWeaponSetNowMessage_InitType.cpp
// FUNCTION: 0x00773990
void SwitchWeaponSetNowMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CD50_SwitchWeaponSetNowMessage_Clone.cpp
// FUNCTION: 0x0077CD50
Messages::Message *SwitchWeaponSetNowMessage::Clone()
{
    return new SwitchWeaponSetNowMessage(*this);
}

// From src/Messaging/0x0077CDC0_SwitchWeaponSetNowMessage_GetName.cpp
// FUNCTION: 0x0077CDC0
ECBase::ECString *SwitchWeaponSetNowMessage::GetName()
{
    static ECBase::ECString s_name(L"SwitchWeaponSetNowMessage");
    return &s_name;
}

// From src/Messaging/0x007739F0_DisplayContextMenuMessage_GetType.cpp
// FUNCTION: 0x007739F0
Messages::ClassInfo *DisplayContextMenuMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773A30_DisplayContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773A30
void DisplayContextMenuMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CE30_DisplayContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CE30
Messages::Message *DisplayContextMenuMessage::Clone()
{
    return new DisplayContextMenuMessage(*this);
}

// From src/Messaging/0x0077CEA0_DisplayContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CEA0
ECBase::ECString *DisplayContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayContextMenuMessage");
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

// From src/Messaging/0x00773A90_HideContextMenuMessage_GetType.cpp
// FUNCTION: 0x00773A90
Messages::ClassInfo *HideContextMenuMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773AD0_HideContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773AD0
void HideContextMenuMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CF10_HideContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CF10
Messages::Message *HideContextMenuMessage::Clone()
{
    return new HideContextMenuMessage(*this);
}

// From src/Messaging/0x0077CF80_HideContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CF80
ECBase::ECString *HideContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"HideContextMenuMessage");
    return &s_name;
}

// From src/Messaging/0x00773B30_PerformUseObjectMessage_GetType.cpp
// FUNCTION: 0x00773B30
Messages::ClassInfo *PerformUseObjectMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773B70_PerformUseObjectMessage_InitType.cpp
// FUNCTION: 0x00773B70
void PerformUseObjectMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077CFF0_PerformUseObjectMessage_Clone.cpp
// FUNCTION: 0x0077CFF0
Messages::Message *PerformUseObjectMessage::Clone()
{
    return new PerformUseObjectMessage(*this);
}

// From src/Messaging/0x0077D070_PerformUseObjectMessage_GetName.cpp
// FUNCTION: 0x0077D070
ECBase::ECString *PerformUseObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformUseObjectMessage");
    return &s_name;
}

// FUNCTION: 0x00773BD0
void PerformUseObjectMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&actorId);
    input->ReadUInt32(&targetId);
    input->ReadInt32(&actionType);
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

// From src/Messaging/0x00773C10_InventoryClosedMessage_InitType.cpp
// FUNCTION: 0x00773C10
void InventoryClosedMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D0E0_InventoryClosedMessage_Clone.cpp
// FUNCTION: 0x0077D0E0
Messages::Message *InventoryClosedMessage::Clone()
{
    return new InventoryClosedMessage(*this);
}

// From src/Messaging/0x0077D150_InventoryClosedMessage_GetName.cpp
// FUNCTION: 0x0077D150
ECBase::ECString *InventoryClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"InventoryClosedMessage");
    return &s_name;
}

// From src/Messaging/0x00773C70_SelectCharacterMessage_GetType.cpp
// FUNCTION: 0x00773C70
Messages::ClassInfo *SelectCharacterMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773CB0_SelectCharacterMessage_InitType.cpp
// FUNCTION: 0x00773CB0
void SelectCharacterMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D1C0_SelectCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D1C0
Messages::Message *SelectCharacterMessage::Clone()
{
    return new SelectCharacterMessage(*this);
}

// From src/Messaging/0x0077D230_SelectCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D230
ECBase::ECString *SelectCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectCharacterMessage");
    return &s_name;
}

// From src/Messaging/0x00773D10_SelectNextCharacterMessage_GetType.cpp
// FUNCTION: 0x00773D10
Messages::ClassInfo *SelectNextCharacterMessage::GetType() const
{
    return StaticClassInfo();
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

// From src/Messaging/0x00773D50_SelectNextCharacterMessage_InitType.cpp
// FUNCTION: 0x00773D50
void SelectNextCharacterMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D2A0_SelectNextCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D2A0
Messages::Message *SelectNextCharacterMessage::Clone()
{
    return new SelectNextCharacterMessage(*this);
}

// From src/Messaging/0x0077D310_SelectNextCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D310
ECBase::ECString *SelectNextCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextCharacterMessage");
    return &s_name;
}

// From src/Messaging/0x00773DB0_SelectPreviousCharacterMessage_GetType.cpp
// FUNCTION: 0x00773DB0
Messages::ClassInfo *SelectPreviousCharacterMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773DF0_SelectPreviousCharacterMessage_InitType.cpp
// FUNCTION: 0x00773DF0
void SelectPreviousCharacterMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D380_SelectPreviousCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D380
Messages::Message *SelectPreviousCharacterMessage::Clone()
{
    Messages::Message *p = new SelectPreviousCharacterMessage(*this);
    return p;
}

// From src/Messaging/0x0077D3F0_SelectPreviousCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D3F0
ECBase::ECString *SelectPreviousCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousCharacterMessage");
    return &s_name;
}

// From src/Messaging/0x00773E50_ToggleFullPartySelectMessage_GetType.cpp
// FUNCTION: 0x00773E50
Messages::ClassInfo *ToggleFullPartySelectMessage::GetType() const
{
    return StaticClassInfo();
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

// From src/Messaging/0x00773E90_ToggleFullPartySelectMessage_InitType.cpp
// FUNCTION: 0x00773E90
void ToggleFullPartySelectMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D460_ToggleFullPartySelectMessage_Clone.cpp
// FUNCTION: 0x0077D460
Messages::Message *ToggleFullPartySelectMessage::Clone()
{
    return new ToggleFullPartySelectMessage(*this);
}

// From src/Messaging/0x0077D4D0_ToggleFullPartySelectMessage_GetName.cpp
// FUNCTION: 0x0077D4D0
ECBase::ECString *ToggleFullPartySelectMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleFullPartySelectMessage");
    return &s_name;
}

// From src/Messaging/0x00773EF0_ToggleHoldPartyMessage_GetType.cpp
// FUNCTION: 0x00773EF0
Messages::ClassInfo *ToggleHoldPartyMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00773F30_ToggleHoldPartyMessage_InitType.cpp
// FUNCTION: 0x00773F30
void ToggleHoldPartyMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D540_ToggleHoldPartyMessage_Clone.cpp
// FUNCTION: 0x0077D540
Messages::Message *ToggleHoldPartyMessage::Clone()
{
    return new ToggleHoldPartyMessage(*this);
}

// From src/Messaging/0x0077D5B0_ToggleHoldPartyMessage_GetName.cpp
// FUNCTION: 0x0077D5B0
ECBase::ECString *ToggleHoldPartyMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleHoldPartyMessage");
    return &s_name;
}

// From src/Messaging/0x00773F90_SelectPartyMemberUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00773F90
Messages::ClassInfo *SelectPartyMemberUnderCursorMessage::GetType() const
{
    return StaticClassInfo();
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

// From
// src/Messaging/0x00773FD0_SelectPartyMemberUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00773FD0
void SelectPartyMemberUnderCursorMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D620_SelectPartyMemberUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D620
Messages::Message *SelectPartyMemberUnderCursorMessage::Clone()
{
    return new SelectPartyMemberUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D690_SelectPartyMemberUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D690
ECBase::ECString *SelectPartyMemberUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPartyMemberUnderCursorMessage");
    return &s_name;
}

// FUNCTION: 0x00774030
void IsValidTargetMessage::Read(Messages::DataStream *stream)
{
    stream->ReadBool(&isValidTarget);
}

// From src/Messaging/0x00774050_SelectHostileUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774050
Messages::ClassInfo *SelectHostileUnderCursorMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774090_SelectHostileUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774090
void SelectHostileUnderCursorMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D700_SelectHostileUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D700
Messages::Message *SelectHostileUnderCursorMessage::Clone()
{
    return new SelectHostileUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D770_SelectHostileUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D770
ECBase::ECString *SelectHostileUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHostileUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousUsableObjectMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x007740F0_CenterOnObjectUnderCursorMessage_GetType.cpp
// FUNCTION: 0x007740F0
Messages::ClassInfo *CenterOnObjectUnderCursorMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774130_CenterOnObjectUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774130
void CenterOnObjectUnderCursorMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D7E0_CenterOnObjectUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D7E0
Messages::Message *CenterOnObjectUnderCursorMessage::Clone()
{
    return new CenterOnObjectUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D850_CenterOnObjectUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D850
ECBase::ECString *CenterOnObjectUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnObjectUnderCursorMessage");
    return &s_name;
}

// From src/Messaging/0x00774190_CenterOnMainPartyMemberMessage_GetType.cpp
// FUNCTION: 0x00774190
Messages::ClassInfo *CenterOnMainPartyMemberMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007741D0_CenterOnMainPartyMemberMessage_InitType.cpp
// FUNCTION: 0x007741D0
void CenterOnMainPartyMemberMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D8C0_CenterOnMainPartyMemberMessage_Clone.cpp
// FUNCTION: 0x0077D8C0
Messages::Message *CenterOnMainPartyMemberMessage::Clone()
{
    return new CenterOnMainPartyMemberMessage(*this);
}

// From src/Messaging/0x0077D930_CenterOnMainPartyMemberMessage_GetName.cpp
// FUNCTION: 0x0077D930
ECBase::ECString *CenterOnMainPartyMemberMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnMainPartyMemberMessage");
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

// From src/Messaging/0x00774230_CenterOnObjectMessage_GetType.cpp
// FUNCTION: 0x00774230
Messages::ClassInfo *CenterOnObjectMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774270_CenterOnObjectMessage_InitType.cpp
// FUNCTION: 0x00774270
void CenterOnObjectMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077D9A0_CenterOnObjectMessage_Clone.cpp
// FUNCTION: 0x0077D9A0
Messages::Message *CenterOnObjectMessage::Clone()
{
    return new CenterOnObjectMessage(*this);
}

// From src/Messaging/0x0077DA10_CenterOnObjectMessage_GetName.cpp
// FUNCTION: 0x0077DA10
ECBase::ECString *CenterOnObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnObjectMessage");
    return &s_name;
}

// From src/Messaging/0x007742D0_AcceptChantersQuestMessage_GetType.cpp
// FUNCTION: 0x007742D0
Messages::ClassInfo *AcceptChantersQuestMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774310_AcceptChantersQuestMessage_InitType.cpp
// FUNCTION: 0x00774310
void AcceptChantersQuestMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DA80_AcceptChantersQuestMessage_Clone.cpp
// FUNCTION: 0x0077DA80
Messages::Message *AcceptChantersQuestMessage::Clone()
{
    return new AcceptChantersQuestMessage(*this);
}

// From src/Messaging/0x0077DAF0_AcceptChantersQuestMessage_GetName.cpp
// FUNCTION: 0x0077DAF0
ECBase::ECString *AcceptChantersQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"AcceptChantersQuestMessage");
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

// From src/Messaging/0x00774370_ClearChanterBoardMessage_GetType.cpp
// FUNCTION: 0x00774370
Messages::ClassInfo *ClearChanterBoardMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007743B0_ClearChanterBoardMessage_InitType.cpp
// FUNCTION: 0x007743B0
void ClearChanterBoardMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DB60_ClearChanterBoardMessage_Clone.cpp
// FUNCTION: 0x0077DB60
Messages::Message *ClearChanterBoardMessage::Clone()
{
    return new ClearChanterBoardMessage(*this);
}

// From src/Messaging/0x0077DBD0_ClearChanterBoardMessage_GetName.cpp
// FUNCTION: 0x0077DBD0
ECBase::ECString *ClearChanterBoardMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearChanterBoardMessage");
    return &s_name;
}

// From src/Messaging/0x00774410_ApplyPartyPickerChangesMessage_GetType.cpp
// FUNCTION: 0x00774410
Messages::ClassInfo *ApplyPartyPickerChangesMessage::GetType() const
{
    return StaticClassInfo();
}

Messages::ClassInfo ToggleFullScreenGUIMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00774450_ApplyPartyPickerChangesMessage_InitType.cpp
// FUNCTION: 0x00774450
void ApplyPartyPickerChangesMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DC40_ApplyPartyPickerChangesMessage_Clone.cpp
// FUNCTION: 0x0077DC40
Messages::Message *ApplyPartyPickerChangesMessage::Clone()
{
    return new ApplyPartyPickerChangesMessage(*this);
}

// From src/Messaging/0x0077DCB0_ApplyPartyPickerChangesMessage_GetName.cpp
// FUNCTION: 0x0077DCB0
ECBase::ECString *ApplyPartyPickerChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"ApplyPartyPickerChangesMessage");
    return &s_name;
}

// From src/Messaging/0x007744B0_MakeDonationMessage_GetType.cpp
// FUNCTION: 0x007744B0
Messages::ClassInfo *MakeDonationMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007744F0_MakeDonationMessage_InitType.cpp
// FUNCTION: 0x007744F0
void MakeDonationMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DD20_MakeDonationMessage_Clone.cpp
// FUNCTION: 0x0077DD20
Messages::Message *MakeDonationMessage::Clone()
{
    return new MakeDonationMessage(*this);
}

// From src/Messaging/0x0077DD90_MakeDonationMessage_GetName.cpp
// FUNCTION: 0x0077DD90
ECBase::ECString *MakeDonationMessage::GetName()
{
    static ECBase::ECString s_name(L"MakeDonationMessage");
    return &s_name;
}

// From
// src/Messaging/0x00774550_MarkCodexAsReadMessage_MarkCodexAsReadMessage.cpp
// FUNCTION: 0x00774550
MarkCodexAsReadMessage::MarkCodexAsReadMessage()
{
}

// From src/Messaging/0x007745B0_MarkCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007745B0
Messages::ClassInfo *MarkCodexAsReadMessage::GetType() const
{
    return StaticClassInfo();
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
void ToggleFullScreenGUIMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
}

Messages::ClassInfo DisplayLastFullScreenGUIMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007745F0_MarkCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x007745F0
void MarkCodexAsReadMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DE00_MarkCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DE00
Messages::Message *MarkCodexAsReadMessage::Clone()
{
    return new MarkCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DE70_MarkCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DE70
ECBase::ECString *MarkCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkCodexAsReadMessage");
    return &s_name;
}

// FUNCTION: 0x00774650 MarkCodexAsReadMessage::MarkCodexAsReadMessage

// From src/Messaging/0x007746C0_MarkAllCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007746C0
Messages::ClassInfo *MarkAllCodexAsReadMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774700_MarkAllCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x00774700
void MarkAllCodexAsReadMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DEE0_MarkAllCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DEE0
Messages::Message *MarkAllCodexAsReadMessage::Clone()
{
    return new MarkAllCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DF50_MarkAllCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DF50
ECBase::ECString *MarkAllCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkAllCodexAsReadMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayLastFullScreenGUIMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00774760_PauseMessage_GetType.cpp
// FUNCTION: 0x00774760
Messages::ClassInfo *PauseMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007747A0_PauseMessage_InitType.cpp
// FUNCTION: 0x007747A0
void PauseMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077DFC0_PauseMessage_Clone.cpp
// FUNCTION: 0x0077DFC0
Messages::Message *PauseMessage::Clone()
{
    return new PauseMessage(*this);
}

// From src/Messaging/0x0077E030_PauseMessage_GetName.cpp
// FUNCTION: 0x0077E030
ECBase::ECString *PauseMessage::GetName()
{
    static ECBase::ECString s_name(L"PauseMessage");
    return &s_name;
}

// From src/Messaging/0x00774800_UnpauseMessage_GetType.cpp
// FUNCTION: 0x00774800
Messages::ClassInfo *UnpauseMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774840_UnpauseMessage_InitType.cpp
// FUNCTION: 0x00774840
void UnpauseMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E0A0_UnpauseMessage_Clone.cpp
// FUNCTION: 0x0077E0A0
Messages::Message *UnpauseMessage::Clone()
{
    return new UnpauseMessage(*this);
}

// From src/Messaging/0x0077E110_UnpauseMessage_GetName.cpp
// FUNCTION: 0x0077E110
ECBase::ECString *UnpauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UnpauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleMainInterfaceMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x007748A0_UserTogglePauseMessage_InitType.cpp
// FUNCTION: 0x007748A0
void UserTogglePauseMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E180_UserTogglePauseMessage_Clone.cpp
// FUNCTION: 0x0077E180
Messages::Message *UserTogglePauseMessage::Clone()
{
    return new UserTogglePauseMessage(*this);
}

// From src/Messaging/0x0077E1F0_UserTogglePauseMessage_GetName.cpp
// FUNCTION: 0x0077E1F0
ECBase::ECString *UserTogglePauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UserTogglePauseMessage");
    return &s_name;
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void HideGUIScreenMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&screenNameStr);
}

// From src/Messaging/0x00774900_RefreshCreditEntriesMessage_InitType.cpp
// FUNCTION: 0x00774900
void RefreshCreditEntriesMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E260_RefreshCreditEntriesMessage_Clone.cpp
// FUNCTION: 0x0077E260
Messages::Message *RefreshCreditEntriesMessage::Clone()
{
    return new RefreshCreditEntriesMessage(*this);
}

// From src/Messaging/0x0077E2D0_RefreshCreditEntriesMessage_GetName.cpp
// FUNCTION: 0x0077E2D0
ECBase::ECString *RefreshCreditEntriesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshCreditEntriesMessage");
    return &s_name;
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void PushGUIScreenMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
}

Messages::ClassInfo PopGUIScreenMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00774960_ShowCreditsMessage_InitType.cpp
// FUNCTION: 0x00774960
void ShowCreditsMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E340_ShowCreditsMessage_Clone.cpp
// FUNCTION: 0x0077E340
Messages::Message *ShowCreditsMessage::Clone()
{
    return new ShowCreditsMessage(*this);
}

// From src/Messaging/0x0077E3B0_ShowCreditsMessage_GetName.cpp
// FUNCTION: 0x0077E3B0
ECBase::ECString *ShowCreditsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCreditsMessage");
    return &s_name;
}

// FUNCTION: 0x007749C0
void AcquireItemMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&itemId);
}

// From src/Messaging/0x007749E0_RimLoadedMessage_RimLoadedMessage.cpp
// FUNCTION: 0x007749E0
RimLoadedMessage::RimLoadedMessage()
{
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

// From src/Messaging/0x00774A40_RimLoadedMessage_InitType.cpp
// FUNCTION: 0x00774A40
void RimLoadedMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E420_RimLoadedMessage_Clone.cpp
// FUNCTION: 0x0077E420
Messages::Message *RimLoadedMessage::Clone()
{
    return new RimLoadedMessage(*this);
}

// From src/Messaging/0x0077E490_RimLoadedMessage_GetName.cpp
// FUNCTION: 0x0077E490
ECBase::ECString *RimLoadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimLoadedMessage");
    return &s_name;
}

// FUNCTION: 0x00774AA0 RimLoadedMessage::RimLoadedMessage

// From src/Messaging/0x00774B10_RimUnloadedMessage_RimUnloadedMessage.cpp
// FUNCTION: 0x00774B10
RimUnloadedMessage::RimUnloadedMessage()
{
}

// From src/Messaging/0x00774B70_RimUnloadedMessage_InitType.cpp
// FUNCTION: 0x00774B70
void RimUnloadedMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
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
void ConsumeTutorialMessage::Read(Messages::DataStream *stream)
{
    stream->ReadBool(&flag4);
}

Messages::ClassInfo CycleFullScreenGUILeftMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x0077E500_RimUnloadedMessage_Clone.cpp
// FUNCTION: 0x0077E500
Messages::Message *RimUnloadedMessage::Clone()
{
    return new RimUnloadedMessage(*this);
}

// From src/Messaging/0x0077E570_RimUnloadedMessage_GetName.cpp
// FUNCTION: 0x0077E570
ECBase::ECString *RimUnloadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimUnloadedMessage");
    return &s_name;
}

// FUNCTION: 0x00774BD0 RimUnloadedMessage::RimUnloadedMessage

// From src/Messaging/0x00774C40_CameraZoomInMessage_InitType.cpp
// FUNCTION: 0x00774C40
void CameraZoomInMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E5E0_CameraZoomInMessage_Clone.cpp
// FUNCTION: 0x0077E5E0
Messages::Message *CameraZoomInMessage::Clone()
{
    return new CameraZoomInMessage(*this);
}

// From src/Messaging/0x0077E650_CameraZoomInMessage_GetName.cpp
// FUNCTION: 0x0077E650
ECBase::ECString *CameraZoomInMessage::GetName()
{
    static ECBase::ECString s_name(L"CameraZoomInMessage");
    return &s_name;
}

// From src/Messaging/0x00774CA0_CameraZoomOutMessage_InitType.cpp
// FUNCTION: 0x00774CA0
void CameraZoomOutMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E6C0_CameraZoomOutMessage_Clone.cpp
// FUNCTION: 0x0077E6C0
Messages::Message *CameraZoomOutMessage::Clone()
{
    return new CameraZoomOutMessage(*this);
}

// From src/Messaging/0x0077E730_CameraZoomOutMessage_GetName.cpp
// FUNCTION: 0x0077E730
ECBase::ECString *CameraZoomOutMessage::GetName()
{
    static ECBase::ECString s_name(L"CameraZoomOutMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUILeftMessage::Read(Messages::DataStream *)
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

// From
// src/Messaging/0x00774D00_PerformAbilityOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774D00
void PerformAbilityOnTargetUnderCursorMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From
// src/Messaging/0x0077E7A0_PerformAbilityOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E7A0
Messages::Message *PerformAbilityOnTargetUnderCursorMessage::Clone()
{
    return new PerformAbilityOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0077E810_PerformAbilityOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E810
ECBase::ECString *PerformAbilityOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnTargetUnderCursorMessage");
    return &s_name;
}

// From src/Messaging/0x00774D60_CancelAbilityTargetingMessage_GetType.cpp
// FUNCTION: 0x00774D60
Messages::ClassInfo *CancelAbilityTargetingMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00774DA0_CancelAbilityTargetingMessage_InitType.cpp
// FUNCTION: 0x00774DA0
void CancelAbilityTargetingMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077E880_CancelAbilityTargetingMessage_Clone.cpp
// FUNCTION: 0x0077E880
Messages::Message *CancelAbilityTargetingMessage::Clone()
{
    return new CancelAbilityTargetingMessage(*this);
}

// From src/Messaging/0x0077E8F0_CancelAbilityTargetingMessage_GetName.cpp
// FUNCTION: 0x0077E8F0
ECBase::ECString *CancelAbilityTargetingMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelAbilityTargetingMessage");
    return &s_name;
}

// From
// src/Messaging/0x00774E00_PerformSecondaryActionOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774E00
Messages::ClassInfo *PerformSecondaryActionOnTargetUnderCursorMessage::GetType() const
{
    return StaticClassInfo();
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

// From
// src/Messaging/0x00774E40_PerformSecondaryActionOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774E40
void PerformSecondaryActionOnTargetUnderCursorMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From
// src/Messaging/0x0077E960_PerformSecondaryActionOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E960
Messages::Message *PerformSecondaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformSecondaryActionOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0077E9D0_PerformSecondaryActionOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E9D0
ECBase::ECString *PerformSecondaryActionOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    return &s_name;
}

// From
// src/Messaging/0x00774EA0_PerformAbilityOnSelectedTargetMessage_GetType.cpp
// FUNCTION: 0x00774EA0
Messages::ClassInfo *PerformAbilityOnSelectedTargetMessage::GetType() const
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x00774EE0_PerformAbilityOnSelectedTargetMessage_InitType.cpp
// FUNCTION: 0x00774EE0
void PerformAbilityOnSelectedTargetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077EA40_PerformAbilityOnSelectedTargetMessage_Clone.cpp
// FUNCTION: 0x0077EA40
Messages::Message *PerformAbilityOnSelectedTargetMessage::Clone()
{
    return new PerformAbilityOnSelectedTargetMessage(*this);
}

// From
// src/Messaging/0x0077EAB0_PerformAbilityOnSelectedTargetMessage_GetName.cpp
// FUNCTION: 0x0077EAB0
ECBase::ECString *PerformAbilityOnSelectedTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnSelectedTargetMessage");
    return &s_name;
}

// From src/Messaging/0x00774F40_PerformAbilityOnPlayerMessage_GetType.cpp
// FUNCTION: 0x00774F40
Messages::ClassInfo *PerformAbilityOnPlayerMessage::GetType() const
{
    return StaticClassInfo();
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
void SetSaveLoadModeMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&saveLoadMode);
}

Messages::ClassInfo DeleteSaveGameMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00774F80_PerformAbilityOnPlayerMessage_InitType.cpp
// FUNCTION: 0x00774F80
void PerformAbilityOnPlayerMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077EB20_PerformAbilityOnPlayerMessage_Clone.cpp
// FUNCTION: 0x0077EB20
Messages::Message *PerformAbilityOnPlayerMessage::Clone()
{
    return new PerformAbilityOnPlayerMessage(*this);
}

// From src/Messaging/0x0077EB90_PerformAbilityOnPlayerMessage_GetName.cpp
// FUNCTION: 0x0077EB90
ECBase::ECString *PerformAbilityOnPlayerMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnPlayerMessage");
    return &s_name;
}

// From src/Messaging/0x00774FE0_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x00774FE0
DisplayFloatyMessage::DisplayFloatyMessage() : objectId(0)
{
    style = 0;
    colour = 0;
    duration = 0.0f;
}

// From src/Messaging/0x00775050_ShowFloatyMessage_GetType.cpp
// FUNCTION: 0x00775050
Messages::ClassInfo *ShowFloatyMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775090_ShowFloatyMessage_InitType.cpp
// FUNCTION: 0x00775090
void ShowFloatyMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077EC00_ShowFloatyMessage_Clone.cpp
// FUNCTION: 0x0077EC00
Messages::Message *ShowFloatyMessage::Clone()
{
    ShowFloatyMessage *p = new ShowFloatyMessage(*this);
    return p;
}

// From src/Messaging/0x0077EC70_ShowFloatyMessage_GetName.cpp
// FUNCTION: 0x0077EC70
ECBase::ECString *ShowFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowFloatyMessage");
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
void DeleteSaveGameMessage::Read(Messages::DataStream *input)
{
    input->ReadInt32(&slot);
    input->ReadInt32(&saveKind);
}

Messages::ClassInfo SaveKeyFrameMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007750F0_HideFloatyMessage_GetType.cpp
// FUNCTION: 0x007750F0
Messages::ClassInfo *HideFloatyMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775130_HideFloatyMessage_InitType.cpp
// FUNCTION: 0x00775130
void HideFloatyMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077ECE0_HideFloatyMessage_Clone.cpp
// FUNCTION: 0x0077ECE0
Messages::Message *HideFloatyMessage::Clone()
{
    return new HideFloatyMessage(*this);
}

// From src/Messaging/0x0077ED50_HideFloatyMessage_GetName.cpp
// FUNCTION: 0x0077ED50
ECBase::ECString *HideFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFloatyMessage");
    return &s_name;
}

// From src/Messaging/0x00775190_ShowAllFloatiesMessage_GetType.cpp
// FUNCTION: 0x00775190
Messages::ClassInfo *ShowAllFloatiesMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007751D0_ShowAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x007751D0
void ShowAllFloatiesMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077EDC0_ShowAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EDC0
Messages::Message *ShowAllFloatiesMessage::Clone()
{
    return new ShowAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EE30_ShowAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EE30
ECBase::ECString *ShowAllFloatiesMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAllFloatiesMessage");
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

// From src/Messaging/0x00775230_HideAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x00775230
void HideAllFloatiesMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077EEA0_HideAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EEA0
Messages::Message *HideAllFloatiesMessage::Clone()
{
    return new HideAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EF10_HideAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EF10
ECBase::ECString *HideAllFloatiesMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAllFloatiesMessage");
    return &s_name;
}

// From src/Messaging/0x00775290_SkipCutsceneMessage_GetType.cpp
// FUNCTION: 0x00775290
Messages::ClassInfo *SkipCutsceneMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007752D0_SkipCutsceneMessage_InitType.cpp
// FUNCTION: 0x007752D0
void SkipCutsceneMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077EF80_SkipCutsceneMessage_Clone.cpp
// FUNCTION: 0x0077EF80
Messages::Message *SkipCutsceneMessage::Clone()
{
    return new SkipCutsceneMessage(*this);
}

// From src/Messaging/0x0077EFF0_SkipCutsceneMessage_GetName.cpp
// FUNCTION: 0x0077EFF0
ECBase::ECString *SkipCutsceneMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipCutsceneMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00775330_SkipMovieMessage_InitType.cpp
// FUNCTION: 0x00775330
void SkipMovieMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F060_SkipMovieMessage_Clone.cpp
// FUNCTION: 0x0077F060
Messages::Message *SkipMovieMessage::Clone()
{
    return new SkipMovieMessage(*this);
}

// From src/Messaging/0x0077F0D0_SkipMovieMessage_GetName.cpp
// FUNCTION: 0x0077F0D0
ECBase::ECString *SkipMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipMovieMessage");
    return &s_name;
}

// From src/Messaging/0x00775390_ShutDownToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775390
void ShutDownToStartMenuMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F140_ShutDownToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F140
Messages::Message *ShutDownToStartMenuMessage::Clone()
{
    return new ShutDownToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F1B0_ShutDownToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F1B0
ECBase::ECString *ShutDownToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ShutDownToStartMenuMessage");
    return &s_name;
}

Messages::ClassInfo DeleteHeroMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007753F0_LeftThumbstickMessage_GetType.cpp
// FUNCTION: 0x007753F0
Messages::ClassInfo *LeftThumbstickMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775430_LeftThumbstickMessage_InitType.cpp
// FUNCTION: 0x00775430
void LeftThumbstickMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F220_LeftThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F220
Messages::Message *LeftThumbstickMessage::Clone()
{
    return new LeftThumbstickMessage(*this);
}

// From src/Messaging/0x0077F290_LeftThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F290
ECBase::ECString *LeftThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"LeftThumbstickMessage");
    return &s_name;
}

// From src/Messaging/0x00775490_RightThumbstickMessage_GetType.cpp
// FUNCTION: 0x00775490
Messages::ClassInfo *RightThumbstickMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007754D0_RightThumbstickMessage_InitType.cpp
// FUNCTION: 0x007754D0
void RightThumbstickMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F300_RightThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F300
Messages::Message *RightThumbstickMessage::Clone()
{
    return new RightThumbstickMessage(*this);
}

// From src/Messaging/0x0077F370_RightThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F370
ECBase::ECString *RightThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"RightThumbstickMessage");
    return &s_name;
}

// From src/Messaging/0x00775530_TeleportPlayerMessage_GetType.cpp
// FUNCTION: 0x00775530
Messages::ClassInfo *TeleportPlayerMessage::GetType() const
{
    return StaticClassInfo();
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

// From src/Messaging/0x00775570_TeleportPlayerMessage_InitType.cpp
// FUNCTION: 0x00775570
void TeleportPlayerMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F3E0_TeleportPlayerMessage_Clone.cpp
// FUNCTION: 0x0077F3E0
Messages::Message *TeleportPlayerMessage::Clone()
{
    return new TeleportPlayerMessage(*this);
}

// From src/Messaging/0x0077F450_TeleportPlayerMessage_GetName.cpp
// FUNCTION: 0x0077F450
ECBase::ECString *TeleportPlayerMessage::GetName()
{
    static ECBase::ECString s_name(L"TeleportPlayerMessage");
    return &s_name;
}

// From src/Messaging/0x007755D0_DeathResurrectPartyMessage_GetType.cpp
// FUNCTION: 0x007755D0
Messages::ClassInfo *DeathResurrectPartyMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775610_DeathResurrectPartyMessage_InitType.cpp
// FUNCTION: 0x00775610
void DeathResurrectPartyMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F4C0_DeathResurrectPartyMessage_Clone.cpp
// FUNCTION: 0x0077F4C0
Messages::Message *DeathResurrectPartyMessage::Clone()
{
    return new DeathResurrectPartyMessage(*this);
}

// From src/Messaging/0x0077F530_DeathResurrectPartyMessage_GetName.cpp
// FUNCTION: 0x0077F530
ECBase::ECString *DeathResurrectPartyMessage::GetName()
{
    static ECBase::ECString s_name(L"DeathResurrectPartyMessage");
    return &s_name;
}

// From src/Messaging/0x00775670_ExitToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775670
void ExitToStartMenuMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F5A0_ExitToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F5A0
Messages::Message *ExitToStartMenuMessage::Clone()
{
    return new ExitToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F610_ExitToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F610
ECBase::ECString *ExitToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ExitToStartMenuMessage");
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
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x007757A0_SetClientOptionMessage_Read.cpp
// FUNCTION: 0x007757A0
void SetClientOptionMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&this->name);
    stream->ReadString(&this->value);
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
void ImportHeroMessage::Read(Messages::DataStream *input)
{
    input->ReadInt32(&heroIndex);
    input->ReadUInt32(&saveIndex);
}

Messages::ClassInfo UsePlotActionMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x0077F680_SetClientOptionMessage_Clone.cpp
// FUNCTION: 0x0077F680
Messages::Message *SetClientOptionMessage::Clone()
{
    return new SetClientOptionMessage(*this);
}

// From src/Messaging/0x0077F6F0_SetClientOptionMessage_GetName.cpp
// FUNCTION: 0x0077F6F0
ECBase::ECString *SetClientOptionMessage::GetName()
{
    static ECBase::ECString s_name(L"SetClientOptionMessage");
    return &s_name;
}

// FUNCTION: 0x007757D0 SetClientOptionMessage::SetClientOptionMessage

// The constructors store the vftable; the original destructor omits that store.
class __declspec(novtable) SetClientOptionMessage;

// FUNCTION: 0x00775850
SetClientOptionMessage::~SetClientOptionMessage()
{
}

// From src/Messaging/0x007758C0_RestoreDefaultsMessage_InitType.cpp
// FUNCTION: 0x007758C0
void RestoreDefaultsMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F780_RestoreDefaultsMessage_Clone.cpp
// FUNCTION: 0x0077F780
Messages::Message *RestoreDefaultsMessage::Clone()
{
    return new RestoreDefaultsMessage(*this);
}

// From src/Messaging/0x0077F7F0_RestoreDefaultsMessage_GetName.cpp
// FUNCTION: 0x0077F7F0
ECBase::ECString *RestoreDefaultsMessage::GetName()
{
    static ECBase::ECString s_name(L"RestoreDefaultsMessage");
    return &s_name;
}

// From src/Messaging/0x00775920_CharGenGoBackMessage_GetType.cpp
// FUNCTION: 0x00775920
Messages::ClassInfo *CharGenGoBackMessage::GetType() const
{
    return StaticClassInfo();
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
void UsePlotActionMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&plotActionIndex);
}

Messages::ClassInfo AcquireItemMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00775960_CharGenGoBackMessage_InitType.cpp
// FUNCTION: 0x00775960
void CharGenGoBackMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F860_CharGenGoBackMessage_Clone.cpp
// FUNCTION: 0x0077F860
Messages::Message *CharGenGoBackMessage::Clone()
{
    return new CharGenGoBackMessage(*this);
}

// From
// src/Messaging/0x00775850_SetClientOptionMessage_SetClientOptionMessage.cpp
// From src/Messaging/0x0077F8D0_CharGenGoBackMessage_GetName.cpp
// FUNCTION: 0x0077F8D0
ECBase::ECString *CharGenGoBackMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenGoBackMessage");
    return &s_name;
}

// From src/Messaging/0x007759C0_HideAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x007759C0
void HideAbilityHeaderMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077F940_HideAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077F940
Messages::Message *HideAbilityHeaderMessage::Clone()
{
    return new HideAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077F9B0_HideAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077F9B0
ECBase::ECString *HideAbilityHeaderMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAbilityHeaderMessage");
    return &s_name;
}

// FUNCTION: 0x00775A20
void HideAbilityHeaderMessage::Read(Messages::DataStream *input)
{
    input->ReadInt16(&abilityHeaderId);
    input->ReadUInt8(&abilityType);
}

// From src/Messaging/0x00775A50_ShowAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x00775A50
Messages::ClassInfo *ShowAbilityHeaderMessage::GetType() const
{
    return StaticClassInfo();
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

// From src/Messaging/0x00775A90_ShowAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x00775A90
void ShowAbilityHeaderMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077FA20_ShowAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077FA20
Messages::Message *ShowAbilityHeaderMessage::Clone()
{
    return new ShowAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077FA90_ShowAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077FA90
ECBase::ECString *ShowAbilityHeaderMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAbilityHeaderMessage");
    return &s_name;
}

// From src/Messaging/0x00775AF0_ShowAllGuiLabelsMessage_GetType.cpp
// FUNCTION: 0x00775AF0
Messages::ClassInfo *ShowAllGuiLabelsMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775B30_ShowAllGuiLabelsMessage_InitType.cpp
// FUNCTION: 0x00775B30
void ShowAllGuiLabelsMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077FB00_ShowAllGuiLabelsMessage_Clone.cpp
// FUNCTION: 0x0077FB00
Messages::Message *ShowAllGuiLabelsMessage::Clone()
{
    return new ShowAllGuiLabelsMessage(*this);
}

// From src/Messaging/0x0077FB70_ShowAllGuiLabelsMessage_GetName.cpp
// FUNCTION: 0x0077FB70
ECBase::ECString *ShowAllGuiLabelsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAllGuiLabelsMessage");
    return &s_name;
}

// FUNCTION: 0x00775B90
void DeleteHeroMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&field_0x4);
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
void AcquireAllItemsMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&sourceId);
}

Messages::ClassInfo DropItemMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00775BB0_RawInputMessage_GetType.cpp
// FUNCTION: 0x00775BB0
Messages::ClassInfo *RawInputMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775BF0_RawInputMessage_InitType.cpp
// FUNCTION: 0x00775BF0
void RawInputMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077FBE0_RawInputMessage_Clone.cpp
// FUNCTION: 0x0077FBE0
Messages::Message *RawInputMessage::Clone()
{
    return new RawInputMessage(*this);
}

// From src/Messaging/0x0077FC50_RawInputMessage_GetName.cpp
// FUNCTION: 0x0077FC50
ECBase::ECString *RawInputMessage::GetName()
{
    static ECBase::ECString s_name(L"RawInputMessage");
    return &s_name;
}

// From
// src/Messaging/0x00775C50_EnableKeyRemappingMessage_EnableKeyRemappingMessage.cpp
// FUNCTION: 0x00775C50
EnableKeyRemappingMessage::EnableKeyRemappingMessage()
{
    bindingSlot = 0;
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
void DropItemMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&itemId);
}

Messages::ClassInfo EquipItemMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00775CB0_EnableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775CB0
Messages::ClassInfo *EnableKeyRemappingMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775CF0_EnableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775CF0
void EnableKeyRemappingMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00775D50
void AreaTransitionMessage::Read(Messages::DataStream *input)
{
    input->ReadString(&fromAreaTag);
    input->ReadUInt32(&toPinIndex);
}

// From src/Messaging/0x0077FCC0_EnableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FCC0
Messages::Message *EnableKeyRemappingMessage::Clone()
{
    return new EnableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FD30_EnableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FD30
ECBase::ECString *EnableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"EnableKeyRemappingMessage");
    return &s_name;
}

// FUNCTION: 0x00775D80 EnableKeyRemappingMessage::EnableKeyRemappingMessage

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
void EquipItemMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&itemId);
    input->ReadUInt32(&equipSlot);
}

Messages::ClassInfo UnequipItemMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00775DF0_DisableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775DF0
Messages::ClassInfo *DisableKeyRemappingMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775E30_DisableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775E30
void DisableKeyRemappingMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077FDA0_DisableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FDA0
Messages::Message *DisableKeyRemappingMessage::Clone()
{
    return new DisableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FE10_DisableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FE10
ECBase::ECString *DisableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"DisableKeyRemappingMessage");
    return &s_name;
}

// From src/Messaging/0x00775E90_SubmitPartyChangesMessage_InitType.cpp
// FUNCTION: 0x00775E90
void SubmitPartyChangesMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077FE80_SubmitPartyChangesMessage_Clone.cpp
// FUNCTION: 0x0077FE80
Messages::Message *SubmitPartyChangesMessage::Clone()
{
    return new SubmitPartyChangesMessage(*this);
}

// From src/Messaging/0x0077FEF0_SubmitPartyChangesMessage_GetName.cpp
// FUNCTION: 0x0077FEF0
ECBase::ECString *SubmitPartyChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"SubmitPartyChangesMessage");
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
void UnequipItemMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&itemId);
}

Messages::ClassInfo SwitchWeaponSetNowMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00775EF0_ClearPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00775EF0
void ClearPartyPickerMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0077FF60_ClearPartyPickerMessage_Clone.cpp
// FUNCTION: 0x0077FF60
Messages::Message *ClearPartyPickerMessage::Clone()
{
    return new ClearPartyPickerMessage(*this);
}

// From src/Messaging/0x0077FFD0_ClearPartyPickerMessage_GetName.cpp
// FUNCTION: 0x0077FFD0
ECBase::ECString *ClearPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearPartyPickerMessage");
    return &s_name;
}

// From src/Messaging/0x00775F50_OpenConsoleMessage_GetType.cpp
// FUNCTION: 0x00775F50
Messages::ClassInfo *OpenConsoleMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00775F90_OpenConsoleMessage_InitType.cpp
// FUNCTION: 0x00775F90
void OpenConsoleMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00780040_OpenConsoleMessage_Clone.cpp
// FUNCTION: 0x00780040
Messages::Message *OpenConsoleMessage::Clone()
{
    return new OpenConsoleMessage(*this);
}

// From src/Messaging/0x007800B0_OpenConsoleMessage_GetName.cpp
// FUNCTION: 0x007800B0
ECBase::ECString *OpenConsoleMessage::GetName()
{
    static ECBase::ECString s_name(L"OpenConsoleMessage");
    return &s_name;
}

// From src/Messaging/0x00775FF0_PerformAbilityMessage_Create.cpp
// FUNCTION: 0x00775FF0
Messages::Message *PerformAbilityMessage::Create()
{
    return new PerformAbilityMessage();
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
void SwitchWeaponSetNowMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&weaponSet);
}

Messages::ClassInfo DisplayContextMenuMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00776070_GiftItemMessage_Create.cpp
// FUNCTION: 0x00776070
Messages::Message *GiftItemMessage::Create()
{
    return new GiftItemMessage();
}

// From src/Messaging/0x007760F0_RequestTargetMessage_Create.cpp
// FUNCTION: 0x007760F0
Messages::Message *RequestTargetMessage::Create()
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
Messages::Message *SelectResponseMessage::Create()
{
    SelectResponseMessage *p = new SelectResponseMessage();
    return p;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayContextMenuMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00776250_SelectCharacterMessage_Create.cpp
// FUNCTION: 0x00776250
Messages::Message *SelectCharacterMessage::Create(void)
{
    return new SelectCharacterMessage();
}

// From src/Messaging/0x007762D0_SelectNextCharacterMessage_Create.cpp
// FUNCTION: 0x007762D0
Messages::Message *SelectNextCharacterMessage::Create()
{
    return new SelectNextCharacterMessage();
}

// From src/Messaging/0x00776330_SelectPreviousCharacterMessage_Create.cpp
// FUNCTION: 0x00776330
Messages::Message *SelectPreviousCharacterMessage::Create()
{
    return new SelectPreviousCharacterMessage();
}

// From src/Messaging/0x00776390_SelectPartyMemberIndexMessage_Create.cpp
// FUNCTION: 0x00776390
Messages::Message *SelectPartyMemberIndexMessage::Create()
{
    SelectPartyMemberIndexMessage *p = new SelectPartyMemberIndexMessage();
    if (p)
    {
        p->partyMemberIndex = 0;
        p->toggleSelection = false;
    }
    return p;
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

// From src/Messaging/0x00776410_ToggleFullPartySelectMessage_Create.cpp
// FUNCTION: 0x00776410
Messages::Message *ToggleFullPartySelectMessage::Create()
{
    return new ToggleFullPartySelectMessage();
}

// From src/Messaging/0x00776470_ToggleHoldPartyMessage_Create.cpp
// FUNCTION: 0x00776470
Messages::Message *ToggleHoldPartyMessage::Create()
{
    return new ToggleHoldPartyMessage();
}

// From src/Messaging/0x007764D0_SelectPartyMemberUnderCursorMessage_Create.cpp
// FUNCTION: 0x007764D0
Messages::Message *SelectPartyMemberUnderCursorMessage::Create()
{
    return new SelectPartyMemberUnderCursorMessage();
}

// From src/Messaging/0x00776550_SelectHostileUnderCursorMessage_Create.cpp
// FUNCTION: 0x00776550
Messages::Message *SelectHostileUnderCursorMessage::Create()
{
    return new SelectHostileUnderCursorMessage();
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

Messages::ClassInfo InventoryClosedMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007765B0_ShowPartyPickerMessage_Create.cpp
// FUNCTION: 0x007765B0
Messages::Message *ShowPartyPickerMessage::Create()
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void InventoryClosedMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x007766D0_CenterOnObjectMessage_Create.cpp
// FUNCTION: 0x007766D0
Messages::Message *CenterOnObjectMessage::Create()
{
    return new CenterOnObjectMessage();
}

// From src/Messaging/0x00776750_SetGameModeMessage_Create.cpp
// FUNCTION: 0x00776750
Messages::Message *SetGameModeMessage::Create()
{
    return new SetGameModeMessage();
}

// From src/Messaging/0x007767D0_AcceptChantersQuestMessage_Create.cpp
// FUNCTION: 0x007767D0
Messages::Message *AcceptChantersQuestMessage::Create()
{
    return new AcceptChantersQuestMessage();
}

// From src/Messaging/0x00776850_ClearChanterBoardMessage_Create.cpp
// FUNCTION: 0x00776850
Messages::Message *ClearChanterBoardMessage::Create()
{
    return new ClearChanterBoardMessage();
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
void SelectCharacterMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&characterId);
}

Messages::ClassInfo SelectNextCharacterMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007768B0_ApplyPartyPickerChangesMessage_Create.cpp
// FUNCTION: 0x007768B0
Messages::Message *ApplyPartyPickerChangesMessage::Create()
{
    return new ApplyPartyPickerChangesMessage();
}

// From src/Messaging/0x00776910_WorldMapClosedMessage_Create.cpp
// FUNCTION: 0x00776910
Messages::Message *WorldMapClosedMessage::Create()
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
Messages::Message *MakeDonationMessage::Create()
{
    return new MakeDonationMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCharacterMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00776A70_MarkCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776A70
Messages::Message *MarkCodexAsReadMessage::Create()
{
    return new MarkCodexAsReadMessage();
}

// From src/Messaging/0x00776AE0_MarkAllCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776AE0
Messages::Message *MarkAllCodexAsReadMessage::Create()
{
    return new MarkAllCodexAsReadMessage();
}

// From src/Messaging/0x00776B40_PerformDefaultActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776B40
Messages::Message *PerformDefaultActionOnTargetMessage::Create()
{
    return new PerformDefaultActionOnTargetMessage();
}

// From
// src/Messaging/0x00776BA0_PerformSecondaryActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776BA0
Messages::Message *PerformSecondaryActionOnTargetMessage::Create()
{
    return new PerformSecondaryActionOnTargetMessage();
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

// From src/Messaging/0x00776C00_PreMoveCharacterToLocationMessage_Create.cpp
// FUNCTION: 0x00776C00
Messages::Message *PreMoveCharacterToLocationMessage::Create()
{
    return new PreMoveCharacterToLocationMessage();
}

// From src/Messaging/0x00776C60_MoveCharacterToLocationMessage_Create.cpp
// FUNCTION: 0x00776C60
Messages::Message *MoveCharacterToLocationMessage::Create()
{
    return new MoveCharacterToLocationMessage();
}

// From src/Messaging/0x00776CC0_ToggleRunWalkMessage_Create.cpp
// FUNCTION: 0x00776CC0
Messages::Message *ToggleRunWalkMessage::Create()
{
    return new ToggleRunWalkMessage();
}

// From src/Messaging/0x00776D20_ToggleTacticalCameraMessage_Create.cpp
// FUNCTION: 0x00776D20
Messages::Message *ToggleTacticalCameraMessage::Create()
{
    return new ToggleTacticalCameraMessage();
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

// From src/Messaging/0x00776D80_FocusCameraOnObject_Create.cpp
// FUNCTION: 0x00776D80
Messages::Message *FocusCameraOnObject::Create()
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
Messages::Message *GUICursorLeftButtonDownMessage::Create()
{
    return new GUICursorLeftButtonDownMessage();
}

// From src/Messaging/0x00776EC0_GUICursorLeftButtonUpMessage_Create.cpp
// FUNCTION: 0x00776EC0
Messages::Message *GUICursorLeftButtonUpMessage::Create()
{
    return new GUICursorLeftButtonUpMessage();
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
Messages::Message *GUICursorMiddleButtonUpMessage::Create()
{
    return new GUICursorMiddleButtonUpMessage();
}

// From src/Messaging/0x00777040_GUICursorMiddleButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777040
Messages::Message *GUICursorMiddleButtonDblClickMessage::Create()
{
    return new GUICursorMiddleButtonDblClickMessage();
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
void SelectPartyMemberUnderCursorMessage::Read(Messages::DataStream *stream)
{
    stream->ReadBool(&flag4);
}

Messages::ClassInfo SelectHostileUnderCursorMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007770A0_GUICursorRightButtonDownMessage_Create.cpp
// FUNCTION: 0x007770A0
Messages::Message *GUICursorRightButtonDownMessage::Create()
{
    return new GUICursorRightButtonDownMessage();
}

// From src/Messaging/0x00777100_GUICursorRightButtonUpMessage_Create.cpp
// FUNCTION: 0x00777100
Messages::Message *GUICursorRightButtonUpMessage::Create()
{
    return new GUICursorRightButtonUpMessage();
}

// From src/Messaging/0x00777160_GUICursorRightButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777160
Messages::Message *GUICursorRightButtonDblClickMessage::Create()
{
    return new GUICursorRightButtonDblClickMessage();
}

// From src/Messaging/0x007771C0_GUICursorMovedMessage_Create.cpp
// FUNCTION: 0x007771C0
Messages::Message *GUICursorMovedMessage::Create()
{
    return new GUICursorMovedMessage();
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

// From src/Messaging/0x00777220_GUICursorScrollUpMessage_Create.cpp
// FUNCTION: 0x00777220
Messages::Message *GUICursorScrollUpMessage::Create()
{
    return new GUICursorScrollUpMessage();
}

// From src/Messaging/0x00777280_GUICursorScrollDownMessage_Create.cpp
// FUNCTION: 0x00777280
Messages::Message *GUICursorScrollDownMessage::Create()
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
Messages::Message *SelectNextUsableObjectMessage::Create()
{
    return new SelectNextUsableObjectMessage();
}

// From src/Messaging/0x007774C0_SelectPreviousUsableObjectMessage_Create.cpp
// FUNCTION: 0x007774C0
Messages::Message *SelectPreviousUsableObjectMessage::Create()
{
    return new SelectPreviousUsableObjectMessage();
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
Messages::Message *IsValidTargetMessage::Create()
{
    return new IsValidTargetMessage();
}

// From src/Messaging/0x00777660_SetFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777660
Messages::Message *SetFullScreenGUIMessage::Create()
{
    return new SetFullScreenGUIMessage();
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
void CenterOnObjectMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&objectId);
}

Messages::ClassInfo AcceptChantersQuestMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007776D0_ToggleFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x007776D0
Messages::Message *ToggleFullScreenGUIMessage::Create()
{
    return new ToggleFullScreenGUIMessage();
}

// From src/Messaging/0x00777740_DisplayLastFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777740
Messages::Message *DisplayLastFullScreenGUIMessage::Create()
{
    return new DisplayLastFullScreenGUIMessage();
}

// From src/Messaging/0x007777A0_HideFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x007777A0
Messages::Message *HideFullScreenGUIMessage::Create()
{
    return new HideFullScreenGUIMessage();
}

// From src/Messaging/0x00777800_ToggleMainInterfaceMessage_Create.cpp
// FUNCTION: 0x00777800
Messages::Message *ToggleMainInterfaceMessage::Create()
{
    return new ToggleMainInterfaceMessage();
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
void AcceptChantersQuestMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&questIndex);
}

Messages::ClassInfo ClearChanterBoardMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00777860_HideGUIScreenMessage_Create.cpp
// FUNCTION: 0x00777860
Messages::Message *HideGUIScreenMessage::Create()
{
    return new HideGUIScreenMessage();
}

// From src/Messaging/0x007778D0_PushGUIScreenMessage_Create.cpp
// FUNCTION: 0x007778D0
Messages::Message *PushGUIScreenMessage::Create()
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
Messages::Message *ConsumeTutorialMessage::Create()
{
    return new ConsumeTutorialMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearChanterBoardMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00777A20_CycleFullScreenGUILeftMessage_Create.cpp
// FUNCTION: 0x00777A20
Messages::Message *CycleFullScreenGUILeftMessage::Create()
{
    return new CycleFullScreenGUILeftMessage();
}

// From src/Messaging/0x00777A80_CycleFullScreenGUIRightMessage_Create.cpp
// FUNCTION: 0x00777A80
Messages::Message *CycleFullScreenGUIRightMessage::Create()
{
    return new CycleFullScreenGUIRightMessage();
}

// From src/Messaging/0x00777AE0_SetSaveLoadModeMessage_Create.cpp
// FUNCTION: 0x00777AE0
Messages::Message *SetSaveLoadModeMessage::Create()
{
    return new SetSaveLoadModeMessage();
}

// From src/Messaging/0x00777B60_SaveGameMessage_Create.cpp
// FUNCTION: 0x00777B60
Messages::Message *SaveGameMessage::Create()
{
    return new SaveGameMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ApplyPartyPickerChangesMessage::Read(Messages::DataStream *)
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

// From src/Messaging/0x00777BD0_LoadGameMessage_Create.cpp
// FUNCTION: 0x00777BD0
Messages::Message *LoadGameMessage::Create()
{
    return new LoadGameMessage();
}

// From src/Messaging/0x00777C50_ResumeGameMessage_Create.cpp
// FUNCTION: 0x00777C50
Messages::Message *ResumeGameMessage::Create()
{
    return new ResumeGameMessage();
}

// From src/Messaging/0x00777CB0_LoadExternalSaveMessage_Create.cpp
// FUNCTION: 0x00777CB0
Messages::Message *LoadExternalSaveMessage::Create()
{
    return new LoadExternalSaveMessage();
}

// From src/Messaging/0x00777D20_DeleteSaveGameMessage_Create.cpp
// FUNCTION: 0x00777D20
Messages::Message *DeleteSaveGameMessage::Create()
{
    return new DeleteSaveGameMessage();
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
void MakeDonationMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&donationAmount);
}

Messages::ClassInfo MarkCodexAsReadMessage::s_classInfo = {-1, 0};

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
Messages::Message *RefreshHeroesForImportMessage::Create()
{
    return new RefreshHeroesForImportMessage();
}

// From src/Messaging/0x00777EC0_SelectHeroMessage_Create.cpp
// FUNCTION: 0x00777EC0
Messages::Message *SelectHeroMessage::Create(void)
{
    return new SelectHeroMessage();
}

// From src/Messaging/0x00777F40_DeleteHeroMessage_Create.cpp
// FUNCTION: 0x00777F40
Messages::Message *DeleteHeroMessage::Create(void)
{
    return new DeleteHeroMessage();
}

// From src/Messaging/0x00777FC0_UpdateHeroAppearanceMessage_Create.cpp
// FUNCTION: 0x00777FC0
Messages::Message *UpdateHeroAppearanceMessage::Create()
{
    return new UpdateHeroAppearanceMessage();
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
void MarkCodexAsReadMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
}

Messages::ClassInfo MarkAllCodexAsReadMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00778040_ImportHeroMessage_Create.cpp
// FUNCTION: 0x00778040
Messages::Message *ImportHeroMessage::Create()
{
    return new ImportHeroMessage();
}

// From src/Messaging/0x007780C0_CharGenUpdateBeardMessage_Create.cpp
// FUNCTION: 0x007780C0
Messages::Message *CharGenUpdateBeardMessage::Create()
{
    return new CharGenUpdateBeardMessage();
}

// From src/Messaging/0x00778130_UsePlotActionMessage_Create.cpp
// FUNCTION: 0x00778130
Messages::Message *UsePlotActionMessage::Create()
{
    return new UsePlotActionMessage();
}

// From src/Messaging/0x007781B0_CameraZoomInMessage_Create.cpp
// FUNCTION: 0x007781B0
Messages::Message *CameraZoomInMessage::Create()
{
    return new CameraZoomInMessage();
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

// From src/Messaging/0x00778210_CameraZoomOutMessage_Create.cpp
// FUNCTION: 0x00778210
Messages::Message *CameraZoomOutMessage::Create()
{
    return new CameraZoomOutMessage();
}

// From
// src/Messaging/0x00778270_PerformAbilityOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778270
Messages::Message *PerformAbilityOnTargetUnderCursorMessage::Create()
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

// From src/Messaging/0x00778390_PerformAbilityOnPlayerMessage_Create.cpp
// FUNCTION: 0x00778390
Messages::Message *PerformAbilityOnPlayerMessage::Create()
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

// From src/Messaging/0x00778530_HideContextMenuMessage_Create.cpp
// FUNCTION: 0x00778530
Messages::Message *HideContextMenuMessage::Create()
{
    return new HideContextMenuMessage();
}

// From src/Messaging/0x00778590_PerformUseObjectMessage_Create.cpp
// FUNCTION: 0x00778590
Messages::Message *PerformUseObjectMessage::Create()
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
Messages::Message *PauseMessage::Create()
{
    return new PauseMessage();
}

// From src/Messaging/0x007786D0_UnpauseMessage_Create.cpp
// FUNCTION: 0x007786D0
Messages::Message *UnpauseMessage::Create()
{
    return new UnpauseMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UserTogglePauseMessage::Read(Messages::DataStream *)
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

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimLoadedMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&rimName);
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimUnloadedMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
}

// From src/Messaging/0x00778730_UserTogglePauseMessage_Create.cpp
// FUNCTION: 0x00778730
Messages::Message *UserTogglePauseMessage::Create()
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
Messages::Message *ShowCreditsMessage::Create(void)
{
    return new ShowCreditsMessage();
}

// From src/Messaging/0x00778870_AcquireItemMessage_Create.cpp
// FUNCTION: 0x00778870
Messages::Message *AcquireItemMessage::Create()
{
    return new AcquireItemMessage();
}

// From src/Messaging/0x007788F0_AcquireAllItemsMessage_Create.cpp
// FUNCTION: 0x007788F0
Messages::Message *AcquireAllItemsMessage::Create()
{
    return new AcquireAllItemsMessage();
}

Messages::ClassInfo RimUnloadedMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00778970_DropItemMessage_Create.cpp
// FUNCTION: 0x00778970
Messages::Message *DropItemMessage::Create()
{
    DropItemMessage *p = new DropItemMessage();
    return p;
}

// From src/Messaging/0x007789F0_EquipItemMessage_Create.cpp
// FUNCTION: 0x007789F0
Messages::Message *EquipItemMessage::Create()
{
    return new EquipItemMessage();
}

// From src/Messaging/0x00778A70_UnequipItemMessage_Create.cpp
// FUNCTION: 0x00778A70
Messages::Message *UnequipItemMessage::Create()
{
    return new UnequipItemMessage();
}

// From src/Messaging/0x00778AF0_SwitchWeaponSetMessage_Create.cpp
// FUNCTION: 0x00778AF0
Messages::Message *SwitchWeaponSetMessage::Create()
{
    return new SwitchWeaponSetMessage();
}

// From src/Messaging/0x00778B70_SwitchWeaponSetNowMessage_Create.cpp
// FUNCTION: 0x00778B70
Messages::Message *__cdecl SwitchWeaponSetNowMessage::Create()
{
    return new SwitchWeaponSetNowMessage();
}

Messages::ClassInfo CameraZoomInMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00778BF0_DisplayFloatyMessage_Create.cpp
// FUNCTION: 0x00778BF0
Messages::Message *DisplayFloatyMessage::Create()
{
    return new DisplayFloatyMessage();
}

// From src/Messaging/0x00778C60_ShowFloatyMessage_Create.cpp
// FUNCTION: 0x00778C60
Messages::GameMessage *ShowFloatyMessage::Create()
{
    return new ShowFloatyMessage();
}

// From src/Messaging/0x00778CE0_HideFloatyMessage_Create.cpp
// FUNCTION: 0x00778CE0
Messages::Message *HideFloatyMessage::Create()
{
    return new HideFloatyMessage();
}

// From src/Messaging/0x00778D40_ShowAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778D40
Messages::Message *ShowAllFloatiesMessage::Create()
{
    return new ShowAllFloatiesMessage();
}

// From src/Messaging/0x00778DC0_HideAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778DC0
Messages::Message *HideAllFloatiesMessage::Create()
{
    return new HideAllFloatiesMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomInMessage::Read(Messages::DataStream *)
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
Messages::Message *RimLoadedMessage::Create()
{
    return new RimLoadedMessage();
}

// From src/Messaging/0x00778F50_RimUnloadedMessage_Create.cpp
// FUNCTION: 0x00778F50
Messages::Message *RimUnloadedMessage::Create()
{
    return new RimUnloadedMessage();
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

// From src/Messaging/0x00778FC0_ShutDownToStartMenuMessage_Create.cpp
// FUNCTION: 0x00778FC0
Messages::Message *ShutDownToStartMenuMessage::Create()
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
Messages::Message *TeleportPlayerMessage::Create()
{
    return new TeleportPlayerMessage();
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

// From src/Messaging/0x00779140_DeathResurrectPartyMessage_Create.cpp
// FUNCTION: 0x00779140
Messages::Message *DeathResurrectPartyMessage::Create()
{
    return new DeathResurrectPartyMessage();
}

// From src/Messaging/0x007791A0_ExitToStartMenuMessage_Create.cpp
// FUNCTION: 0x007791A0
Messages::Message *ExitToStartMenuMessage::Create()
{
    return new ExitToStartMenuMessage();
}

// From src/Messaging/0x00779200_CharGenGoBackMessage_Create.cpp
// FUNCTION: 0x00779200
Messages::Message *CharGenGoBackMessage::Create()
{
    return new CharGenGoBackMessage();
}

// From src/Messaging/0x00779260_SetClientOptionMessage_Create.cpp
// FUNCTION: 0x00779260
Messages::Message *SetClientOptionMessage::Create()
{
    return new SetClientOptionMessage();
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

// From src/Messaging/0x007792D0_CommitOptionsMessage_Create.cpp
// FUNCTION: 0x007792D0
Messages::Message *CommitOptionsMessage::Create()
{
    return new CommitOptionsMessage();
}

// From src/Messaging/0x00779330_RestoreDefaultsMessage_Create.cpp
// FUNCTION: 0x00779330
Messages::Message *RestoreDefaultsMessage::Create()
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
Messages::Message *PrevPageMessage::Create()
{
    return new PrevPageMessage();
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
void PerformAbilityOnPlayerMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&playerId);
}

Messages::ClassInfo DisplayFloatyMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00779470_TakeScreenshotMessage_Create.cpp
// FUNCTION: 0x00779470
Messages::Message *TakeScreenshotMessage::Create()
{
    return new TakeScreenshotMessage();
}

Messages::ClassInfo ShowFloatyMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007794E0_EnableObjectGlowMessage_Create.cpp
// FUNCTION: 0x007794E0
Messages::Message *EnableObjectGlowMessage::Create()
{
    return new EnableObjectGlowMessage();
}

// From src/Messaging/0x00779540_DisableObjectGlowMessage_Create.cpp
// FUNCTION: 0x00779540
Messages::Message *DisableObjectGlowMessage::Create()
{
    return new DisableObjectGlowMessage();
}

// From src/Messaging/0x007795A0_ShowAllGuiLabelsMessage_Create.cpp
// FUNCTION: 0x007795A0
Messages::Message *ShowAllGuiLabelsMessage::Create()
{
    return new ShowAllGuiLabelsMessage();
}

// From src/Messaging/0x00779620_RawInputMessage_Create.cpp
// FUNCTION: 0x00779620
Messages::Message *RawInputMessage::Create()
{
    return new RawInputMessage();
}

// From src/Messaging/0x007796A0_EnableKeyRemappingMessage_Create.cpp
// FUNCTION: 0x007796A0
Messages::Message *EnableKeyRemappingMessage::Create()
{
    return new EnableKeyRemappingMessage();
}

// From src/Messaging/0x00779710_DisableKeyRemappingMessage_Create.cpp
// FUNCTION: 0x00779710
Messages::Message *DisableKeyRemappingMessage::Create()
{
    return new DisableKeyRemappingMessage();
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
void ShowFloatyMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&floatyId);
}

Messages::ClassInfo ShowAllFloatiesMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00779770_SubmitPartyChangesMessage_Create.cpp
// FUNCTION: 0x00779770
Messages::Message *SubmitPartyChangesMessage::Create()
{
    return new SubmitPartyChangesMessage();
}

// From src/Messaging/0x007797D0_ExitPartyPickerMessage_Create.cpp
// FUNCTION: 0x007797D0
Messages::Message *ExitPartyPickerMessage::Create()
{
    return new ExitPartyPickerMessage();
}

// From src/Messaging/0x00779830_UnselectPartyMemberMessage_Create.cpp
// FUNCTION: 0x00779830
Messages::Message *UnselectPartyMemberMessage::Create()
{
    return new UnselectPartyMemberMessage();
}

// From src/Messaging/0x007798B0_ClearPartyPickerMessage_Create.cpp
// FUNCTION: 0x007798B0
Messages::Message *ClearPartyPickerMessage::Create()
{
    return new ClearPartyPickerMessage();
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
void ShowAllFloatiesMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&showFloaties);
}

Messages::ClassInfo HideAllFloatiesMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x00779910_HideAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779910
Messages::Message *HideAbilityHeaderMessage::Create()
{
    return new HideAbilityHeaderMessage();
}

// From src/Messaging/0x00779990_ShowAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779990
Messages::Message *ShowAbilityHeaderMessage::Create()
{
    return new ShowAbilityHeaderMessage();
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipCutsceneMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipMovieMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TeleportPlayerMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeathResurrectPartyMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitToStartMenuMessage::Read(Messages::DataStream *)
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
void RestoreDefaultsMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&tabIndex);
}

Messages::ClassInfo CharGenGoBackMessage::s_classInfo = {-1, 0};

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
void ShowAbilityHeaderMessage::Read(Messages::DataStream *input)
{
    input->ReadInt16(&abilityHeaderId);
    input->ReadUInt8(&abilityType);
}

Messages::ClassInfo ShowAllGuiLabelsMessage::s_classInfo = {-1, 0};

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
void ShowAllGuiLabelsMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&showLabels);
}

Messages::ClassInfo RawInputMessage::s_classInfo = {-1, 0};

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
void RawInputMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&inputWord);
}

Messages::ClassInfo EnableKeyRemappingMessage::s_classInfo = {-1, 0};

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
void EnableKeyRemappingMessage::Read(Messages::DataStream *input)
{
    input->ReadString(&name);
    input->ReadUInt32(&bindingSlot);
}

Messages::ClassInfo AreaTransitionMessage::s_classInfo = {-1, 0};

Messages::ClassInfo DisableKeyRemappingMessage::s_classInfo = {-1, 0};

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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void OpenConsoleMessage::Read(Messages::DataStream *)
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
void SelectHeroMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&heroIndex);
}

Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo = {-1, 0};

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
void ShowCreditsMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&creditsFileIndex);
}

Messages::ClassInfo CameraZoomOutMessage::s_classInfo = {-1, 0};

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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFloatyMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RightThumbstickMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearPartyPickerMessage::Read(Messages::DataStream *)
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

Messages::ClassInfo PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo = {-1, 0};

Messages::ClassInfo EnableObjectGlowMessage::s_classInfo = {-1, 0};

Messages::ClassInfo DisableObjectGlowMessage::s_classInfo = {-1, 0};

Messages::ClassInfo ExitPartyPickerMessage::s_classInfo = {-1, 0};

Messages::ClassInfo UnselectPartyMemberMessage::s_classInfo = {-1, 0};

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

class __declspec(novtable) DisplayFloatyMessage;

// The original destructor omits the derived vftable store.
class __declspec(novtable) TakeScreenshotMessage;

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableObjectGlowMessage::Read(Messages::DataStream *)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableObjectGlowMessage::Read(Messages::DataStream *)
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


// T::StaticClassInfo() as RegisterFactories calls it out of line for the later messages (the exe's calls go to each
// message's GetType, whose body is the same)
template <class T> inline __declspec(noinline) ClassInfo *__cdecl GetType()
{
    return T::StaticClassInfo();
}

void __cdecl RegisterFactories();

} // namespace Messages
#define REG_INLINE(T)                                                                                                  \
    MessageFactoryRegistry::Get()->RegisterText<T>(L## #T);                                                            \
    Messages::GetBindingTextRegistry()->RegisterBindingText<T>(L## #T);                                                \
    MessageRegistry::Get()->AssignClassId(&T::StaticClassInfo()->id);                                                  \
    Messages::RegisterMessageName(T::StaticClassInfo()->id, L## #T);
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

Messages::Message *Messages::BindingTextRegistry::CreateByHash(unsigned int hash)
{
    BindingTextEntries::iterator it = entries.find(hash);
    if (it != entries.end())
    {
        return it->second.create();
    }
    return 0;
}

// FUNCTION: 0x00AD7E80 `SetGameModeMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7E90 `PerformDefaultActionOnTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7EA0 `PerformSecondaryActionOnTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7EB0 `PreMoveCharacterToLocationMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7EC0 `MoveCharacterToLocationMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7ED0 `ToggleRunWalkMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7EE0 `ToggleTacticalCameraMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7EF0 `CursorMovedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F00 `NextPageMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F10 `PrevPageMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F20 `GUICursorLeftButtonDownMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F30 `GUICursorLeftButtonUpMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F40 `GUICursorLeftButtonDblClickMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F50 `GUICursorMiddleButtonDownMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F60 `GUICursorMiddleButtonUpMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F70 `GUICursorMiddleButtonDblClickMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F80 `GUICursorRightButtonDownMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7F90 `GUICursorRightButtonUpMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7FA0 `GUICursorRightButtonDblClickMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7FB0 `GUICursorMovedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7FC0 `GUICursorScrollUpMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7FD0 `GUICursorScrollDownMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7FE0 `ActivateLinearTargetModeMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7FF0 `ActivateAnalogTargetModeMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8000 `SkipDialogMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8010 `SelectResponseMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8020 `RequestTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8030 `PerformAbilityMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8040 `GiftItemMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8050 `IsValidTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8060 `SelectNextHostileTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8070 `SelectPreviousHostileTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8080 `SelectNextUsableObjectMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8090 `SelectPreviousUsableObjectMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD80A0 `SelectNextCreatureTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD80B0 `SelectPreviousCreatureTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD80C0 `ToggleFullScreenGUIMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD80D0 `DisplayLastFullScreenGUIMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD80E0 `ToggleMainInterfaceMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD80F0 `PopGUIScreenMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8100 `ConsumeTutorialMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8110 `CycleFullScreenGUILeftMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8120 `CycleFullScreenGUIRightMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8130 `SetSaveLoadModeMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8140 `DeleteSaveGameMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8150 `SaveKeyFrameMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8160 `RefreshHeroesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8170 `RefreshHeroesForImportMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8180 `SelectHeroMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8190 `DeleteHeroMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD81A0 `UpdateHeroAppearanceMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD81B0 `ImportHeroMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD81C0 `UsePlotActionMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD81D0 `AcquireItemMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD81E0 `AcquireAllItemsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD81F0 `DropItemMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8200 `EquipItemMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8210 `UnequipItemMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8220 `SwitchWeaponSetNowMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8230 `DisplayContextMenuMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8240 `HideContextMenuMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8250 `PerformUseObjectMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8260 `InventoryClosedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8270 `SelectCharacterMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8280 `SelectNextCharacterMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8290 `SelectPreviousCharacterMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD82A0 `ToggleFullPartySelectMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD82B0 `ToggleHoldPartyMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD82C0 `SelectPartyMemberUnderCursorMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD82D0 `SelectHostileUnderCursorMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD82E0 `CenterOnObjectUnderCursorMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD82F0 `CenterOnMainPartyMemberMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8300 `CenterOnObjectMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8310 `AcceptChantersQuestMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8320 `ClearChanterBoardMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8330 `ApplyPartyPickerChangesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8340 `MakeDonationMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8350 `MarkCodexAsReadMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8360 `MarkAllCodexAsReadMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8370 `PauseMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8380 `UnpauseMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8390 `UserTogglePauseMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD83A0 `RefreshCreditEntriesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD83B0 `ShowCreditsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD83C0 `RimLoadedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD83D0 `RimUnloadedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD83E0 `CameraZoomInMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD83F0 `CameraZoomOutMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8400 `PerformAbilityOnTargetUnderCursorMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8410 `CancelAbilityTargetingMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8420 `PerformSecondaryActionOnTargetUnderCursorMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8430 `PerformAbilityOnSelectedTargetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8440 `PerformAbilityOnPlayerMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8450 `ShowFloatyMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8460 `HideFloatyMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8470 `ShowAllFloatiesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8480 `HideAllFloatiesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8490 `SkipCutsceneMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD84A0 `SkipMovieMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD84B0 `ShutDownToStartMenuMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD84C0 `LeftThumbstickMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD84D0 `RightThumbstickMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD84E0 `TeleportPlayerMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD84F0 `DeathResurrectPartyMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8500 `ExitToStartMenuMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8510 `SetClientOptionMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8520 `RestoreDefaultsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8530 `CharGenGoBackMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8540 `HideAbilityHeaderMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8550 `ShowAbilityHeaderMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8560 `ShowAllGuiLabelsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8570 `RawInputMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8580 `EnableKeyRemappingMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8590 `DisableKeyRemappingMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD85A0 `SubmitPartyChangesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD85B0 `ClearPartyPickerMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD85C0 `OpenConsoleMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''

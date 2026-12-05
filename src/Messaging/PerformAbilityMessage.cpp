// The original translation unit of the object 0x00772620..0x0077B300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "PerformAbilityMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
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
#include "WorldMapClosedMessage.h"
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
#include "VC8StringOperations.h"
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
#include <new>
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

Messages::ClassInfo PerformAbilityMessage::s_classInfo = {-1, 0};

unsigned int PerformAbilityMessage::GetType::s_guard;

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

inline PerformUseObjectMessage::PerformUseObjectMessage(const PerformUseObjectMessage &other)
    : Messages::GameMessage(other)
{
    actorId = other.actorId;
    targetId = other.targetId;
    actionType = other.actionType;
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

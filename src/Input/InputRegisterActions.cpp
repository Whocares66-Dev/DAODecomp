#include "Input.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "LocString.h"

typedef unsigned int *(InputWord::*InputWordSetRefFn)(const unsigned int &);
#define INPUTWORD_SET_MOUSE(obj, val)                                                                                  \
    (((obj).*reinterpret_cast<InputWordSetRefFn>(                                                                      \
                 static_cast<unsigned int *(InputWord::*)(const unsigned int *)>(&InputWord::SetMouse)))(val))
#define INPUTWORD_SET_KEYBOARD(obj, val)                                                                               \
    (((obj).*reinterpret_cast<InputWordSetRefFn>(                                                                      \
                 static_cast<unsigned int *(InputWord::*)(const unsigned int *)>(&InputWord::SetKeyboard)))(val))

// FUNCTION: 0x006E30D0
void __cdecl Input::RegisterActions()
{
    Eclipse::GroupedInputMappings *mappings = Eclipse::GroupedInputMappings::Get();
    mappings->AddAction(L"SelectPartyMember1", LocString(0x5b22au), false, false);
    mappings->AddAction(L"SelectPartyMember2", LocString(0x5b22bu), false, false);
    mappings->AddAction(L"SelectPartyMember3", LocString(0x5b22cu), false, false);
    mappings->AddAction(L"SelectPartyMember4", LocString(0x5b22du), false, false);
    mappings->AddAction(L"SelectPartyMember1Inclusive", LocString(0x5b660u), false, false);
    mappings->AddAction(L"SelectPartyMember2Inclusive", LocString(0x5b661u), false, false);
    mappings->AddAction(L"SelectPartyMember3Inclusive", LocString(0x5b662u), false, false);
    mappings->AddAction(L"SelectPartyMember4Inclusive", LocString(0x5b663u), false, false);
    mappings->AddAction(L"ToggleFullPartySelect", LocString(0x5b22eu), false, false);
    mappings->AddAction(L"SwapWeaponSets", LocString(0x5b22fu), false, false);
    mappings->AddAction(L"ToggleCharacterRecord", LocString(0x5b230u), false, false);
    mappings->AddAction(L"ToggleJournal", LocString(0x5b231u), false, false);
    mappings->AddAction(L"ToggleInventory", LocString(0x5b232u), false, false);
    mappings->AddAction(L"ToggleSkills", LocString(0x5b233u), false, false);
    mappings->AddAction(L"ToggleSpellsTalents", LocString(0x5b234u), false, false);
    mappings->AddAction(L"ToggleMap", LocString(0x5b236u), false, false);
    mappings->AddAction(L"ToggleWorldMap", LocString(0x5b237u), false, false);
    mappings->AddAction(L"ToggleMainMenu", LocString(0x5b238u), false, false);
    mappings->AddAction(L"ToggleTactics", LocString(0x5b239u), false, false);
    mappings->AddAction(L"TogglePause", LocString(0x5b23au), false, false);
    mappings->AddAction(L"QuickSave", LocString(0x5b23bu), false, false);
    mappings->AddAction(L"QuickLoad", LocString(0x5b23cu), false, false);
    mappings->AddAction(L"HighlightObjects", LocString(0x5b23du), false, false);
    mappings->AddAction(L"ActivateQuickslot1", LocString(0x5b23eu), false, false);
    mappings->AddAction(L"ActivateQuickslot2", LocString(0x5b23fu), false, false);
    mappings->AddAction(L"ActivateQuickslot3", LocString(0x5b240u), false, false);
    mappings->AddAction(L"ActivateQuickslot4", LocString(0x5b241u), false, false);
    mappings->AddAction(L"ActivateQuickslot5", LocString(0x5b242u), false, false);
    mappings->AddAction(L"ActivateQuickslot6", LocString(0x5b243u), false, false);
    mappings->AddAction(L"ActivateQuickslot7", LocString(0x5b244u), false, false);
    mappings->AddAction(L"ActivateQuickslot8", LocString(0x5b245u), false, false);
    mappings->AddAction(L"ActivateQuickslot9", LocString(0x5b246u), false, false);
    mappings->AddAction(L"ActivateQuickslot10", LocString(0x5b247u), false, false);
    mappings->AddAction(L"Screenshot", LocString(0x5b248u), false, false);
    mappings->AddAction(L"OpenConsole", LocString(), false, false);
    mappings->AddAction(L"HideMainInterface", LocString(0x5b249u), false, false);
    mappings->AddAction(L"PanCameraUp", LocString(0x5b24au), false, false);
    mappings->AddAction(L"PanCameraDown", LocString(0x5b24bu), false, false);
    mappings->AddAction(L"PanCameraLeft", LocString(0x5b24cu), false, false);
    mappings->AddAction(L"PanCameraRight", LocString(0x5b24du), false, false);
    mappings->AddAction(L"RunCharacterForward", LocString(0x5b24eu), false, false);
    mappings->AddAction(L"RunCharacterBackward", LocString(0x5b24fu), false, false);
    mappings->AddAction(L"RunCharacterLeft", LocString(0x5b250u), false, false);
    mappings->AddAction(L"RunCharacterRight", LocString(0x5b251u), false, false);
    mappings->AddAction(L"ToggleRunWalk", LocString(0x5f696u), false, false);
    mappings->AddAction(L"MoveCameraLeft", LocString(0x5b252u), false, false);
    mappings->AddAction(L"MoveCameraRight", LocString(0x5b253u), false, false);
    mappings->AddAction(L"PanCamera", LocString(0x5b254u), false, false);
    mappings->AddAction(L"ZoomIn", LocString(0x5bf12u), true, false);
    mappings->AddAction(L"ZoomOut", LocString(0x5bf13u), true, false);
    mappings->AddAction(L"PerformPrimaryAction", LocString(), false, true);
    mappings->AddAction(L"PerformSecondaryAction", LocString(), false, true);
    mappings->AddAction(L"ToggleHoldParty", LocString(0x5d828u), false, false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0x14u, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x40000u),
                             L"CursorMovedMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0x15u, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x40000u),
                             L"CursorMovedMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0x16u, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x50000u),
                             L"CursorScrollUpMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0x17u, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x50000u),
                             L"CursorScrollDownMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0xd1u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"NextPageMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0xc9u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"PrevPageMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0x16u, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x50000u),
                             L"GUICursorScrollUpMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0x17u, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x50000u),
                             L"GUICursorScrollDownMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x20000u),
                             L"GUICursorLeftButtonDownMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"GUICursorLeftButtonUpMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x30000u),
                             L"GUICursorLeftButtonDblClickMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xeu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x20000u),
                             L"GUICursorMiddleButtonDownMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xeu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"GUICursorMiddleButtonUpMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xeu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x30000u),
                             L"GUICursorMiddleButtonDblClickMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x20000u),
                             L"GUICursorRightButtonDownMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"GUICursorRightButtonUpMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x30000u),
                             L"GUICursorRightButtonDblClickMessage", true);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x0u), 0x36, false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xeu, 0x0u), 0x37, false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xdu, 0x0u), 0x38, false);
    {
        InputWord state;
        mappings->AddMapping(L"OpenConsole", (INPUTWORD_SET_KEYBOARD(state, 0x20000u), &state.value),
                             L"OpenConsoleMessage", false);
    }
    {
        InputWord state;
        mappings->AddMapping(L"Screenshot", (INPUTWORD_SET_KEYBOARD(state, 0x20000u), &state.value),
                             L"TakeScreenshotMessage", false);
    }
    {
        InputWord state;
        mappings->AddMapping(L"HideMainInterface", (INPUTWORD_SET_KEYBOARD(state, 0x20000u), &state.value),
                             L"ToggleMainInterfaceMessage", false);
    }
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x4u), *InputWord().MakeGamepad(0x10000u),
                             L"DisplayLastFullScreenGUIMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x0u), *InputWord().MakeGamepad(0x10000u),
                             L"SelectNextCharacterMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x1u), *InputWord().MakeGamepad(0x10000u),
                             L"SelectPreviousCharacterMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xau), *InputWord().MakeGamepad(0x10000u),
                             L"PerformDefaultActionOnTargetMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xbu), *InputWord().MakeGamepad(0x10000u),
                             L"PerformSecondaryActionOnTargetMessage", false);
    mappings->AddMapping(L"SelectPartyMember1", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 0 0", false);
    mappings->AddMapping(L"SelectPartyMember2", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 1 0", false);
    mappings->AddMapping(L"SelectPartyMember3", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 2 0", false);
    mappings->AddMapping(L"SelectPartyMember4", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 3 0", false);
    mappings->AddMapping(L"SelectPartyMember1Inclusive", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 0 1", false);
    mappings->AddMapping(L"SelectPartyMember2Inclusive", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 1 1", false);
    mappings->AddMapping(L"SelectPartyMember3Inclusive", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 2 1", false);
    mappings->AddMapping(L"SelectPartyMember4Inclusive", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"SelectPartyMemberIndexMessage 3 1", false);
    mappings->AddMapping(L"ToggleFullPartySelect", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullPartySelectMessage", false);
    mappings->AddMapping(L"ToggleHoldParty", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u), L"ToggleHoldPartyMessage",
                         false);
    mappings->AddMapping(L"SwapWeaponSets", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.SwitchWeaponSet", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x9u), *InputWord().MakeGamepad(0x20000u), L"UnpauseMessage",
                             false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x8u), *InputWord().MakeGamepad(0x20000u), L"UnpauseMessage",
                             false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x8u), *InputWord().MakeGamepad(0x10000u),
                             L"ActivateLinearTargetModeMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x9u), *InputWord().MakeGamepad(0x10000u),
                             L" ActivateAnalogTargetModeMessage", false);
    mappings->AddMapping(L"ZoomIn", INPUTWORD_SET_MOUSE(InputWord(), 0x50000u), L"CameraZoomInMessage", false);
    mappings->AddMapping(L"ZoomOut", INPUTWORD_SET_MOUSE(InputWord(), 0x50000u), L"CameraZoomOutMessage", false);
    mappings->AddInputMapping(L"ZoomIn", 0x17u);
    mappings->AddInputMapping(L"ZoomOut", 0x18u);
    mappings->AddMapping(L"TogglePause", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u), L"UserTogglePauseMessage",
                         false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x5u), *InputWord().MakeGamepad(0x10000u),
                             L"UserTogglePauseMessage", false);
    mappings->AddMapping(L"ToggleCharacterRecord", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage CharacterRecord", false);
    mappings->AddMapping(L"ToggleJournal", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage Journal", false);
    mappings->AddMapping(L"ToggleInventory", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage Inventory", false);
    mappings->AddMapping(L"ToggleSkills", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage Skills", false);
    mappings->AddMapping(L"ToggleSpellsTalents", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage SpellsTalents", false);
    mappings->AddMapping(L"ToggleMap", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u), L"ToggleFullScreenGUIMessage Map",
                         false);
    mappings->AddMapping(L"ToggleWorldMap", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage WorldMap", false);
    mappings->AddMapping(L"ToggleMainMenu", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage MainMenu", false);
    mappings->AddMapping(L"ToggleTactics", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ToggleFullScreenGUIMessage Tactics", false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x0u), 0x4b, false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x100000u), 0x4b, false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"SelectPartyMemberUnderCursorMessage 0", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x100000u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"SelectPartyMemberUnderCursorMessage 1", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"SelectHostileUnderCursorMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x30000u),
                             L"CenterOnObjectUnderCursorMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"StopDragSelectMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x100000u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"StopDragSelectMessage", false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x0u), 0x30, false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x100000u), 0x31, false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x0u), 0x4a, false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xcu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"PerformAbilityOnTargetUnderCursorMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x1u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"CancelAbilityTargetingMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u), *INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                             L"CancelAbilityTargetingMessage", true);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xbu), *InputWord().MakeGamepad(0x10000u),
                             L"CancelAbilityTargetingMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xcu), *InputWord().MakeGamepad(0x10000u),
                             L"PerformAbilityOnSelectedTargetMessage", false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xdu, 0x0u), 0x49, false);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xdu, 0x100000u), 0x49, false);
    mappings->AddMapping(L"PerformPrimaryAction", INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                         L"PerformPrimaryActionOnTargetUnderCursorMessage", false);
    mappings->BindWithModifierVariants(InputWord(*InputWord().MakeKeyboard(0x0u, 0x100000u)), 0x32, false);
    mappings->AddMapping(L"PerformSecondaryAction", INPUTWORD_SET_MOUSE(InputWord(), 0x10000u),
                         L"PerformSecondaryActionOnTargetUnderCursorMessage", false);
    {
        InputWord state;
        mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u),
                                 (INPUTWORD_SET_MOUSE(state, 0x20000u), state.value),
                                 L"PreMoveCharacterToLocationMessage", true);
    }
    {
        InputWord state;
        mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u),
                                 (INPUTWORD_SET_MOUSE(state, 0x30000u), state.value),
                                 L"PreMoveCharacterToLocationMessage", true);
    }
    {
        InputWord state;
        mappings->AddMapperEntry(*InputWord().MakeMouse(0xdu, 0x0u),
                                 (INPUTWORD_SET_MOUSE(state, 0x10000u), state.value), L"MoveCharacterToLocationMessage",
                                 true);
    }
    {
        InputWord state;
        mappings->AddMapping(L"QuickSave", (INPUTWORD_SET_KEYBOARD(state, 0x20000u), &state.value),
                             L"SaveGameMessage -1 2", false);
    }
    {
        InputWord state;
        mappings->AddMapping(L"QuickLoad", (INPUTWORD_SET_KEYBOARD(state, 0x20000u), &state.value),
                             L"LoadGameMessage -1 2", false);
    }
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x1u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"SkipCutsceneMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xcu), *InputWord().MakeGamepad(0x10000u), L"SkipCutsceneMessage",
                             false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x1u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SkipDialogMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x2u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SelectResponseMessage 0", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x3u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SelectResponseMessage 1", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x4u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SelectResponseMessage 2", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x5u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SelectResponseMessage 3", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x6u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SelectResponseMessage 4", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x7u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             "SelectResponseMessage 5", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x4u), *InputWord().MakeGamepad(0x10000u),
                             L"HideFullScreenGUIMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x1u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"PopGUIScreenMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x1fu), *InputWord().MakeGamepad(0x10000u),
                             L"CycleFullScreenGUIRightMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0x1eu), *InputWord().MakeGamepad(0x10000u),
                             L"CycleFullScreenGUILeftMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x1u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"SkipMovieMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeKeyboard(0x39u, 0x0u), *INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                             L"SkipMovieMessage", false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xbu), *InputWord().MakeGamepad(0x10000u), L"SkipMovieMessage",
                             false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xcu), *InputWord().MakeGamepad(0x10000u), L"SkipMovieMessage",
                             false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xdu), *InputWord().MakeGamepad(0x10000u), L"SkipMovieMessage",
                             false);
    mappings->AddMapperEntry(*InputWord().MakeGamepad(0xau), *InputWord().MakeGamepad(0x10000u), L"SkipMovieMessage",
                             false);
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x20u), key.value)), 0x0);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x21u), key.value)), 0x1);
    }
    mappings->BindPairWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x0u), *InputWord().MakeMouse(0xdu, 0x0u), 0x6,
                                           true);
    mappings->AddInputMapping(L"RunCharacterForward", 0x2u);
    mappings->AddInputMapping(L"RunCharacterBackward", 0x3u);
    mappings->AddInputMapping(L"RunCharacterLeft", 0x4u);
    mappings->AddInputMapping(L"RunCharacterRight", 0x5u);
    mappings->AddMapping(L"ToggleRunWalk", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u), L"ToggleRunWalkMessage",
                         false);
    mappings->AddInputMapping(L"MoveCameraLeft", 0x1au);
    mappings->AddInputMapping(L"MoveCameraRight", 0x1bu);
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x22u), key.value)), 0x7);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x23u), key.value)), 0x8);
    }
    mappings->AddInputMapping(L"PanCameraUp", 0x13u);
    mappings->AddInputMapping(L"PanCameraDown", 0x14u);
    mappings->AddInputMapping(L"PanCameraLeft", 0x15u);
    mappings->AddInputMapping(L"PanCameraRight", 0x16u);
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x14u, 0x0u), key.value)), 0xb);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x15u, 0x0u), key.value)), 0xc);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x15u, 0x0u), key.value)), 0xd);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeKeyboard(0xc7u, 0x0u), key.value)), 0x9, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeKeyboard(0xcfu, 0x0u), key.value)), 0xa, false);
    }
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xdu, 0x0u), 0xe, true);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xdu, 0x0u), 0xf, true);
    mappings->AddInputMapping(L"PanCamera", 0x10u);
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x14u, 0x0u), key.value)), 0x11);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x15u, 0x0u), key.value)), 0x12);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x14u, 0x0u), key.value)), 0x1c);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeMouse(0x15u, 0x0u), key.value)), 0x1d);
    }
    mappings->BindWithModifierVariants(*InputWord().MakeKeyboard(0x1eu, 0x0u), 0x1e, true);
    mappings->BindWithModifierVariants(*InputWord().MakeKeyboard(0x20u, 0x0u), 0x1f, true);
    mappings->BindWithModifierVariants(*InputWord().MakeKeyboard(0x11u, 0x0u), 0x20, true);
    mappings->BindWithModifierVariants(*InputWord().MakeKeyboard(0x1fu, 0x0u), 0x21, true);
    mappings->BindPairWithModifierVariants(*InputWord().MakeMouse(0xcu, 0x0u), *InputWord().MakeMouse(0xdu, 0x0u), 0x20,
                                           true);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xeu, 0x0u), 0x25, true);
    mappings->BindWithModifierVariants(*InputWord().MakeMouse(0xdu, 0x0u), 0x26, true);
    mappings->BindWithModifierVariants(InputWord(*InputWord().MakeKeyboard(0x0u, 0x100000u)), 0x23, false);
    mappings->BindWithModifierVariants(InputWord(*InputWord().MakeKeyboard(0x0u, 0x400000u)), 0x22, false);
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x3u), key.value)), 0x1f, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x0u), key.value)), 0x20, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x1u), key.value)), 0x21, false);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x22u), key.value)), 0x27);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x23u), key.value)), 0x28);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x20u), key.value)), 0x29);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x21u), key.value)), 0x2a);
    }
    {
        InputWord x, y;
        mappings->AddBindingPair(InputWord((x.MakeAxis(0u), x.value)), InputWord((y.MakeAxis(1u), y.value)), 0x2b);
    }
    mappings->AddInputMapping(L"HighlightObjects", 0x2cu);
    mappings->AddMapping(L"HighlightObjects", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u), L"EnableObjectGlowMessage",
                         false);
    mappings->AddMapping(L"HighlightObjects", INPUTWORD_SET_KEYBOARD(InputWord(), 0x10000u),
                         L"DisableObjectGlowMessage", false);
    mappings->AddInputMapping(L"HighlightObjects", 0x2du);
    mappings->AddMapping(L"HighlightObjects", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"ShowAllGuiLabelsMessage 1", false);
    mappings->AddMapping(L"HighlightObjects", INPUTWORD_SET_KEYBOARD(InputWord(), 0x10000u),
                         L"ShowAllGuiLabelsMessage 0", false);
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x2c, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x2c, false);
    }
    mappings->BindWithModifierVariants(InputWord(*InputWord().MakeKeyboard(0x0u, 0x100000u)), 0x2e, false);
    mappings->BindWithModifierVariants(InputWord(*InputWord().MakeKeyboard(0x0u, 0x400000u)), 0x2f, false);
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x39, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x39, false);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x20u), key.value)), 0x3e);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x21u), key.value)), 0x3f);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x3d, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x42, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x41, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x43, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x40, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x9u), key.value)), 0x44, false);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x20u), key.value)), 0x47);
    }
    {
        InputWord key;
        mappings->AddBinding(InputWord((key.MakeGamepad(0x21u), key.value)), 0x48);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x46, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x42, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x41, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x43, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x40, false);
    }
    {
        InputWord key;
        mappings->BindWithModifierVariants(InputWord((key.MakeGamepad(0x8u), key.value)), 0x44, false);
    }
    mappings->AddMapping(L"ActivateQuickslot1", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 1", false);
    mappings->AddMapping(L"ActivateQuickslot2", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 2", false);
    mappings->AddMapping(L"ActivateQuickslot3", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 3", false);
    mappings->AddMapping(L"ActivateQuickslot4", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 4", false);
    mappings->AddMapping(L"ActivateQuickslot5", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 5", false);
    mappings->AddMapping(L"ActivateQuickslot6", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 6", false);
    mappings->AddMapping(L"ActivateQuickslot7", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 7", false);
    mappings->AddMapping(L"ActivateQuickslot8", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 8", false);
    mappings->AddMapping(L"ActivateQuickslot9", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 9", false);
    mappings->AddMapping(L"ActivateQuickslot10", INPUTWORD_SET_KEYBOARD(InputWord(), 0x20000u),
                         L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 10", false);
    s_actionsRegistered = true;
}

bool Input::s_actionsRegistered;

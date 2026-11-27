#include "Input.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"

// FUNCTION: 0x006E9510
void __cdecl Input::SetDefaultKeyBindings()
{
    Eclipse::GroupedInputMappings* mappings = Eclipse::GroupedInputMappings::Get();
    mappings->ClearKeys();
    mappings->SetKey(L"SelectPartyMember1", InputWord().MakeKeyboard(0x3bu, 0x0u), 0, false);
    mappings->SetKey(L"SelectPartyMember2", InputWord().MakeKeyboard(0x3cu, 0x0u), 0, false);
    mappings->SetKey(L"SelectPartyMember3", InputWord().MakeKeyboard(0x3du, 0x0u), 0, false);
    mappings->SetKey(L"SelectPartyMember4", InputWord().MakeKeyboard(0x3eu, 0x0u), 0, false);
    mappings->SetKey(L"SelectPartyMember1Inclusive", InputWord().MakeKeyboard(0x3bu, 0x100000u), 0, false);
    mappings->SetKey(L"SelectPartyMember2Inclusive", InputWord().MakeKeyboard(0x3cu, 0x100000u), 0, false);
    mappings->SetKey(L"SelectPartyMember3Inclusive", InputWord().MakeKeyboard(0x3du, 0x100000u), 0, false);
    mappings->SetKey(L"SelectPartyMember4Inclusive", InputWord().MakeKeyboard(0x3eu, 0x100000u), 0, false);
    mappings->SetKey(L"ToggleFullPartySelect", InputWord().MakeKeyboard(0xdu, 0x0u), 0, false);
    mappings->SetKey(L"ToggleFullPartySelect", InputWord().MakeKeyboard(0x1eu, 0x200000u), 1, false);
    mappings->SetKey(L"ToggleHoldParty", InputWord().MakeKeyboard(0x23u, 0x0u), 0, false);
    mappings->SetKey(L"SwapWeaponSets", InputWord().MakeKeyboard(0x35u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleCharacterRecord", InputWord().MakeKeyboard(0x2eu, 0x0u), 0, false);
    mappings->SetKey(L"ToggleJournal", InputWord().MakeKeyboard(0x24u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleInventory", InputWord().MakeKeyboard(0x17u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleSkills", InputWord().MakeKeyboard(0x25u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleSpellsTalents", InputWord().MakeKeyboard(0x19u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleMap", InputWord().MakeKeyboard(0x32u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleWorldMap", InputWord().MakeKeyboard(0x31u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleMainMenu", InputWord().MakeKeyboard(0x1u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleTactics", InputWord().MakeKeyboard(0x2bu, 0x0u), 0, false);
    mappings->SetKey(L"TogglePause", InputWord().MakeKeyboard(0x39u, 0x0u), 0, false);
    mappings->SetKey(L"QuickSave", InputWord().MakeKeyboard(0x3fu, 0x0u), 0, false);
    mappings->SetKey(L"QuickLoad", InputWord().MakeKeyboard(0x43u, 0x0u), 0, false);
    mappings->SetKey(L"HighlightObjects", InputWord().MakeKeyboard(0xfu, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot1", InputWord().MakeKeyboard(0x2u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot2", InputWord().MakeKeyboard(0x3u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot3", InputWord().MakeKeyboard(0x4u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot4", InputWord().MakeKeyboard(0x5u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot5", InputWord().MakeKeyboard(0x6u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot6", InputWord().MakeKeyboard(0x7u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot7", InputWord().MakeKeyboard(0x8u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot8", InputWord().MakeKeyboard(0x9u, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot9", InputWord().MakeKeyboard(0xau, 0x0u), 0, false);
    mappings->SetKey(L"ActivateQuickslot10", InputWord().MakeKeyboard(0xbu, 0x0u), 0, false);
    { InputWord word; mappings->SetKey(L"Screenshot", (word.MakeKeyboard(0xb7u, 0x0u), &word.value), 0, false); }
    { InputWord word; mappings->SetKey(L"HideMainInterface", (word.MakeKeyboard(0x2fu, 0x0u), &word.value), 0, false); }
    { InputWord word; mappings->SetKey(L"OpenConsole", (word.MakeKeyboard(0x29u, 0x0u), &word.value), 0, false); }
    mappings->SetKey(L"PanCameraUp", InputWord().MakeKeyboard(0xc8u, 0x0u), 0, false);
    mappings->SetKey(L"PanCameraDown", InputWord().MakeKeyboard(0xd0u, 0x0u), 0, false);
    mappings->SetKey(L"PanCameraLeft", InputWord().MakeKeyboard(0xcbu, 0x0u), 0, false);
    mappings->SetKey(L"PanCameraRight", InputWord().MakeKeyboard(0xcdu, 0x0u), 0, false);
    mappings->SetKey(L"RunCharacterForward", InputWord().MakeKeyboard(0x11u, 0x0u), 0, false);
    mappings->SetKey(L"RunCharacterBackward", InputWord().MakeKeyboard(0x1fu, 0x0u), 0, false);
    mappings->SetKey(L"RunCharacterLeft", InputWord().MakeKeyboard(0x10u, 0x0u), 0, false);
    mappings->SetKey(L"RunCharacterRight", InputWord().MakeKeyboard(0x12u, 0x0u), 0, false);
    mappings->SetKey(L"ToggleRunWalk", InputWord().MakeKeyboard(0xb5u, 0x0u), 0, false);
    mappings->SetKey(L"MoveCameraLeft", InputWord().MakeKeyboard(0x1eu, 0x0u), 0, false);
    mappings->SetKey(L"MoveCameraRight", InputWord().MakeKeyboard(0x20u, 0x0u), 0, false);
    mappings->SetKey(L"MoveCameraLeft", InputWord().MakeKeyboard(0x1eu, 0x100000u), 1, false);
    mappings->SetKey(L"MoveCameraRight", InputWord().MakeKeyboard(0x20u, 0x100000u), 1, false);
    { InputWord word; mappings->SetKey(L"PanCamera", (word.MakeMouse(0xeu, 0x0u), &word.value), 0, false); }
    mappings->SetKey(L"ZoomIn", InputWord().MakeMouse(0x16u, 0x0u), 0, false);
    mappings->SetKey(L"ZoomOut", InputWord().MakeMouse(0x17u, 0x0u), 0, false);
    mappings->SetKey(L"ZoomIn", InputWord().MakeKeyboard(0xd1u, 0x0u), 1, false);
    mappings->SetKey(L"ZoomOut", InputWord().MakeKeyboard(0xc9u, 0x0u), 1, false);
    SetPerformActionKeys();
}

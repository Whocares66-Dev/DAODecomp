#include "Input.h"
#include "InputModeGroup.h"
#include "Input/DeviceStates.h"
#include "Input/StateAnswer.h"
#include <windows.h>
#include "InputModes.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "Stub.h"
#include "InputMapper.h"
#include "CClientOptions.h"
#include "CRules.h"

Input *g_input;

extern CClientOptions *g_ClientOptions;
extern CRules *g_rules;

// The executable calls this instantiation out of line.
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &);
template __declspec(noinline) unsigned int &std::list<unsigned int>::front();
template __declspec(noinline) __declspec(noalias) std::pair<std::list<unsigned int>::iterator, bool>::pair();
template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor);
template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor);

static __forceinline unsigned int &CurrentBindingIndex(Input::BindingList *list,
                                                       const Input::BindingList::Cursor *__restrict cursor)
{
    if (cursor->second)
        return *cursor->first;
    return list->unkC;
}

// FUNCTION: 0x006DC880
void Input::AllowModes(const ECBase::ECString &text, const ECBase::ECString *names, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i)
    {
        static_cast<InputModes *>(InputModes::Get())->Group(*names).Allow(text);
        ++names;
    }
}

// FUNCTION: 0x006DC8C0
void __cdecl Input::AllowInputModes(const unsigned int &input, const ECBase::ECString *names, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i)
    {
        ((InputModes *)InputModes::Get())->Group(*names).AllowInput(input);
        ++names;
    }
}

// FUNCTION: 0x006DC900
void __cdecl Input::RegisterInputMessages()
{
    InputModes::Get()->DefineGroup(L"DisableAll");
    InputModes::Get()->Group(L"DisableAll").unk0 = 1;
    InputModes::Get()->Group(L"DisableAll").unk1 = 1;
    InputModes::Get()->DefineGroup(L"GameModeCombat");
    InputModes::Get()->DefineGroup(L"GameModeCutscene");
    InputModes::Get()->Group(L"GameModeCutscene").Allow(L"SkipCutsceneMessage");
    InputModes::Get()->DefineGroup(L"GameModeDead");
    InputModes::Get()->Group(L"GameModeDead").Allow(L"PopGUIScreenMessage");
    InputModes::Get()->DefineGroup(L"GameModeDialog");
    InputModes::Get()->Group(L"GameModeDialog").Allow(L"SkipDialogMessage");
    InputModes::Get()->DefineGroup(L"GameModeExplore");
    InputModes::Get()->Group(L"GameModeExplore").Allow(L"ToggleTacticalCameraMessage");
    InputModes::Get()->Group(L"GameModeExplore").Allow(L"SaveGameMessage -1 2");
    InputModes::Get()->DefineGroup(L"GameModeFixed");
    InputModes::Get()->DefineGroup(L"GameModeFlyCam");
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1au);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1bu);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1cu);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1du);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1eu);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1fu);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x20u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x21u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x20u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x1fu);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x20u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x21u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x22u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x22u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x23u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x23u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x25u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x26u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x27u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x28u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x29u);
    InputModes::Get()->Group(L"GameModeFlyCam").AllowInput(0x2au);
    InputModes::Get()->DefineGroup(L"GameModeGUI");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"HideFullScreenGUIMessage");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage CharacterRecord");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage Journal");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage Inventory");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage Skills");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage SpellsTalents");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage Options");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage Map");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage WorldMap");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ToggleFullScreenGUIMessage Tactics");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"PopGUIScreenMessage");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"CycleFullScreenGUIRightMessage");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"CycleFullScreenGUILeftMessage");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ShowAllGuiLabelsMessage 0");
    InputModes::Get()->Group(L"GameModeGUI").Allow(L"ShowAllGuiLabelsMessage 1");
    InputModes::Get()->DefineGroup(L"GameModeMovie");
    InputModes::Get()->Group(L"GameModeMovie").Allow(L"SkipMovieMessage");
    InputModes::Get()->DefineGroup(L"GameModePregame");
    InputModes::Get()->Group(L"GameModePregame").Allow(L"PopGUIScreenMessage");
    InputModes::Get()->DefineGroup(L"GameModeCharGen");
    InputModes::Get()->Group(L"GameModeCharGen").Allow(L"CharGenGoBackMessage");
    InputModes::Get()->DefineGroup(L"GameModeCharGen_LevelUp");
    InputModes::Get()->Group(L"GameModeCharGen_LevelUp").Allow(L"CharGenGoBackMessage");
    InputModes::Get()->Group(L"GameModeCharGen_LevelUp").Allow(L"PopGUIScreenMessage");
    InputModes::Get()->DefineGroup(L"GameModePartyPicker");
    InputModes::Get()->Group(L"GameModePartyPicker").AllowInput(0x4bu);
    InputModes::Get()->Group(L"GameModePartyPicker").Allow(L"SelectPartyMemberUnderCursorMessage 0");
    InputModes::Get()->Group(L"GameModePartyPicker").Allow(L"SelectPartyMemberUnderCursorMessage 1");
    ECBase::ECString modes1[15] = {
        L"GameModeCombat",  L"GameModeCutscene",        L"GameModeDead",        L"GameModeDialog", L"GameModeExplore",
        L"GameModeFixed",   L"GameModeFlyCam",          L"GameModeGUI",         L"GameModeMovie",  L"GameModePregame",
        L"GameModeCharGen", L"GameModeCharGen_LevelUp", L"GameModePartyPicker", L"GUITextInput",   L"GUIPopup"};
    AllowModes(L"CursorMovedMessage", modes1, 15);
    AllowInputModes(0x2bu, modes1, 15);
    AllowModes(L"TakeScreenshotMessage", modes1, 15);
    AllowModes(L"OpenConsoleMessage", modes1, 15);
    AllowModes(L"GUICursorLeftButtonDownMessage", modes1, 15);
    AllowModes(L"GUICursorLeftButtonUpMessage", modes1, 15);
    AllowModes(L"GUICursorLeftButtonDblClickMessage", modes1, 15);
    AllowModes(L"GUICursorMiddleButtonDownMessage", modes1, 15);
    AllowModes(L"GUICursorMiddleButtonUpMessage", modes1, 15);
    AllowModes(L"GUICursorMiddleButtonDblClickMessage", modes1, 15);
    AllowModes(L"GUICursorRightButtonDownMessage", modes1, 15);
    AllowModes(L"GUICursorRightButtonUpMessage", modes1, 15);
    AllowModes(L"GUICursorRightButtonDblClickMessage", modes1, 15);
    AllowModes(L"GUICursorScrollDownMessage", modes1, 15);
    AllowModes(L"GUICursorScrollUpMessage", modes1, 15);
    AllowInputModes(0x36u, modes1, 15);
    AllowInputModes(0x37u, modes1, 15);
    AllowInputModes(0x38u, modes1, 15);
    InputModes::Get()->DefineGroup(L"MapInputs");
    InputModes::Get()->Group(L"MapInputs").SetAllowAllText(true);
    InputModes::Get()->DefineGroup(L"CursorLookMode");
    InputModes::Get()->DefineGroup(L"CursorOverFriendlyNPC");
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").AllowInput(0x30u);
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").AllowInput(0x31u);
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").Allow(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").Allow(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").AllowInput(0x49u);
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").AllowInput(0x32u);
    InputModes::Get()->Group(L"CursorOverFriendlyNPC").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->DefineGroup(L"CursorOverGUI");
    InputModes::Get()->DefineGroup(L"CursorOverPortrait");
    InputModes::Get()->Group(L"CursorOverPortrait").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverPortrait").Allow(L"SelectPartyMemberUnderCursorMessage 0");
    InputModes::Get()->Group(L"CursorOverPortrait").Allow(L"SelectPartyMemberUnderCursorMessage 1");
    InputModes::Get()->Group(L"CursorOverPortrait").Allow(L"CenterOnObjectUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverPortrait").Allow(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverPortrait").Allow(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverPortrait").AllowInput(0x49u);
    InputModes::Get()->Group(L"CursorOverPortrait").AllowInput(0x32u);
    InputModes::Get()->Group(L"CursorOverPortrait").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->DefineGroup(L"CursorOverHostileNPC");
    InputModes::Get()->Group(L"CursorOverHostileNPC").AllowInput(0x30u);
    InputModes::Get()->Group(L"CursorOverHostileNPC").AllowInput(0x31u);
    InputModes::Get()->Group(L"CursorOverHostileNPC").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverHostileNPC").Allow(L"SelectHostileUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverHostileNPC").Allow(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverHostileNPC").Allow(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverHostileNPC").AllowInput(0x49u);
    InputModes::Get()->Group(L"CursorOverHostileNPC").AllowInput(0x32u);
    InputModes::Get()->Group(L"CursorOverHostileNPC").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->DefineGroup(L"CursorOverPartyMember");
    InputModes::Get()->Group(L"CursorOverPartyMember").AllowInput(0x30u);
    InputModes::Get()->Group(L"CursorOverPartyMember").AllowInput(0x31u);
    InputModes::Get()->Group(L"CursorOverPartyMember").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverPartyMember").Allow(L"SelectPartyMemberUnderCursorMessage 0");
    InputModes::Get()->Group(L"CursorOverPartyMember").Allow(L"SelectPartyMemberUnderCursorMessage 1");
    InputModes::Get()->Group(L"CursorOverPartyMember").Allow(L"CenterOnObjectUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverPartyMember").Allow(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverPartyMember").Allow(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverPartyMember").AllowInput(0x49u);
    InputModes::Get()->Group(L"CursorOverPartyMember").AllowInput(0x32u);
    InputModes::Get()->Group(L"CursorOverPartyMember").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->DefineGroup(L"CursorOverStaticGeometry");
    InputModes::Get()->Group(L"CursorOverStaticGeometry").AllowInput(0x30u);
    InputModes::Get()->Group(L"CursorOverStaticGeometry").AllowInput(0x31u);
    InputModes::Get()->Group(L"CursorOverStaticGeometry").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverStaticGeometry").Allow(L"PreMoveCharacterToLocationMessage");
    InputModes::Get()->Group(L"CursorOverStaticGeometry").Allow(L"MoveCharacterToLocationMessage");
    InputModes::Get()->Group(L"CursorOverStaticGeometry").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->DefineGroup(L"CursorOverNull");
    InputModes::Get()->Group(L"CursorOverNull").AllowInput(0x30u);
    InputModes::Get()->Group(L"CursorOverNull").AllowInput(0x31u);
    InputModes::Get()->Group(L"CursorOverNull").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverNull").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->Group(L"CursorOverNull").Allow(L"PreMoveCharacterToLocationMessage");
    InputModes::Get()->Group(L"CursorOverNull").Allow(L"MoveCharacterToLocationMessage");
    InputModes::Get()->DefineGroup(L"CursorOverUsableObject");
    InputModes::Get()->Group(L"CursorOverUsableObject").AllowInput(0x30u);
    InputModes::Get()->Group(L"CursorOverUsableObject").AllowInput(0x31u);
    InputModes::Get()->Group(L"CursorOverUsableObject").AllowInput(0x4bu);
    InputModes::Get()->Group(L"CursorOverUsableObject").Allow(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverUsableObject").Allow(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"CursorOverUsableObject").AllowInput(0x49u);
    InputModes::Get()->Group(L"CursorOverUsableObject").AllowInput(0x32u);
    InputModes::Get()->Group(L"CursorOverUsableObject").Allow(L"CenterOnMainPartyMemberMessage");
    InputModes::Get()->DefineGroup(L"DragSelectMode");
    InputModes::Get()->Group(L"DragSelectMode").AllowInput(0x30u);
    InputModes::Get()->Group(L"DragSelectMode").AllowInput(0x31u);
    InputModes::Get()->Group(L"DragSelectMode").AllowInput(0x4bu);
    InputModes::Get()->DefineGroup(L"TargetingModeOverValidTarget");
    InputModes::Get()->Group(L"TargetingModeOverValidTarget").AllowInput(0x4au);
    InputModes::Get()->Group(L"TargetingModeOverValidTarget").Allow(L"PerformAbilityOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"TargetingModeOverValidTarget").Allow(L"PerformAbilityOnSelectedTargetMessage");
    InputModes::Get()->Group(L"TargetingModeOverValidTarget").Allow(L"CancelAbilityTargetingMessage");
    InputModes::Get()->Group(L"TargetingModeOverValidTarget").Bar(L"ToggleFullScreenGUIMessage MainMenu");
    InputModes::Get()->DefineGroup(L"TargetingModeOverInvalidTarget");
    InputModes::Get()->Group(L"TargetingModeOverInvalidTarget").Allow(L"CancelAbilityTargetingMessage");
    InputModes::Get()->Group(L"TargetingModeOverInvalidTarget").Bar(L"ToggleFullScreenGUIMessage MainMenu");
    InputModes::Get()->DefineGroup(L"TargetingModeOverGUI");
    InputModes::Get()->Group(L"TargetingModeOverGUI").Allow(L"CancelAbilityTargetingMessage");
    InputModes::Get()->Group(L"TargetingModeOverGUI").Bar(L"ToggleFullScreenGUIMessage MainMenu");
    InputModes::Get()->DefineGroup(L"Effect_DisableInput");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"DropItemMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"EquipItemMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformAbilityMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformAbilityOnPlayerMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformAbilityOnSelectedTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformAbilityOnSelectedTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x4au);
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformAbilityOnTargetUnderCursorMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformDefaultActionOnTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"PerformSecondaryActionOnTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"RequestTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SelectNextCreatureTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SelectNextHostileTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SelectNextUsableObjectMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SelectPreviousCreatureTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SelectPreviousHostileTargetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SelectPreviousUsableObjectMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SwitchWeaponSetMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"SwitchWeaponSetNowMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").Bar(L"UnequipItemMessage");
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x32u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x0u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x1u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x6u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x2u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x3u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x4u);
    InputModes::Get()->Group(L"Effect_DisableInput").BarInput(0x5u);
    InputModes::Get()->DefineGroup(L"Effect_DisableMovement");
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x0u);
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x1u);
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x6u);
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x2u);
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x3u);
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x4u);
    InputModes::Get()->Group(L"Effect_DisableMovement").BarInput(0x5u);
    InputModes::Get()->DefineGroup(L"PostCutsceneInputFilter");
    InputModes::Get()->Group(L"PostCutsceneInputFilter").Bar("ToggleFullScreenGUIMessage MainMenu");
    InputModes::Get()->DefineGroup(L"ResGraph");
    InputModes::Get()->Group(L"ResGraph").Allow(L"NextPageMessage");
    InputModes::Get()->Group(L"ResGraph").Allow(L"PrevPageMessage");
    InputModes::Get()->DefineGroup(L"Console");
    InputModes::Get()->Group(L"Console").unk0 = 1;
    InputModes::Get()->Group(L"Console").unk1 = 1;
    InputModes::Get()->Group(L"Console").AllowInput(0x2bu);
    InputModes::Get()->DefineGroup(L"TutorialActive");
    InputModes::Get()->DefineGroup(L"TrainingTutorialMode");
    InputModes::Get()->Group(L"TrainingTutorialMode").Bar(L"SaveGameMessage -1 2");
    InputModes::Get()->DefineGroup(L"GUIContextCutscene");
    InputModes::Get()->DefineGroup(L"GUITextInput");
    InputModes::Get()->Group(L"GUITextInput").Allow(L"CursorMovedMessage");
    InputModes::Get()->Group(L"GUITextInput").AllowInput(0x2bu);
    InputModes::Get()->Group(L"GUITextInput").unk0 = 1;
    InputModes::Get()->DefineGroup(L"GUIPopup");
    InputModes::Get()->Group(L"GUIPopup").Allow(L"CursorMovedMessage");
    InputModes::Get()->Group(L"GUIPopup").AllowInput(0x2bu);
    InputModes::Get()->Group(L"GUIPopup").unk0 = 1;
    ECBase::ECString modes2[2] = {L"GameModeExplore", L"GameModeCombat"};
    AllowModes(L"UnpauseMessage", modes2, 2);
    AllowModes(L"ActivateLinearTargetModeMessage", modes2, 2);
    AllowModes(L"ActivateAnalogTargetModeMessage", modes2, 2);
    AllowInputModes(0x39u, modes2, 2);
    AllowInputModes(0x3eu, modes2, 2);
    AllowInputModes(0x3fu, modes2, 2);
    AllowInputModes(0x3du, modes2, 2);
    AllowInputModes(0x42u, modes2, 2);
    AllowInputModes(0x41u, modes2, 2);
    AllowInputModes(0x43u, modes2, 2);
    AllowInputModes(0x40u, modes2, 2);
    AllowInputModes(0x44u, modes2, 2);
    AllowInputModes(0x47u, modes2, 2);
    AllowInputModes(0x48u, modes2, 2);
    AllowInputModes(0x46u, modes2, 2);
    AllowModes(L"DisplayLastFullScreenGUIMessage", modes2, 2);
    AllowModes(L"DisplayLastFullScreenGUIMessage", modes2, 2);
    AllowModes(L"SelectNextCharacterMessage", modes2, 2);
    AllowModes(L"SelectPreviousCharacterMessage", modes2, 2);
    AllowModes(L"PerformDefaultActionOnTargetMessage", modes2, 2);
    AllowModes(L"PerformSecondaryActionOnTargetMessage", modes2, 2);
    AllowModes(L"TeleportPlayerMessage", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 0 0", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 1 0", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 2 0", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 3 0", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 0 1", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 1 1", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 2 1", modes2, 2);
    AllowModes(L"SelectPartyMemberIndexMessage 3 1", modes2, 2);
    AllowModes(L"ToggleFullPartySelectMessage", modes2, 2);
    AllowModes(L"ToggleHoldPartyMessage", modes2, 2);
    AllowModes(L"CameraZoomInMessage", modes2, 2);
    AllowModes(L"CameraZoomOutMessage", modes2, 2);
    AllowInputModes(0x17u, modes2, 2);
    AllowInputModes(0x18u, modes2, 2);
    AllowModes(L"UserTogglePauseMessage", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage CharacterRecord", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage Journal", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage Inventory", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage Skills", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage SpellsTalents", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage Options", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage Map", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage WorldMap", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage MainMenu", modes2, 2);
    AllowModes(L"ToggleFullScreenGUIMessage Tactics", modes2, 2);
    AllowModes(L"ToggleMainInterfaceMessage", modes2, 2);
    AllowInputModes(0x7u, modes2, 2);
    AllowInputModes(0x8u, modes2, 2);
    AllowInputModes(0xbu, modes2, 2);
    AllowInputModes(0xcu, modes2, 2);
    AllowInputModes(0xdu, modes2, 2);
    AllowInputModes(0x9u, modes2, 2);
    AllowInputModes(0xau, modes2, 2);
    AllowInputModes(0xeu, modes2, 2);
    AllowInputModes(0xfu, modes2, 2);
    AllowInputModes(0x10u, modes2, 2);
    AllowInputModes(0x11u, modes2, 2);
    AllowInputModes(0x12u, modes2, 2);
    AllowInputModes(0x1au, modes2, 2);
    AllowInputModes(0x1bu, modes2, 2);
    AllowInputModes(0x0u, modes2, 2);
    AllowInputModes(0x1u, modes2, 2);
    AllowInputModes(0x6u, modes2, 2);
    AllowInputModes(0x2u, modes2, 2);
    AllowInputModes(0x3u, modes2, 2);
    AllowInputModes(0x4u, modes2, 2);
    AllowInputModes(0x5u, modes2, 2);
    AllowModes(L"ToggleRunWalkMessage", modes2, 2);
    AllowInputModes(0x13u, modes2, 2);
    AllowInputModes(0x14u, modes2, 2);
    AllowInputModes(0x15u, modes2, 2);
    AllowInputModes(0x16u, modes2, 2);
    AllowModes(L"EnableObjectGlowMessage", modes2, 2);
    AllowModes(L"DisableObjectGlowMessage", modes2, 2);
    AllowInputModes(0x2cu, modes2, 2);
    AllowInputModes(0x2du, modes2, 2);
    AllowInputModes(0x2eu, modes2, 2);
    AllowInputModes(0x2fu, modes2, 2);
    AllowModes(L"LoadGameMessage -1 2", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 0", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 1", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 2", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 3", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 4", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 5", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 6", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 7", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 8", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 9", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.ActivateQuickslot 10", modes2, 2);
    AllowModes(L"InvokeCallbackMessage Quickbar Quickbar.SwitchWeaponSet", modes2, 2);
}

// FUNCTION: 0x006E2FD0
void Input::SetPerformActionKeys()
{
    if (!s_actionsRegistered)
        return;
    Eclipse::GroupedInputMappings *g = Eclipse::GroupedInputMappings::Get();
    unsigned int k0, k1, k2, k3;
    {
        k0 = 0;
        k1 = 0xd;
        InputWord w;
        g->SetKey(L"PerformPrimaryAction", w.MakeMouse(&k1, &k0), 0, false);
    }
    {
        k2 = 0x100000;
        k3 = 0xd;
        InputWord w;
        g->SetKey(L"PerformSecondaryAction", w.MakeMouse(&k3, &k2), 0, false);
    }
}

// FUNCTION: 0x006E9510
void __cdecl Input::SetDefaultKeyBindings()
{
    Eclipse::GroupedInputMappings *mappings = Eclipse::GroupedInputMappings::Get();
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
    {
        InputWord word;
        mappings->SetKey(L"Screenshot", (word.MakeKeyboard(0xb7u, 0x0u), &word.value), 0, false);
    }
    {
        InputWord word;
        mappings->SetKey(L"HideMainInterface", (word.MakeKeyboard(0x2fu, 0x0u), &word.value), 0, false);
    }
    {
        InputWord word;
        mappings->SetKey(L"OpenConsole", (word.MakeKeyboard(0x29u, 0x0u), &word.value), 0, false);
    }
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
    {
        InputWord word;
        mappings->SetKey(L"PanCamera", (word.MakeMouse(0xeu, 0x0u), &word.value), 0, false);
    }
    mappings->SetKey(L"ZoomIn", InputWord().MakeMouse(0x16u, 0x0u), 0, false);
    mappings->SetKey(L"ZoomOut", InputWord().MakeMouse(0x17u, 0x0u), 0, false);
    mappings->SetKey(L"ZoomIn", InputWord().MakeKeyboard(0xd1u, 0x0u), 1, false);
    mappings->SetKey(L"ZoomOut", InputWord().MakeKeyboard(0xc9u, 0x0u), 1, false);
    SetPerformActionKeys();
}

// FUNCTION: 0x006EA8F0
void Input::LoadKeyBindings()
{
    if (s_actionsRegistered)
    {
        Eclipse::GroupedInputMappings::Get()->LoadFromConfig(g_ClientOptions->str550 + L"KeyBindings.ini");
    }
}

// FUNCTION: 0x006EA970
void Input::SaveKeyBindings()
{
    if (s_actionsRegistered)
    {
        Eclipse::GroupedInputMappings::Get()->SaveToConfig(g_ClientOptions->str550 + L"KeyBindings.ini");
    }
}

// FUNCTION: 0x006EA9F0
void Input::ResetKeys()
{
    Eclipse::GroupedInputMappings *mappings = Eclipse::GroupedInputMappings::Get();
    mappings->ClearKeys();
    SetDefaultKeyBindings();
    GdaStore *store;
    if (g_rules && (store = g_rules->gdaStore) != 0)
    {
        C2DASource *table = store->FindTable(0x124);
        if (table)
        {
            unsigned crc = g_ClientOptions->attr118.GetValueAddress()->Crc32();
            if (table->FindColumn(crc) == -1)
                crc = ECBase::ECString(L"EN-US").Crc32();
            for (int row = 0; row < table->vf14(); ++row)
            {
                ECBase::ECString action;
                bool haveAction = table->GetStringByRowId(row, 0xb49ca166, &action);
                ECBase::ECString key;
                bool haveKey = table->GetStringByRowId(row, crc, &key);
                if (haveAction && haveKey)
                {
                    if (action.Left(action.size() - 2) == L"TeleportPlayer--DEBUG")
                        continue;
                    InputWord word;
                    mappings->SetKey(action.Left(action.size() - 2), word.Parse(&key), !(action.Right(2) == L"_0"),
                                     false);
                }
            }
            SetPerformActionKeys();
        }
    }
}

// FUNCTION: 0x00891100
int Input::IsKeyValidForBinding(int *index, unsigned int *word)
{
    unsigned int idx = *index;
    InputBinding *b;
    if (idx < bindings.InlineSize())
        b = &bindings.CheckedAt(idx);
    else
        b = (InputBinding *)&ECBase::ECDynArray<Input::Binding>::s_default;
    if (*word != 0)
    {
        // Validated's unused integer argument carries FirstKey's pointer in the
        // executable.
        if (InputWord::Validated(reinterpret_cast<InputWord *>(&word),
                                 reinterpret_cast<int>(b->FirstKey(reinterpret_cast<int *>(&index))),
                                 reinterpret_cast<InputWord *>(word))
                ->value == 0)
            return 0;
    }
    return 1;
}

// FUNCTION: 0x00891170
void Input::Bind(int *key, int input)
{
    unsigned idx = (unsigned)*key;
    Binding *p;
    if (idx < bindings.size())
        p = &bindings[idx];
    else
        p = &ECBase::ECDynArray<Binding>::s_default;
    unsigned int *value = reinterpret_cast<unsigned int *>(
        reinterpret_cast<InputWord *>(&key)->CopyDword(reinterpret_cast<const InputWord *>(input)));
    *p = *(Binding *)&InputBinding(*value);
}

typedef ECBase::ECHashMap<int, Input::BindingList>::Base InputBindingMap;
typedef stdext::_Hmap_traits<int, Input::BindingList, InputBindingMap::key_compare, InputBindingMap::allocator_type,
                             false>
    InputBindingMapTraits;

// FUNCTION: 0x008919E0 stdext::_Hash<ListQueue>::_Hash
template __declspec(noinline) stdext::_Hash<InputBindingMapTraits>::_Hash(const InputBindingMap::key_compare &,
                                                                          const InputBindingMap::allocator_type &);

// FUNCTION: 0x00891B40
template <>
ECBase::ECHashMap<int, Input::BindingList>::ECHashMap(Input::BindingList value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(0), defaultValue(value)
{
}

// FUNCTION: 0x00891BC0
Input::Input() : bindings(0), map(BindingList(0))
{
}

// FUNCTION: 0x00891C30
Input *Input::Get()
{
    if (g_input == 0)
    {
        g_input = new Input();
    }
    return g_input;
}

// FUNCTION: 0x00892210
int Input::AppendBinding(int *key, int *input)
{
    bindings.push_back((const Binding &)InputBinding(*key));
    int count = bindings.InlineSize();
    key = (int *)(count + -1);
    map[*input].push_back(*(unsigned int *)&key);
    return bindings.InlineSize() + -1;
}

// FUNCTION: 0x008922A0
int Input::AppendBindingPair(int *key1, int *key2, int *input)
{
    bindings.push_back((const Binding &)InputBinding(*key1, *key2));
    key2 = (int *)(bindings.InlineSize() - 1);
    map[*input].push_back(*(unsigned int *)&key2);
    return bindings.InlineSize() - 1;
}

// True when any binding of the input is down (a pair binding needs both keys);
// false when the input modes block it.
// FUNCTION: 0x00892340
bool Input::IsDown(int *key)
{
    if (!InputModes::Get()->AllowsInput((unsigned int *)key))
        return false;
    BindingList *list = &map[*key];
    BindingList::Cursor it;
    bool result = false;
    list->GetFirst(&it);
    while (it.second)
    {
        InputBinding *b = &bindings[CurrentBindingIndex(list, &it)];
        if (b->unk9)
        {
            StateAnswer a, c;
            int k1, k2;
            ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey(&k1), &a);
            ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->SecondKey(&k2), &c);
            result = result || (a.AsBool() && c.AsBool());
        }
        else
        {
            StateAnswer a;
            int k1, k2;
            if (*b->FirstKey(&k1))
            {
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey(&k2), &a);
                result = result || a.AsBool();
            }
        }
        list->GetNext_0xC(&it);
    }
    return result;
}

// FUNCTION: 0x008924F0
int Input::IntValue(int *param_1)
{
    int *key = param_1;
    if (!((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)key))
        return 0;
    BindingList *lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
    InputBinding *b;
    b = (InputBinding *)&bindings[idx];
    int *p = b->FirstKey((int *)&param_1);
    if (*p == 0)
        return 0;
    StateAnswer ans;
    ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&param_1), &ans);
    return ans.AsInt();
}

// FUNCTION: 0x008925B0
float Input::FloatValue(int *param_1)
{
    int *key = param_1;
    if (!((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)key))
        return 0.0f;
    BindingList *lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
    InputBinding *b;
    b = (InputBinding *)&bindings[idx];
    int *p = b->FirstKey((int *)&param_1);
    if (*p == 0)
        return 0.0f;
    StateAnswer ans;
    ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned int *)b->FirstKey((int *)&param_1), &ans);
    return ans.AsFloat();
}

// FUNCTION: 0x00892670
int *Input::AxisPair(int *out, int *key)
{
    int *k = key;
    if (((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)k))
    {
        BindingList *lst = &map[*k];
        unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
        InputBinding *b;
        b = (InputBinding *)&bindings[idx];
        if (*b->FirstKey((int *)&key) != 0)
        {
            if (*b->SecondKey((int *)&key) != 0)
            {
                StateAnswer a;
                StateAnswer c;
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&key), &a);
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->SecondKey((int *)&key), &c);
                int hi = c.AsInt();
                out[0] = a.AsInt();
                out[1] = hi;
                return out;
            }
        }
    }
    out[1] = 0;
    out[0] = 0;
    return out;
}

// FUNCTION: 0x00892820
void Eclipse::GroupedInputMappings::AddMapperEntry(const unsigned int &key, const unsigned int &state,
                                                   const ECBase::ECString &text, const bool &flag)
{
    InputMapper::Get()->AddEntry(const_cast<unsigned int *>(&key), const_cast<unsigned int *>(&state),
                                 const_cast<ECBase::ECString *>(&text), const_cast<bool *>(&flag));
}

// FUNCTION: 0x00892850
void Eclipse::GroupedInputMappings::BindWithModifierVariants(const InputWord &keyRef, const int &inputRef,
                                                             bool withModifiers)
{
    unsigned int *key = const_cast<unsigned int *>(&keyRef.value);
    int *input = const_cast<int *>(&inputRef);
    // Keep the compiler-assigned slots for the modifier temporaries.
    struct
    {
        unsigned int local_100;
        InputWord local_fc;
        unsigned int local_f8[4];
        InputWord local_e8;
        InputWord local_e4;
        unsigned int local_e0[4];
        InputWord local_d0;
        InputWord local_cc;
        unsigned int local_c8[4];
        InputWord local_b8;
        InputWord local_b4;
        unsigned int local_b0[4];
        InputWord local_a0;
        InputWord local_9c;
        unsigned int local_98[4];
        InputWord local_88;
        InputWord local_84;
        unsigned int local_80[3];
        InputWord local_74;
        InputWord local_70;
        unsigned int local_6c[4];
        InputWord local_5c;
        unsigned int local_58;
        unsigned int local_54[3];
        InputWord local_48;
        InputWord local_44;
        InputWord local_40;
        InputWord local_3c;
        InputWord local_38;
        InputWord local_34;
        InputWord local_30;
        InputWord local_2c;
        InputWord local_28;
        InputWord local_24;
        InputWord local_20;
        InputWord local_1c;
        InputWord local_18;
        InputWord local_14;
        InputWord local_10;
        InputWord local_c;
        InputWord local_8;
        InputWord local_4;
    } locals;
    unsigned int deviceBits;
    unsigned int *word;

    if (withModifiers != '\0')
    {
        deviceBits = *key & 0xf0000000;
        if ((int)deviceBits <= 0x30000000)
        {
            if (deviceBits == 0x30000000)
                goto LAB_common;
            if (deviceBits != 0x10000000)
            {
                if (deviceBits != 0x20000000)
                    return;
                locals.local_80[0] = 0;
                locals.local_f8[0] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_40.MakeMouse(locals.local_f8, locals.local_80);
                locals.local_44.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_44.value), input);
                locals.local_f8[2] = 0x100000;
                locals.local_80[2] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_38.MakeMouse(locals.local_80 + 2, locals.local_f8 + 2);
                locals.local_e8.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_e8.value), input);
                locals.local_54[1] = 0x400000;
                locals.local_e0[0] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_10.MakeMouse(locals.local_e0, locals.local_54 + 1);
                locals.local_70.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_70.value), input);
                locals.local_e0[2] = 0x200000;
                locals.local_58 = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_30.MakeMouse(&locals.local_58, locals.local_e0 + 2);
                locals.local_d0.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_d0.value), input);
                locals.local_6c[1] = 0x500000;
                locals.local_c8[0] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_18.MakeMouse(locals.local_c8, locals.local_6c + 1);
                locals.local_48.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_48.value), input);
                locals.local_c8[2] = 0x600000;
                locals.local_6c[3] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_28.MakeMouse(locals.local_6c + 3, locals.local_c8 + 2);
                locals.local_b8.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_b8.value), input);
                locals.local_80[1] = 0x300000;
                locals.local_b0[0] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_8.MakeMouse(locals.local_b0, locals.local_80 + 1);
                locals.local_74.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_74.value), input);
                locals.local_b0[2] = 0x700000;
                locals.local_6c[0] = reinterpret_cast<InputWord *>(key)->GetCode();
                word = locals.local_20.MakeMouse(locals.local_6c, locals.local_b0 + 2);
                locals.local_a0.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_a0.value), input);
                return;
            }
            locals.local_6c[2] = 0;
            locals.local_98[0] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_3c.MakeKeyboard(locals.local_98, locals.local_6c + 2);
            locals.local_5c.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_5c.value), input);
            locals.local_98[2] = 0x100000;
            locals.local_54[0] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_34.MakeKeyboard(locals.local_54, locals.local_98 + 2);
            locals.local_88.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_88.value), input);
            locals.local_54[2] = 0x400000;
            locals.local_100 = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_2c.MakeKeyboard(&locals.local_100, locals.local_54 + 2);
            locals.local_fc.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_fc.value), input);
            locals.local_f8[1] = 0x200000;
            locals.local_f8[3] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_24.MakeKeyboard(locals.local_f8 + 3, locals.local_f8 + 1);
            locals.local_e4.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_e4.value), input);
            locals.local_e0[1] = 0x500000;
            locals.local_e0[3] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_1c.MakeKeyboard(locals.local_e0 + 3, locals.local_e0 + 1);
            locals.local_cc.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_cc.value), input);
            locals.local_c8[1] = 0x600000;
            locals.local_c8[3] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_14.MakeKeyboard(locals.local_c8 + 3, locals.local_c8 + 1);
            locals.local_b4.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_b4.value), input);
            locals.local_b0[1] = 0x300000;
            locals.local_b0[3] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_c.MakeKeyboard(locals.local_b0 + 3, locals.local_b0 + 1);
            locals.local_9c.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_9c.value), input);
            locals.local_98[1] = 0x700000;
            locals.local_98[3] = reinterpret_cast<InputWord *>(key)->GetCode();
            word = locals.local_4.MakeKeyboard(locals.local_98 + 3, locals.local_98 + 1);
            locals.local_84.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBinding(reinterpret_cast<int *>(&locals.local_84.value), input);
            return;
        }
        if (deviceBits != 0x40000000)
            return;
    LAB_common:
        Input::Get()->AppendBinding(reinterpret_cast<int *>(key), input);
        return;
    }
    Input::Get()->AppendBinding(reinterpret_cast<int *>(key), input);
}

// FUNCTION: 0x00892DC0
void Eclipse::GroupedInputMappings::BindPairWithModifierVariants(const InputWord &firstKeyRef,
                                                                 const InputWord &secondKeyRef, const int &inputRef,
                                                                 bool withModifiers)
{
    unsigned int *firstKey = const_cast<unsigned int *>(&firstKeyRef.value);
    int *secondKey = reinterpret_cast<int *>(const_cast<unsigned int *>(&secondKeyRef.value));
    int *input = const_cast<int *>(&inputRef);
    // Keep the compiler-assigned slots for the modifier temporaries.
    struct
    {
        unsigned int local_200;
        InputWord local_1fc;
        unsigned int local_1f8;
        InputWord local_1f4;
        unsigned int local_1f0[2];
        InputWord local_1e8;
        unsigned int local_1e4;
        unsigned int local_1e0[3];
        unsigned int local_1d4;
        InputWord local_1d0;
        InputWord local_1cc;
        unsigned int local_1c8;
        InputWord local_1c4;
        unsigned int local_1c0[2];
        InputWord local_1b8;
        unsigned int local_1b4;
        unsigned int local_1b0[3];
        unsigned int local_1a4;
        InputWord local_1a0;
        InputWord local_19c;
        unsigned int local_198;
        InputWord local_194;
        unsigned int local_190[2];
        InputWord local_188;
        unsigned int local_184;
        unsigned int local_180[3];
        unsigned int local_174;
        InputWord local_170;
        InputWord local_16c;
        unsigned int local_168;
        InputWord local_164;
        unsigned int local_160[2];
        InputWord local_158;
        unsigned int local_154;
        unsigned int local_150[3];
        unsigned int local_144;
        InputWord local_140;
        InputWord local_13c;
        unsigned int local_138;
        InputWord local_134;
        unsigned int local_130[2];
        InputWord local_128;
        unsigned int local_124;
        unsigned int local_120[3];
        unsigned int local_114;
        InputWord local_110;
        InputWord local_10c;
        unsigned int local_108;
        InputWord local_104;
        unsigned int local_100;
        InputWord local_fc;
        InputWord local_f8;
        unsigned int local_f4[4];
        InputWord local_e4;
        InputWord local_e0;
        unsigned int local_dc[4];
        InputWord local_cc;
        InputWord local_c8;
        unsigned int local_c4[3];
        InputWord local_b8;
        InputWord local_b4;
        unsigned int local_b0[5];
        InputWord local_9c;
        InputWord local_98;
        unsigned int local_94[5];
        InputWord local_80;
        InputWord local_7c;
        InputWord local_78;
        InputWord local_74;
        InputWord local_70;
        InputWord local_6c;
        InputWord local_68;
        InputWord local_64;
        InputWord local_60;
        InputWord local_5c;
        InputWord local_58;
        InputWord local_54;
        InputWord local_50;
        InputWord local_4c;
        InputWord local_48;
        InputWord local_44;
        InputWord local_40;
        InputWord local_3c;
        InputWord local_38;
        InputWord local_34;
        InputWord local_30;
        InputWord local_2c;
        InputWord local_28;
        InputWord local_24;
        InputWord local_20;
        InputWord local_1c;
        InputWord local_18;
        InputWord local_14;
        InputWord local_10;
        InputWord local_c;
        InputWord local_8;
        InputWord local_4;
    } locals;
    unsigned int deviceBits;
    unsigned int *word;
    if (withModifiers != 0)
    {
        deviceBits = *firstKey & 0xf0000000;
        if ((int)deviceBits <= 0x30000000)
        {
            if (deviceBits == 0x30000000)
                goto common;
            if (deviceBits != 0x10000000)
            {
                if (deviceBits != 0x20000000)
                    return;
                locals.local_100 = 0;
                locals.local_1f8 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_80.MakeMouse(&locals.local_1f8, &locals.local_100);
                locals.local_f8.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_94[4] = 0;
                locals.local_1f0[0] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_78.MakeMouse(locals.local_1f0, locals.local_94 + 4);
                locals.local_1e8.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_1e8.value),
                                                reinterpret_cast<int *>(&locals.local_f8.value), input);

                locals.local_b0[4] = 0x100000;
                locals.local_1e0[0] = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_20.MakeMouse(locals.local_1e0, locals.local_b0 + 4);
                locals.local_b8.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_f4[1] = 0x100000;
                locals.local_1e0[2] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_70.MakeMouse(locals.local_1e0 + 2, locals.local_f4 + 1);
                locals.local_1d0.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_1d0.value),
                                                reinterpret_cast<int *>(&locals.local_b8.value), input);

                locals.local_f4[3] = 0x400000;
                locals.local_1c8 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_38.MakeMouse(&locals.local_1c8, locals.local_f4 + 3);
                locals.local_e0.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_94[1] = 0x400000;
                locals.local_1c0[0] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_68.MakeMouse(locals.local_1c0, locals.local_94 + 1);
                locals.local_1b8.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_1b8.value),
                                                reinterpret_cast<int *>(&locals.local_e0.value), input);

                locals.local_b0[0] = 0x200000;
                locals.local_1b0[0] = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_10.MakeMouse(locals.local_1b0, locals.local_b0);
                locals.local_98.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_dc[1] = 0x200000;
                locals.local_1b0[2] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_60.MakeMouse(locals.local_1b0 + 2, locals.local_dc + 1);
                locals.local_1a0.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_1a0.value),
                                                reinterpret_cast<int *>(&locals.local_98.value), input);

                locals.local_dc[3] = 0x500000;
                locals.local_198 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_30.MakeMouse(&locals.local_198, locals.local_dc + 3);
                locals.local_c8.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_b0[2] = 0x500000;
                locals.local_190[0] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_58.MakeMouse(locals.local_190, locals.local_b0 + 2);
                locals.local_188.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_188.value),
                                                reinterpret_cast<int *>(&locals.local_c8.value), input);

                locals.local_94[3] = 0x600000;
                locals.local_180[0] = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_18.MakeMouse(locals.local_180, locals.local_94 + 3);
                locals.local_fc.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_c4[1] = 0x600000;
                locals.local_180[2] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_50.MakeMouse(locals.local_180 + 2, locals.local_c4 + 1);
                locals.local_170.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_170.value),
                                                reinterpret_cast<int *>(&locals.local_fc.value), input);

                locals.local_f4[0] = 0x300000;
                locals.local_168 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_28.MakeMouse(&locals.local_168, locals.local_f4);
                locals.local_e4.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_f4[2] = 0x300000;
                locals.local_160[0] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_48.MakeMouse(locals.local_160, locals.local_f4 + 2);
                locals.local_158.CopyDword(reinterpret_cast<const InputWord *>(word));
                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_158.value),
                                                reinterpret_cast<int *>(&locals.local_e4.value), input);

                locals.local_dc[0] = 0x700000;
                locals.local_150[0] = reinterpret_cast<InputWord *>(secondKey)->GetCode();
                word = locals.local_8.MakeMouse(locals.local_150, locals.local_dc);
                locals.local_cc.CopyDword(reinterpret_cast<const InputWord *>(word));
                locals.local_dc[2] = 0x700000;
                locals.local_150[2] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
                word = locals.local_40.MakeMouse(locals.local_150 + 2, locals.local_dc + 2);
                locals.local_140.CopyDword(reinterpret_cast<const InputWord *>(word));

                Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_140.value),
                                                reinterpret_cast<int *>(&locals.local_cc.value), input);
                return;
            }
            locals.local_c4[0] = 0;
            locals.local_138 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_7c.MakeKeyboard(&locals.local_138, locals.local_c4);
            locals.local_b4.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_c4[2] = 0;
            locals.local_130[0] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_74.MakeKeyboard(locals.local_130, locals.local_c4 + 2);
            locals.local_128.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_128.value),
                                            reinterpret_cast<int *>(&locals.local_b4.value), input);

            locals.local_b0[1] = 0x100000;
            locals.local_120[0] = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_6c.MakeKeyboard(locals.local_120, locals.local_b0 + 1);
            locals.local_9c.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_b0[3] = 0x100000;
            locals.local_120[2] = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_64.MakeKeyboard(locals.local_120 + 2, locals.local_b0 + 3);
            locals.local_110.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_110.value),
                                            reinterpret_cast<int *>(&locals.local_9c.value), input);

            locals.local_94[0] = 0x400000;
            locals.local_108 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_5c.MakeKeyboard(&locals.local_108, locals.local_94);
            locals.local_1fc.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_94[2] = 0x400000;
            locals.local_200 = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_54.MakeKeyboard(&locals.local_200, locals.local_94 + 2);
            locals.local_1f4.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_1f4.value),
                                            reinterpret_cast<int *>(&locals.local_1fc.value), input);

            locals.local_1f0[1] = 0x200000;
            locals.local_1e4 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_4c.MakeKeyboard(&locals.local_1e4, locals.local_1f0 + 1);
            locals.local_1cc.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_1e0[1] = 0x200000;
            locals.local_1d4 = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_44.MakeKeyboard(&locals.local_1d4, locals.local_1e0 + 1);
            locals.local_1c4.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_1c4.value),
                                            reinterpret_cast<int *>(&locals.local_1cc.value), input);

            locals.local_1c0[1] = 0x500000;
            locals.local_1b4 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_3c.MakeKeyboard(&locals.local_1b4, locals.local_1c0 + 1);
            locals.local_19c.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_1b0[1] = 0x500000;
            locals.local_1a4 = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_34.MakeKeyboard(&locals.local_1a4, locals.local_1b0 + 1);
            locals.local_194.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_194.value),
                                            reinterpret_cast<int *>(&locals.local_19c.value), input);

            locals.local_190[1] = 0x600000;
            locals.local_184 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_2c.MakeKeyboard(&locals.local_184, locals.local_190 + 1);
            locals.local_16c.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_180[1] = 0x600000;
            locals.local_174 = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_24.MakeKeyboard(&locals.local_174, locals.local_180 + 1);
            locals.local_164.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_164.value),
                                            reinterpret_cast<int *>(&locals.local_16c.value), input);

            locals.local_160[1] = 0x300000;
            locals.local_154 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_1c.MakeKeyboard(&locals.local_154, locals.local_160 + 1);
            locals.local_13c.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_150[1] = 0x300000;
            locals.local_144 = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_14.MakeKeyboard(&locals.local_144, locals.local_150 + 1);
            locals.local_134.CopyDword(reinterpret_cast<const InputWord *>(word));
            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_134.value),
                                            reinterpret_cast<int *>(&locals.local_13c.value), input);

            locals.local_130[1] = 0x700000;
            locals.local_124 = reinterpret_cast<InputWord *>(secondKey)->GetCode();
            word = locals.local_c.MakeKeyboard(&locals.local_124, locals.local_130 + 1);
            locals.local_10c.CopyDword(reinterpret_cast<const InputWord *>(word));
            locals.local_120[1] = 0x700000;
            locals.local_114 = reinterpret_cast<InputWord *>(firstKey)->GetCode();
            word = locals.local_4.MakeKeyboard(&locals.local_114, locals.local_120 + 1);
            locals.local_104.CopyDword(reinterpret_cast<const InputWord *>(word));

            Input::Get()->AppendBindingPair(reinterpret_cast<int *>(&locals.local_104.value),
                                            reinterpret_cast<int *>(&locals.local_10c.value), input);
            return;
        }
        if (deviceBits != 0x40000000)
            return;
    common:
        Input::Get()->AppendBindingPair(reinterpret_cast<int *>(firstKey), secondKey, input);
        return;
    }
    Input::Get()->AppendBindingPair(reinterpret_cast<int *>(firstKey), secondKey, input);
}

// FUNCTION: 0x008937D0
void Eclipse::GroupedInputMappings::AddBinding(const InputWord &key, const int &input)
{
    Input::Get()->AppendBinding(reinterpret_cast<int *>(const_cast<unsigned int *>(&key.value)),
                                const_cast<int *>(&input));
}

// FUNCTION: 0x008937F0
void Eclipse::GroupedInputMappings::AddBindingPair(const InputWord &key1, const InputWord &key2, const int &input)
{
    Input::Get()->AppendBindingPair(reinterpret_cast<int *>(const_cast<unsigned int *>(&key1.value)),
                                    reinterpret_cast<int *>(const_cast<unsigned int *>(&key2.value)),
                                    const_cast<int *>(&input));
}

// From src/Input/0x00895F10_Input_RegisterInputNames.cpp
#include "Input.h"
#include "Input/InputNameTable.h"

void Input::InputNameTable::RegisterInputName(const int &key, const ECBase::ECString &name)
{
    int k = key;
    entries.find(k);
    entries[k] = name;
    map.map[name] = (void *)k;
}

// FUNCTION: 0x00895F10
void __cdecl Input::RegisterInputNames()
{
    Input::InputNameTable::Get()->RegisterInputName(0, "AccelerateCharacterLateral");
    Input::InputNameTable::Get()->RegisterInputName(1, "AccelerateCharacterForward");
    Input::InputNameTable::Get()->RegisterInputName(2, "MoveCharacterForward");
    Input::InputNameTable::Get()->RegisterInputName(3, "MoveCharacterBackward");
    Input::InputNameTable::Get()->RegisterInputName(4, "MoveCharacterLeft");
    Input::InputNameTable::Get()->RegisterInputName(5, "MoveCharacterRight");
    Input::InputNameTable::Get()->RegisterInputName(6, "LookAndRunForward");
    Input::InputNameTable::Get()->RegisterInputName(7, "ControlCameraYaw");
    Input::InputNameTable::Get()->RegisterInputName(8, "ControlCameraZoom");
    Input::InputNameTable::Get()->RegisterInputName(9, "ControlCameraIncreasePitch");
    Input::InputNameTable::Get()->RegisterInputName(10, "ControlCameraDecreasePitch");
    Input::InputNameTable::Get()->RegisterInputName(11, "CameraControlMode_Yaw");
    Input::InputNameTable::Get()->RegisterInputName(12, "CameraControlMode_Pitch");
    Input::InputNameTable::Get()->RegisterInputName(13, "CameraControlMode_Zoom");
    Input::InputNameTable::Get()->RegisterInputName(14, "CameraControlMode");
    Input::InputNameTable::Get()->RegisterInputName(15, "CameraControlMode_SuppressZoom");
    Input::InputNameTable::Get()->RegisterInputName(16, "CameraPanMode");
    Input::InputNameTable::Get()->RegisterInputName(17, "CameraPanMode_Horizontal");
    Input::InputNameTable::Get()->RegisterInputName(18, "CameraPanMode_Vertical");
    Input::InputNameTable::Get()->RegisterInputName(19, "ControlCameraUp");
    Input::InputNameTable::Get()->RegisterInputName(20, "ControlCameraDown");
    Input::InputNameTable::Get()->RegisterInputName(21, "ControlCameraLeft");
    Input::InputNameTable::Get()->RegisterInputName(22, "ControlCameraRight");
    Input::InputNameTable::Get()->RegisterInputName(23, "ControlCameraZoomIn");
    Input::InputNameTable::Get()->RegisterInputName(24, "ControlCameraZoomOut");
    Input::InputNameTable::Get()->RegisterInputName(25, "FreeLookMode");
    Input::InputNameTable::Get()->RegisterInputName(26, "MoveCameraLeft");
    Input::InputNameTable::Get()->RegisterInputName(27, "MoveCameraRight");
    Input::InputNameTable::Get()->RegisterInputName(28, "FlyCam_Yaw");
    Input::InputNameTable::Get()->RegisterInputName(29, "FlyCam_Pitch");
    Input::InputNameTable::Get()->RegisterInputName(30, "FlyCam_MoveLeft");
    Input::InputNameTable::Get()->RegisterInputName(31, "FlyCam_MoveRight");
    Input::InputNameTable::Get()->RegisterInputName(32, "FlyCam_MoveForward");
    Input::InputNameTable::Get()->RegisterInputName(33, "FlyCam_MoveBackward");
    Input::InputNameTable::Get()->RegisterInputName(34, "FlyCam_MoveFast");
    Input::InputNameTable::Get()->RegisterInputName(35, "FlyCam_MoveSlow");
    Input::InputNameTable::Get()->RegisterInputName(36, "FlyCam_PanMode");
    Input::InputNameTable::Get()->RegisterInputName(37, "FlyCam_DollyMode");
    Input::InputNameTable::Get()->RegisterInputName(38, "FlyCam_LookMode");
    Input::InputNameTable::Get()->RegisterInputName(39, "FlyCam_YawRatio");
    Input::InputNameTable::Get()->RegisterInputName(40, "FlyCam_PitchRatio");
    Input::InputNameTable::Get()->RegisterInputName(41, "FlyCam_PanRatio");
    Input::InputNameTable::Get()->RegisterInputName(42, "FlyCam_ElevateRatio");
    Input::InputNameTable::Get()->RegisterInputName(43, "CursorPosition");
    Input::InputNameTable::Get()->RegisterInputName(44, "ObjectGlowEnabled");
    Input::InputNameTable::Get()->RegisterInputName(45, "DisplayHealthBarFloaties");
    Input::InputNameTable::Get()->RegisterInputName(46, "SelectionModifier");
    Input::InputNameTable::Get()->RegisterInputName(47, "ForceSelfTarget");
    Input::InputNameTable::Get()->RegisterInputName(48, "DragSelect");
    Input::InputNameTable::Get()->RegisterInputName(49, "InclusiveDragSelect");
    Input::InputNameTable::Get()->RegisterInputName(50, "ShowSecondaryInteraction");
    Input::InputNameTable::Get()->RegisterInputName(51, "AnalogScrollValue");
    Input::InputNameTable::Get()->RegisterInputName(52, "ConversationRadialSelectX");
    Input::InputNameTable::Get()->RegisterInputName(53, "ConversationRadialSelectY");
    Input::InputNameTable::Get()->RegisterInputName(0x39, "DisableMovement");
    Input::InputNameTable::Get()->RegisterInputName(0x36, "GUILeftCursorButton");
    Input::InputNameTable::Get()->RegisterInputName(0x37, "GUIMiddleCursorButton");
    Input::InputNameTable::Get()->RegisterInputName(0x38, "GUIRightCursorButton");
    Input::InputNameTable::Get()->RegisterInputName(58, "RadialPartySelectMode");
    Input::InputNameTable::Get()->RegisterInputName(59, "RadialPartySelectX");
    Input::InputNameTable::Get()->RegisterInputName(60, "RadialPartySelectY");
    Input::InputNameTable::Get()->RegisterInputName(61, "RadialTargetMode");
    Input::InputNameTable::Get()->RegisterInputName(62, "RadialTargetingXAxis");
    Input::InputNameTable::Get()->RegisterInputName(63, "RadialTargetingYAxis");
    Input::InputNameTable::Get()->RegisterInputName(64, "SelectionFilterNeutral");
    Input::InputNameTable::Get()->RegisterInputName(65, "SelectionFilterPlayer");
    Input::InputNameTable::Get()->RegisterInputName(66, "SelectionFilterParty");
    Input::InputNameTable::Get()->RegisterInputName(67, "SelectionFilterHostile");
    Input::InputNameTable::Get()->RegisterInputName(68, "SelectionFilterObjects");
    Input::InputNameTable::Get()->RegisterInputName(69, "EnableAutoTarget");
    Input::InputNameTable::Get()->RegisterInputName(70, "LinearAnalogTargetMode");
    Input::InputNameTable::Get()->RegisterInputName(71, "LinearAnalogTargetX");
    Input::InputNameTable::Get()->RegisterInputName(72, "LinearAnalogTargetY");
    Input::InputNameTable::Get()->RegisterInputName(73, "Pre_PerformAction");
    Input::InputNameTable::Get()->RegisterInputName(74, "Pre_PerformAbility");
    Input::InputNameTable::Get()->RegisterInputName(75, "Pre_Selection");
}

// The original translation unit of the object 0x006DC880..0x006EAD00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Input.h"
#include "MapWithDescriptor.h"
#include "InputModeGroup.h"
#include "Input/DeviceStates.h"
#include "Input/StateAnswer.h"
#include <windows.h>
#include "InputModes.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "InputMapper.h"
#include "CClientOptions.h"
#include "CRules.h"

Input *g_input;

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

// The executable calls this instantiation out of line.
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &);

template __declspec(noinline) __declspec(noalias) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor);

static __forceinline unsigned int &CurrentBindingIndex(Input::BindingList *list,
                                                       const Input::BindingList::Cursor *__restrict cursor)
{
    if (cursor->second)
        return *cursor->first;
    return list->defaultValue;
}

#include "LocString.h"
#define INPUTWORD_SET_MOUSE(obj, val)                                                                                  \
    ((obj).SetMouse(&static_cast<const unsigned int &>(static_cast<unsigned int>(val))))
#define INPUTWORD_SET_KEYBOARD(obj, val)                                                                               \
    ((obj).SetKeyboard(&static_cast<const unsigned int &>(static_cast<unsigned int>(val))))
#include "Gff4/Block.h"
#include "CBWCBlowFish/Block.h"
#include "Data/StructAccessor.h"
#include "Gff4/File.h"
#include "Quaternion.h"
#include "Map.h"
#include "ECMemory/Pools.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include <stdlib.h>
#include <wchar.h>

// GFF4 primitive field type codes (low 16 bits of a type word).

namespace
{
enum FieldTypeCode
{
    kFieldTypeString = 14
};

} // namespace

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);

}

namespace Gff4
{
ECBase::ECString __cdecl ReadChildString(void *block, unsigned int offset);

void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

void *__cdecl CopyVector3(void *out, void *block, unsigned int offset);

unsigned int __cdecl ReadUint32(void *block, unsigned int offset);

} // namespace Gff4

template __declspec(noinline) Map<unsigned int, Gff4::Block *>::Map(Gff4::Block *); // 0x004DC000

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
    InputModes::Get()->Group(L"DisableAll").barUnlistedText = 1;
    InputModes::Get()->Group(L"DisableAll").barUnlistedInputs = 1;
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
    InputModes::Get()->Group(L"Console").barUnlistedText = 1;
    InputModes::Get()->Group(L"Console").barUnlistedInputs = 1;
    InputModes::Get()->Group(L"Console").AllowInput(0x2bu);
    InputModes::Get()->DefineGroup(L"TutorialActive");
    InputModes::Get()->DefineGroup(L"TrainingTutorialMode");
    InputModes::Get()->Group(L"TrainingTutorialMode").Bar(L"SaveGameMessage -1 2");
    InputModes::Get()->DefineGroup(L"GUIContextCutscene");
    InputModes::Get()->DefineGroup(L"GUITextInput");
    InputModes::Get()->Group(L"GUITextInput").Allow(L"CursorMovedMessage");
    InputModes::Get()->Group(L"GUITextInput").AllowInput(0x2bu);
    InputModes::Get()->Group(L"GUITextInput").barUnlistedText = 1;
    InputModes::Get()->DefineGroup(L"GUIPopup");
    InputModes::Get()->Group(L"GUIPopup").Allow(L"CursorMovedMessage");
    InputModes::Get()->Group(L"GUIPopup").AllowInput(0x2bu);
    InputModes::Get()->Group(L"GUIPopup").barUnlistedText = 1;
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

typedef ECBase::ECHashMap<int, Input::BindingList>::Base InputBindingMap;

typedef stdext::_Hmap_traits<int, Input::BindingList, InputBindingMap::key_compare, InputBindingMap::allocator_type,
                             false>
    InputBindingMapTraits;

// Folded ICF bodies for unsigned int list/queue operations (0x004DF670, 0x0071C190, 0x007D7B80).
template <> inline __declspec(noinline) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

// FUNCTION: 0x006EACE0
void Gff4::Block::WriteUInt16(unsigned int offset, unsigned short *value)
{
    *(unsigned short *)((unsigned char *)this->data + offset) = *value;
}

MapWithDescriptor DAT_00c35a34((LocString()));
MapWithDescriptor DAT_00c35a6c((LocString()));
MapWithDescriptor DAT_00c35aa4((LocString()));
MapWithDescriptor DAT_00c35adc((LocString()));

// FUNCTION: 0x00AD17C0 `dynamic initializer for 'DAT_00c35a34''
// FUNCTION: 0x00AD17F0 `dynamic initializer for 'DAT_00c35a6c''
// FUNCTION: 0x00AD1820 `dynamic initializer for 'DAT_00c35aa4''
// FUNCTION: 0x00AD1850 `dynamic initializer for 'DAT_00c35adc''
// FUNCTION: 0x00AD72C0 `dynamic atexit destructor for 'DAT_00c35a34''
// FUNCTION: 0x00AD72D0 `dynamic atexit destructor for 'DAT_00c35a6c''
// FUNCTION: 0x00AD72E0 `dynamic atexit destructor for 'DAT_00c35aa4''
// FUNCTION: 0x00AD72F0 `dynamic atexit destructor for 'DAT_00c35adc''

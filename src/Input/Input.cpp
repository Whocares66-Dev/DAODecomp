#include "Input.h"
#include "InputModeGroup.h"
#include <windows.h>
#include "InputModes.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWordLegacyTypes.h"
#include "InputWord.h"
#include "Stub.h"
#include "InputMapper.h"
#include "ECBase/ECString.h"
#include "CClientOptions.h"

Input* g_input;

namespace std {
template <> void list<unsigned int>::push_back(const unsigned int&);
}


extern CClientOptions* g_ClientOptions;

// From src/Input/0x006DC880_Input_AllowModes.cpp
// FUNCTION: 0x006DC880
void Input::AllowModes(const ECBase::ECString& text, const ECBase::ECString* names, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        static_cast<InputModes*>(InputModes::Get())->Group(*names).Allow(text);
        ++names;
    }
}

// From src/Input/0x006DC8C0_Input_AllowInputModes.cpp
// FUNCTION: 0x006DC8C0
void __cdecl Input::AllowInputModes(unsigned int* input, const ECBase::ECString* names, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        ((InputModes*)InputModes::Get())->Group(*names).AllowInput(input);
        ++names;
    }
}

// From src/Input/0x006E2FD0_Input_SetPerformActionKeys.cpp
// FUNCTION: 0x006E2FD0
void Input::SetPerformActionKeys()
{
    if (!s_actionsRegistered)
        return;
    Eclipse::GroupedInputMappings* g = Eclipse::GroupedInputMappings::Get();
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

// FUNCTION: 0x006EA970
void Input::SaveKeyBindings()
{
    if (s_actionsRegistered) {
        Eclipse::GroupedInputMappings::Get()->SaveToConfig(g_ClientOptions->str550 + L"KeyBindings.ini");
    }
}

// From src/Input/0x00891170_Input_Bind.cpp
// FUNCTION: 0x00891170
void Input::Bind(int* key, int input)
{
    unsigned idx = (unsigned)*key;
    Binding* p;
    if (idx < bindings.size())
        p = &bindings[idx];
    else
        p = &ECBase::ECDynArray<Binding>::s_default;
    int* value = ((Stub*)&key)->CopyDword(input);
    *p = *(Binding*)&InputBinding(*value);
}

// From src/Input/0x00891C30_Input_Get.cpp
// FUNCTION: 0x00891C30
Input* Input::Get()
{
    if (g_input == 0) {
        g_input = new Input();
    }
    return g_input;
}

// From src/Input/0x00892210_Input_AppendBinding.cpp
// FUNCTION: 0x00892210
int Input::AppendBinding(int* key, int* input)
{
    bindings.push_back((const Binding&)InputBinding(*key));
    int count = bindings.InlineSize();
    key = (int*)(count + -1);
    map[*input].push_back(*(unsigned int*)&key);
    return bindings.InlineSize() + -1;
}

// From src/Input/0x008922A0_Input_AppendBindingPair.cpp
// FUNCTION: 0x008922A0
int Input::AppendBindingPair(int* key1, int* key2, int* input)
{
    bindings.push_back((const Binding&)InputBinding(*key1, *key2));
    key2 = (int*)(bindings.InlineSize() - 1);
    map[*input].push_back(*(unsigned int*)&key2);
    return bindings.InlineSize() - 1;
}

// From src/Input/0x00892820_Input_AddMapperEntry.cpp
// FUNCTION: 0x00892820
void __stdcall Input::AddMapperEntry(unsigned int* key, unsigned int* state, void* text, unsigned char* flag)
{
    InputMapper::Get()->AddEntry(key, state, (ECBase::ECString*)(text), (bool*)(flag));
}

// From src/Input/0x008937D0_Input_AddBinding.cpp
// FUNCTION: 0x008937D0
void __stdcall Input::AddBinding(int* key, int* input)
{
    Get()->AppendBinding(key, input);
}

// From src/Input/0x008937F0_Input_AddBindingPair.cpp
// FUNCTION: 0x008937F0
void __stdcall Input::AddBindingPair(int* key1, int* key2, int* input)
{
    Get()->AppendBindingPair(key1, key2, input);
}

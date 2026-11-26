#include "Input.h"
#include "ECBase/ECString.h"
#include "CClientOptions.h"
#include <windows.h>
#include "InputModes.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void LoadFromConfig(const ECBase::ECString& path);
};
}



extern CClientOptions* g_ClientOptions;

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace InputWord {
unsigned int* __cdecl Validated(unsigned int* out, const unsigned int* unused, const unsigned int* word);
}

// the exe calls the binding list's front out of line (0x00697BF0)
namespace std { template<> unsigned int& list<unsigned int>::front(); }

// From src/Input/0x006EA8F0_Input_LoadKeyBindings.cpp
// FUNCTION: 0x006EA8F0
void Input::LoadKeyBindings()
{
    if (s_actionsRegistered) {
        Eclipse::GroupedInputMappings::Get()->LoadFromConfig(g_ClientOptions->str550 + L"KeyBindings.ini");
    }
}

// From src/Input/0x00891100_Input_IsKeyValidForBinding.cpp
// FUNCTION: 0x00891100
int Input::IsKeyValidForBinding(int* index, unsigned int* word)
{
    unsigned int idx = *index;
    InputBinding* b;
    if (idx < bindings.InlineSize())
        b = &bindings.CheckedAt(idx);
    else
        b = (InputBinding*)&ECBase::ECDynArray<Input::Binding>::s_default;
    if (*word != 0) {
        if (*InputWord::Validated((unsigned int*)&word, (const unsigned int*)b->FirstKey((int*)&index), (const unsigned int*)word) == 0)
            return 0;
    }
    return 1;
}

// From src/Input/0x008924F0_Input_IntValue.cpp
// FUNCTION: 0x008924F0
int Input::IntValue(int* param_1)
{
    int* key = param_1;
    if (!((InputModes*)InputModes::Get())->AllowsInput((unsigned int*)key))
        return 0;
    BindingList* lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int&>(lst->front());
    InputBinding* b;
    b = (InputBinding*)&bindings[idx];
    int* p = b->FirstKey((int*)&param_1);
    if (*p == 0)
        return 0;
    StateAnswer ans;
    ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey((int*)&param_1), &ans);
    return ans.AsInt();
}

// From src/Input/0x008925B0_Input_FloatValue.cpp
// FUNCTION: 0x008925B0
float Input::FloatValue(int* param_1)
{
    int* key = param_1;
    if (!((InputModes*)InputModes::Get())->AllowsInput((unsigned int*)key))
        return 0.0f;
    BindingList* lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int&>(lst->front());
    InputBinding* b;
    b = (InputBinding*)&bindings[idx];
    int* p = b->FirstKey((int*)&param_1);
    if (*p == 0)
        return 0.0f;
    StateAnswer ans;
    ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned int*)b->FirstKey((int*)&param_1), &ans);
    return ans.AsFloat();
}

// From src/Input/0x00892670_Input_AxisPair.cpp
// FUNCTION: 0x00892670
int* Input::AxisPair(int* out, int* key)
{
    int* k = key;
    if (((InputModes*)InputModes::Get())->AllowsInput((unsigned int*)k)) {
        BindingList* lst = &map[*k];
        unsigned int idx = static_cast<volatile unsigned int&>(lst->front());
        InputBinding* b;
        b = (InputBinding*)&bindings[idx];
        if (*b->FirstKey((int*)&key) != 0) {
            if (*b->SecondKey((int*)&key) != 0) {
                StateAnswer a;
                StateAnswer c;
                ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey((int*)&key), &a);
                ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->SecondKey((int*)&key), &c);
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

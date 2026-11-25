#include <windows.h>
#include "Input.h"
#include "InputModes.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"

// the exe calls the binding list's front out of line (0x00697BF0)
namespace std { template<> unsigned int& list<unsigned int>::front(); }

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

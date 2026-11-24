#include <windows.h>
#include "InputModes.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"

// the exe calls the binding list's front out of line (0x00697BF0)
namespace std { template<> unsigned int& list<unsigned int>::front(); }
namespace stdext {
template<class K, class V> struct hash_map { void* operator[](const int* key); };
}
class InputBinding { public: int* FirstKey(int* out); };
namespace Input {
class BindingList;
class Binding { public: int unk0[3]; };
struct Context {
    ECBase::ECDynArray<Binding> bindings;
    stdext::hash_map<int, BindingList> map;
};

// FUNCTION: 0x008924F0
int __fastcall IntValue(Context* self, void*, int* param_1)
{
    int* key = param_1;
    if (!((InputModes*)InputModes::Get())->AllowsInput((unsigned int*)key))
        return 0;
    std::list<unsigned int>* lst = (std::list<unsigned int>*)self->map[key];
    unsigned int idx = static_cast<volatile unsigned int&>(lst->front());
    InputBinding* b;
    b = (InputBinding*)&self->bindings[idx];
    int* p = b->FirstKey((int*)&param_1);
    if (*p == 0)
        return 0;
    StateAnswer ans;
    ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey((int*)&param_1), &ans);
    return ans.AsInt();
}
}


#include <windows.h>
#include "InputModes.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"

namespace std {
template<> class list<unsigned int> {
public:
    int unk0; void* unk4; int unk8; Quad q;
    void* front();
};
}
namespace stdext {
template<class K, class V> struct hash_map { void* operator[](const int* key); };
}
class InputBinding { public: int* FirstKey(int* out); };
namespace Input {
class BindingList;
class Binding { public: int unk0[3]; };
struct Context {
    std::vector<Binding> bindings;
    stdext::hash_map<int, BindingList> map;
};
__forceinline Binding& BindingAt(std::vector<Binding>& bindings, unsigned idx) {
    int begin = *(volatile int*)&bindings.first;
    unsigned size = begin == 0 ? 0 : ((int)bindings.last - begin) / 12;
    if (idx < size) return *(Binding*)(*(volatile int*)&bindings.first + idx * 12);
    return std::vector<Binding>::s_default;
}

// FUNCTION: 0x008924F0
int __fastcall IntValue(Context* self, void*, int* param_1)
{
    int* key = param_1;
    if (!((InputModes*)InputModes::Get())->AllowsInput(*(const std::wstring*)key))
        return 0;
    std::list<unsigned int>* lst = (std::list<unsigned int>*)self->map[key];
    unsigned int idx = *(volatile unsigned int*)lst->front();
    InputBinding* b;
    b = (InputBinding*)&BindingAt(self->bindings, idx);
    int* p = b->FirstKey((int*)&param_1);
    if (*p == 0)
        return 0;
    StateAnswer ans;
    ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey((int*)&param_1), &ans);
    return ans.AsInt();
}
}


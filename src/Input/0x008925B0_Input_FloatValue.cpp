#include <windows.h>
#include "InputModes.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"

namespace std {
template<> class list<unsigned int> : public list<int> {
public:
    void* front();
};
}

namespace stdext {
template<class K, class V> struct hash_map { void* operator[](const int* key); };
}
class InputBinding {
public:
    int* FirstKey(int* out);
};
namespace Input {
class BindingList;
class Input {
public:
    class Binding { public: int unk0[3]; };
    float FloatValue(int* param_1);
    std::vector<Binding> bindings;
    stdext::hash_map<int, BindingList> map;
};

// FUNCTION: 0x008925B0
float Input::FloatValue(int* param_1)
{
    int* key = param_1;
    if (!((InputModes*)InputModes::Get())->AllowsInput(*(const std::wstring*)key))
        return 0.0f;
    std::list<unsigned int>* lst = (std::list<unsigned int>*)map[key];
    unsigned int idx = *(volatile unsigned int*)lst->front();
    InputBinding* b;
    int begin = *(volatile int*)&bindings.first;
    unsigned count = begin == 0 ? 0 : ((int)bindings.last - begin) / 12;
    if (idx < count)
        b = (InputBinding*)((int)bindings.first + idx * 12);
    else
        b = (InputBinding*)&std::vector<Binding>::s_default;
    int* p = b->FirstKey((int*)&param_1);
    if (*p == 0)
        return 0.0f;
    StateAnswer ans;
    ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned int*)b->FirstKey((int*)&param_1), &ans);
    return ans.AsFloat();
}
}


#include "InputModes.h"  // verified class header (tools/adopt.py)
#include "Input/StateAnswer.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> struct list { T* front(); };
template<class T> struct vector { static int s_default[3]; };
}

namespace stdext {
template<class K, class V> struct hash_map { void* operator[](int* key); int unk0[4]; };
}

class InputBinding {
public:
    int pad[3];
    int* FirstKey(int** out);
    int* SecondKey(int** out);
};

class DeviceStates {
public:
    static DeviceStates* Get();
    void GetInputState(int* key, void* out);
};

class InputAxisPair {
public:
    class Binding;
    class BindingList;
    int* AxisPair(int* out, int* key);
    unsigned int BindingCount() { return bindBegin == 0 ? 0 : (bindEnd - bindBegin) / 12; }
    int unk0;
    int bindBegin;
    int bindEnd;
    int pad0c;
    stdext::hash_map<int, BindingList> map;
};

// FUNCTION: 0x00892670
int* InputAxisPair::AxisPair(int* out, int* key)
{
    int* k = key;
    if (((InputModes*)InputModes::Get())->AllowsInput(*(const std::wstring*)k)) {
        unsigned int idx = *((std::list<unsigned int>*)map[k])->front();
        InputBinding* b;
        if (idx < BindingCount())
            b = (InputBinding*)*(volatile int*)&bindBegin + idx;
        else
            b = (InputBinding*)&std::vector<InputAxisPair::Binding>::s_default;
        if (*b->FirstKey(&key) != 0) {
            if (*b->SecondKey(&key) != 0) {
                Input::StateAnswer a;
                Input::StateAnswer c;
                DeviceStates::Get()->GetInputState(b->FirstKey(&key), &a);
                DeviceStates::Get()->GetInputState(b->SecondKey(&key), &c);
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

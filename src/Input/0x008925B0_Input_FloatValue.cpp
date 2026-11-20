#include <windows.h>

namespace std {
template<class T> struct list { void* front(); };
template<class T> struct vector {
 static T s_default;
 int unk0;
 volatile int bindBegin;
 int bindEnd;
 int unkC;
 __forceinline unsigned size() { int begin = bindBegin; return begin == 0 ? 0 : (bindEnd - begin) / 12; }
 __forceinline T& operator[](unsigned idx) { if (idx < size()) return *(T*)(bindBegin + idx * 12); return s_default; }
};
}

namespace stdext {
template<class K, class V> struct hash_map { void* operator[](const int* key); };
}

class InputModes {
public:
    static void* Get();
    bool AllowsInput(int* input);
};

class InputBinding {
public:
    int* FirstKey(int* out);
};

class Input {
public:
    class BindingList;
    class Binding { public: int unk0[3]; };
    class StateAnswer {
    public:
        StateAnswer();
        float AsFloat();
        int pad[2];
    };
    class DeviceStates {
    public:
        static void* Get();
        void GetInputState(int* key, void* out);
    };
    float FloatValue(int* param_1);
    std::vector<Binding> bindings;
    stdext::hash_map<int, BindingList> map;
};

__forceinline InputBinding* BindingAt(int begin, unsigned int idx) { return (InputBinding*)(begin + idx * 12); }

// FUNCTION: 0x008925B0
float Input::FloatValue(int* param_1)
{
    int* key = param_1;
    if (!((InputModes*)InputModes::Get())->AllowsInput(key))
        return 0.0f;
    std::list<unsigned int>* lst = (std::list<unsigned int>*)map[key];
    unsigned int idx = *(volatile unsigned int*)lst->front();
    InputBinding* b;
    b = (InputBinding*)&bindings[idx];
    int* p = b->FirstKey((int*)&param_1);
    if (*p == 0)
        return 0.0f;
    StateAnswer ans;
    ((DeviceStates*)DeviceStates::Get())->GetInputState(b->FirstKey((int*)&param_1), &ans);
    return ans.AsFloat();
}





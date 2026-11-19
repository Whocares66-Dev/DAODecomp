namespace std {
template<class T> struct list { T* front(); };
template<class T> struct vector { static int s_default[3]; };
}

namespace stdext {
template<class K, class V> struct hash_map { void* operator[](int* key); int unk0[4]; };
}

class InputModes {
public:
    static InputModes* Get();
    bool AllowsInput(int* input);
};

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

class Input {
public:
    class Binding;
    class BindingList;
    class StateAnswer {
    public:
        StateAnswer();
        int AsInt();
        int pad[2];
    };
    int* AxisPair(int* out, int* key);
    unsigned int BindingCount() { return bindBegin == 0 ? 0 : (bindEnd - bindBegin) / 12; }
    int unk0;
    int bindBegin;
    int bindEnd;
    int pad0c;
    stdext::hash_map<int, BindingList> map;
};

// FUNCTION: 0x00892670
int* Input::AxisPair(int* out, int* key)
{
    int* k = key;
    if (InputModes::Get()->AllowsInput(k)) {
        unsigned int idx = *((std::list<unsigned int>*)map[k])->front();
        InputBinding* b;
        if (idx < BindingCount())
            b = (InputBinding*)*(volatile int*)&bindBegin + idx;
        else
            b = (InputBinding*)&std::vector<Input::Binding>::s_default;
        if (*b->FirstKey(&key) != 0) {
            if (*b->SecondKey(&key) != 0) {
                StateAnswer a;
                StateAnswer c;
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

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace ECInput {
struct Event {
    Event(unsigned int* word, unsigned int* state, unsigned int timestamp, unsigned int sequence);
    unsigned int unk[4];
};

class RawInputWin32 {
public:
    void ReleaseHeldKeys(void* sink);
    unsigned int GetModifierMask();
    bool IsModifierScancode(int* scancode);
    bool IsScancodeDown(int* scancode);
    char pad0[0x3d];
    unsigned char keyboardState[0x100];
};
}

class InputWord {
public:
    unsigned int* SetKeyboard(const unsigned int* code);
    unsigned int* MakeKeyboard(unsigned int* code, unsigned int* mods);
    unsigned int value;
};

// FUNCTION: 0x0087EE80
void ECInput::RawInputWin32::ReleaseHeldKeys(void* sink)
{
    unsigned int mask = GetModifierMask();
    unsigned int code = 0;
    void* vec = sink;
    do {
        unsigned int cur = code;
        if (!IsModifierScancode((int*)&code)) {
            if (IsScancodeDown((int*)&code)) {
                InputWord a;
                InputWord b;
                sink = (void*)0x10000;
                code = cur;
                ((std::vector<Event>*)vec)->push_back(
                    Event(b.MakeKeyboard(&code, &mask), a.SetKeyboard((const unsigned int*)&sink), 0, 0));
                keyboardState[cur] = 0;
            }
        }
        code = cur + 1;
    } while (code < 0x100);
}

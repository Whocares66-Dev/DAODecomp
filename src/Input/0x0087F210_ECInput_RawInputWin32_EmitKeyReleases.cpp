namespace std {
template<class T> class vector {
public:
    void push_back(T v);
};
}

namespace InputWord {
struct Word {
    int unk0;
    unsigned int* SetKeyboard(const unsigned int* code);
    unsigned int* MakeKeyboard(unsigned int* code, unsigned int* mods);
};
}

namespace ECInput {
struct Event {
    Event(unsigned int* word, unsigned int* state, unsigned int timestamp, unsigned int sequence);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};

class RawInputWin32 {
public:
    bool IsModifierScancode(int* scancode);
    bool IsScancodeDown(int* scancode);
    void EmitKeyReleases(unsigned int* mask, void* sink);
    char pad0[0x3d];
};
}

__declspec(noinline) bool ECInput::RawInputWin32::IsModifierScancode(int* scancode) { return *scancode != 0; }
__declspec(noinline) bool ECInput::RawInputWin32::IsScancodeDown(int* scancode) { return *scancode != 0; }

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x0087F210
void ECInput::RawInputWin32::EmitKeyReleases(unsigned int* mask, void* sink)
{
    std::vector<void*>* this_00 = (std::vector<void*>*)sink;
    unsigned int i = 0;
    unsigned int local_1c = i;
    do {
        if (!IsModifierScancode((int*)&local_1c)) {
            if (IsScancodeDown((int*)&local_1c)) {
                sink = (void*)0x10000;
                local_1c = i;
                InputWord::Word wordA;
                InputWord::Word wordB;
                int store[4];
                void* value = new (store) ECInput::Event(wordB.MakeKeyboard(&local_1c, (unsigned int*)&mask),
                                  wordA.SetKeyboard((const unsigned int*)&sink), 0, 0);
                this_00->push_back(value);
            }
        }
        i += 1;
        local_1c = i;
    } while (i < 0x100);
}

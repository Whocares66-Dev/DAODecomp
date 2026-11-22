// Candidate for 0x0087EF30 ECInput::RawInputWin32::ReleaseHeldMouseButtons.

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

#include "ECInput/Event.h"

namespace ECInput {

class RawInputWin32 {
public:
    unsigned int GetModifierMask();
    void ReleaseHeldMouseButtons(std::vector<ECInput::Event>* events);
    char pad0[0x188];
    unsigned char mouseButtons[8];
};
}

class InputWord {
public:
    unsigned int* SetMouse(const unsigned int* code);
    unsigned int* MakeMouse(unsigned int* code, unsigned int* mods);
    unsigned int word;
    __forceinline InputWord() {}
};

class Stub {
public:
    char GetByte_0xC();
};

struct EventBuf {
    unsigned int a, b, c, d;
};

extern char* g_ClientOptions;

// FUNCTION: 0x0087EF30
void ECInput::RawInputWin32::ReleaseHeldMouseButtons(std::vector<ECInput::Event>* events)
{
    unsigned int mods = GetModifierMask();
    std::vector<ECInput::Event>* vec = events;
    if (mouseButtons[0] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        char c = ((Stub*)(g_ClientOptions + 0x350))->GetByte_0xC();
        unsigned int code = (c != 0) + 0xc;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[0] = 0;
    }
    if (mouseButtons[1] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        char c = ((Stub*)(g_ClientOptions + 0x350))->GetByte_0xC();
        unsigned int code = (c == 0) + 0xc;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[1] = 0;
    }
    if (mouseButtons[2] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        unsigned int code = 0xe;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[2] = 0;
    }
    if (mouseButtons[3] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        unsigned int code = 0xf;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[3] = 0;
    }
    if (mouseButtons[4] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        unsigned int code = 0x10;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[4] = 0;
    }
    if (mouseButtons[5] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        unsigned int code = 0x11;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[5] = 0;
    }
    if (mouseButtons[6] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        unsigned int code = 0x12;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[6] = 0;
    }
    if (mouseButtons[7] & 0x80) {
        events = (std::vector<ECInput::Event>*)0x10000;
        unsigned int code = 0x13;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods), InputWord().SetMouse((const unsigned int*)&events), 0, 0));
        mouseButtons[7] = 0;
    }
}

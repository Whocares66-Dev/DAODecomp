// best attempt, score 26 (0 = match), GPT-6.1 Terra (Codex): Score 26, first difference +0xA; remaining differences swap EBP and EDI for this and 0x10000 throughout. Event temporary and corrected second button arithmetic matched structure and size; tried local declaration and first-use order, parameter types, aliases, conditional forms and temporaries without changing register allocation. Suspect compiler register allocation.
class Stub {
public:
    char GetByte_0xC();
};

struct ClientOptions {
    char pad0[0x350];
};
extern ClientOptions* g_ClientOptions;

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
    char pad[16];
};
}

class InputWord {
public:
    unsigned int* SetMouse(const unsigned int* code);
    unsigned int* MakeMouse(unsigned int* code, unsigned int* mods);
    unsigned int word;
};

#include "ECInput/Event.h"

namespace ECInput {
class RawInputWin32 {
public:
    void EmitMouseButtonReleases(unsigned int param_1, std::vector<Event>* param_2);
    char pad0[0x188];
    unsigned char mouseButtons[8];
};
}

__forceinline void AppendRelease(std::vector<ECInput::Event>* out, const ECInput::Event& value) { out->push_back(value); }

// FUNCTION: 0x0087F330
void ECInput::RawInputWin32::EmitMouseButtonReleases(unsigned int param_1, std::vector<Event>* param_2)
{
    std::vector<Event>* out = param_2;
    if (mouseButtons[0] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = (((Stub*)((char*)g_ClientOptions + 0x350))->GetByte_0xC() != 0) + 0xc;
        InputWord a, b;
        AppendRelease(out, Event(b.MakeMouse(&local_1c, &param_1), a.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[1] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0xc + (((Stub*)((char*)g_ClientOptions + 0x350))->GetByte_0xC() == 0);
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[2] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0xe;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[3] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0xf;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[4] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0x10;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[5] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0x11;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[6] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0x12;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
    if (mouseButtons[7] & 0x80) {
        param_2 = (std::vector<Event>*)0x10000;
        unsigned int local_1c = 0x13;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int*)&param_2), 0, 0));
    }
}



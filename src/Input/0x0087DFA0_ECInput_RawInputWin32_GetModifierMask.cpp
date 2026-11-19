// Candidate for 0x0087DFA0 ECInput::RawInputWin32::GetModifierMask.

namespace ECInput {

class RawInputWin32 {
public:
    unsigned int GetModifierMask();
    __declspec(noinline) bool IsScancodeDown(int* scancode);
    unsigned char keyboardState[0x100];
};

}

__declspec(noinline) bool ECInput::RawInputWin32::IsScancodeDown(int* scancode)
{
    return keyboardState[*scancode] != 0;
}

// FUNCTION: 0x0087DFA0
unsigned int ECInput::RawInputWin32::GetModifierMask()
{
    int sc = 0x36;
    unsigned int edi;
    unsigned int esi;
    unsigned int r;
    if (IsScancodeDown(&sc) || (sc = 0x2a, IsScancodeDown(&sc))) {
        edi = 0x100000;
    } else {
        edi = 0;
    }
    sc = 0xb8;
    if (IsScancodeDown(&sc) || (sc = 0x38, IsScancodeDown(&sc))) {
        esi = 0x400000;
    } else {
        esi = 0;
    }
    sc = 0x9d;
    if (IsScancodeDown(&sc) || (sc = 0x1d, IsScancodeDown(&sc))) {
        r = 0x200000;
    } else {
        r = 0;
    }
    return r | esi | edi;
}

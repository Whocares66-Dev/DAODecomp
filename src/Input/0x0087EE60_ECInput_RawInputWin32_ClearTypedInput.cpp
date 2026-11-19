// Candidate for 0x0087EE60 ECInput::RawInputWin32::ClearTypedInput.

namespace std {
template<class T> struct vector {
    char pad[0x10];
    void _Tidy(bool wipe);
};
}

namespace ECInput {
struct Event { int unk0; int unk4; int unk8; int unkC; };

class RawInputWin32 {
public:
    void ClearTypedInput();
    char pad0[0x140];
    std::vector<unsigned short> typedCharacters;
    std::vector<Event> windowKeyEvents;
};
}

// FUNCTION: 0x0087EE60
void ECInput::RawInputWin32::ClearTypedInput()
{
    typedCharacters._Tidy(false);
    windowKeyEvents._Tidy(false);
}

// Candidate for 0x0087EE60 ECInput::RawInputWin32::ClearTypedInput.

#include "ECInput/Event.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> struct vector {
    char pad[0x10];
    void _Tidy(bool wipe);
};
}

namespace ECInput {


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

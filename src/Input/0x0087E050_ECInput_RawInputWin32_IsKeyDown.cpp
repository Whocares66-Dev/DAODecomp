// Candidate for 0x0087E050 ECInput::RawInputWin32::IsKeyDown.

#include "InputWord.h"  // verified class header (tools/adopt.py)


namespace ECInput {
class RawInputWin32 {
public:
    bool IsKeyDown(unsigned int* word);
    bool IsScancodeDown(InputWord* scancode);
};
}

// FUNCTION: 0x0087E050
bool ECInput::RawInputWin32::IsKeyDown(unsigned int* word)
{
    InputWord w;
    w.value = *word;
    w.value = w.GetCode();
    return IsScancodeDown(&w);
}

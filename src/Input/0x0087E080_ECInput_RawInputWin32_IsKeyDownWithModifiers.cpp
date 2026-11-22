#include "Input/StateAnswer.h"  // verified class header (tools/adopt.py)
namespace Input {

}

class InputWord {
public:
    unsigned int value;
    unsigned int GetCode();
    unsigned int GetModifiers() const;
};

namespace ECInput {
class RawInputWin32 {
public:
    unsigned int GetModifierMask();
    bool IsKeyDown(unsigned int* word);
    void IsKeyDownWithModifiers(unsigned int* word, Input::StateAnswer* answer);
};
}

// FUNCTION: 0x0087E080
void ECInput::RawInputWin32::IsKeyDownWithModifiers(unsigned int* word, Input::StateAnswer* answer)
{
    unsigned int mask = GetModifierMask();
    {
        InputWord key = *(InputWord*)word;
        if (key.GetCode() != 0) {
            if (!IsKeyDown(word))
                return;
        }
    }
    bool down = ((InputWord*)word)->GetModifiers() == mask;
    answer->SetBool(down);
}

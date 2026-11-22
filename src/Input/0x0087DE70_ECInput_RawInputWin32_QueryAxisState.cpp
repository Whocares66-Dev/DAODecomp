// Candidate for 0x0087DE70 ECInput::RawInputWin32::QueryAxisState.

#include "Input/StateAnswer.h"  // verified class header (tools/adopt.py)
class Stub {
public:
    void* CopyDword(const unsigned int* src);
    int unk0;
};

class InputWord {
public:
    unsigned int* MakeAxis(unsigned int* code);
    unsigned int value;
};

namespace Input {

}

namespace ECInput {
class RawInputWin32 {
public:
    void QueryAxisState(unsigned int* word, Input::StateAnswer* answer);
    int unk0;
    int cursorX;
    int cursorY;
};
}

struct AxisTemps { InputWord w; Stub s; };

__forceinline const unsigned int* AxisWord(AxisTemps& t, unsigned int axis)
{
    t.w.MakeAxis(&axis);
    return (const unsigned int*)t.s.CopyDword(&t.w.value);
}

// FUNCTION: 0x0087DE70
void ECInput::RawInputWin32::QueryAxisState(unsigned int* word, Input::StateAnswer* answer)
{
    AxisTemps t;
    if (*word == *AxisWord(t, 0)) {
        answer->SetInt(cursorX);
        return;
    }
    if (*word == *AxisWord(t, 1)) {
        answer->SetInt(cursorY);
    }
}

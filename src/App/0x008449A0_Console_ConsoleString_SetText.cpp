// Candidate for 0x008449A0 Console::ConsoleString::SetText. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace Console {
class ConsoleString {
public:
    int unk0;
    ECBase::ECString str;
    void SetText(const wchar_t* text);
};
}

// FUNCTION: 0x008449A0
void Console::ConsoleString::SetText(const wchar_t* text)
{
    str.Assign(text);
}

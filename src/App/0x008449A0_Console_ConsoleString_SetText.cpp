// Candidate for 0x008449A0 Console::ConsoleString::SetText. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
class ECString {
public:
    void Assign(void* text);
};
}

namespace Console {
class ConsoleString {
public:
    int unk0;
    ECBase::ECString str;
    void SetText(void* text);
};
}

// FUNCTION: 0x008449A0
void Console::ConsoleString::SetText(void* text)
{
    str.Assign(text);
}

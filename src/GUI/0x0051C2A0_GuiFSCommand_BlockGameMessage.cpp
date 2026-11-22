// Add the out-of-line string operations used here to the shared string declaration.
#define STDWSTRING_GS_BUFFER
#define append(s) append(s); unsigned find(unsigned short ch, unsigned pos); wstring substr(unsigned pos, unsigned count)
#include "InputModeGroup.h"
#undef append

// These independently consolidated headers carry incompatible private STL stand-ins.
#define std InputModesStd
#define InputModeGroup InputModesGroupLayout
#include "InputModes.h"
#undef InputModeGroup
#undef std

class GuiFSCommand {
public:
    static void BlockGameMessage(int unused, const char* text);
};

// FUNCTION: 0x0051C2A0
void GuiFSCommand::BlockGameMessage(int unused, const char* text)
{
    std::wstring full(text);
    unsigned pos = full.find(0x20, 0);
    std::wstring first = full.substr(0, pos);
    std::wstring second = full.substr(pos + 1, 0xffffffff);
    typedef InputModeGroup* (InputModes::*GroupResult)(void*);
    (static_cast<InputModes*>(InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&first)->Bar(&second);
}

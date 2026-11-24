#include "InputModeGroup.h"

// These independently consolidated headers carry incompatible private STL stand-ins.
namespace InputModesStd { using std::pair; }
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
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString first = full.CheckedSubstring(0, pos);
    ECBase::ECString second = full.CheckedSubstring(pos + 1, 0xffffffff);
    typedef InputModeGroup* (InputModes::*GroupResult)(void*);
    (static_cast<InputModes*>(InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&first)->Bar(&second);
}

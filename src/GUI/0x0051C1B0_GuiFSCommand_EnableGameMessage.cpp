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
    static void EnableGameMessage(int unused, const char* text);
};

// FUNCTION: 0x0051C1B0
void GuiFSCommand::EnableGameMessage(int unused, const char* text)
{
    ECBase::ECString full(text);
    unsigned sp = full.find(L' ', 0);
    ECBase::ECString a = full.CheckedSubstring(0, sp);
    ECBase::ECString b = full.CheckedSubstring(sp + 1, -1);
    typedef InputModeGroup* (InputModes::*GroupResult)(void*);
    (static_cast<InputModes*>(InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&a)->Allow(&b);
}

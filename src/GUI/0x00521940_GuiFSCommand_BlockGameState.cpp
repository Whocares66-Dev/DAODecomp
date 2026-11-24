#include "InputModeGroup.h"

// These independently consolidated headers carry incompatible private STL stand-ins.
namespace InputModesStd { using std::pair; }
#define std InputModesStd
#define InputModeGroup InputModesGroupLayout
#include "InputModes.h"
#undef InputModeGroup
#undef std

namespace InputNameTableStd { using InputModesStd::wstring; }
#define std InputNameTableStd
#include "Input/InputNameTable.h"
#undef std

class GuiFSCommand {
public:
    static void BlockGameState(int unused, const char* text);
};

// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(int unused, const char* text)
{
    ECBase::ECString local64(text);
    unsigned pos = local64.find(L' ', 0);
    ECBase::ECString local2c = local64.CheckedSubstring(0, pos);
    ECBase::ECString local48 = local64.CheckedSubstring(pos + 1, 0xffffffff);
    unsigned input = ((Input::InputNameTable*)Input::InputNameTable::Get())->GetId(&local48);
    typedef void* (InputModes::*GroupResult)(void*);
    ((InputModeGroup*)(((InputModes*)InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&local2c))->BarInput(&input);
}

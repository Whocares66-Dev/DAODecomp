#include <windows.h>

// Isolate incompatible helper declarations in the independently verified headers.
#define std InputNameTableStd
#include "Input/InputNameTable.h"
#undef std

namespace InputModesStd { using InputNameTableStd::wstring; }
#define std InputModesStd
#define InputModeGroup InputModesGroupDeclaration
#include "InputModes.h"
#undef InputModeGroup
#undef std

// Add the out-of-line overloads used here without changing string storage.
#define size size; unsigned find(wchar_t, unsigned); wstring substr(unsigned, unsigned)
#include <StdWString.h>
#undef size
#include "InputModeGroup.h"


class GuiFSCommand {
public:
    static void EnableGameState(int unused, const char* text);
};

// FUNCTION: 0x00521840
void GuiFSCommand::EnableGameState(int unused, const char* text)
{
    ECBase::ECString name(text);
    unsigned idx = name.find(0x20, 0);
    ECBase::ECString group = name.substr(0, idx);
    ECBase::ECString action = name.substr(idx + 1, 0xffffffff);
    unsigned int id = ((Input::InputNameTable*)Input::InputNameTable::Get())->GetId(&action);
    // Group forwards GroupAt's result, although its header declares void.
    typedef InputModeGroup* (InputModes::*GroupResult)(void*);
    (((InputModes*)InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&group)->AllowInput(&id);
}


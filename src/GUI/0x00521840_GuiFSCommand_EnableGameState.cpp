#include <windows.h>

// Isolate incompatible helper declarations in the independently verified headers.
#define std InputNameTableStd
#define NamedWStringMap InputNameTableNamedWStringMap
#include "Input/InputNameTable.h"
#undef NamedWStringMap
#undef std

#define std InputModesStd
#define NamedWStringMap InputModesNamedWStringMap
#define InputModeGroup InputModesGroupDeclaration
#include "InputModes.h"
#undef InputModeGroup
#undef NamedWStringMap
#undef std

// Add the out-of-line overloads used here without changing string storage.
#define STDWSTRING_GS_BUFFER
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
    std::wstring name(text);
    unsigned idx = name.find(0x20, 0);
    std::wstring group = name.substr(0, idx);
    std::wstring action = name.substr(idx + 1, 0xffffffff);
    unsigned int id = ((Input::InputNameTable*)Input::InputNameTable::Get())->GetId(&action);
    // Group forwards GroupAt's result, although its header declares void.
    typedef InputModeGroup* (InputModes::*GroupResult)(void*);
    (((InputModes*)InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&group)->AllowInput(&id);
}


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

#define std InputNameTableStd
#define NamedWStringMap InputNameTableNamedMap
#include "Input/InputNameTable.h"
#undef NamedWStringMap
#undef std

class GuiFSCommand {
public:
    static void BlockGameState(int unused, const char* text);
};

// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(int unused, const char* text)
{
    std::wstring local64(text);
    unsigned pos = local64.find(0x20, 0);
    std::wstring local2c = local64.substr(0, pos);
    std::wstring local48 = local64.substr(pos + 1, 0xffffffff);
    unsigned input = ((Input::InputNameTable*)Input::InputNameTable::Get())->GetId(&local48);
    typedef void* (InputModes::*GroupResult)(void*);
    ((InputModeGroup*)(((InputModes*)InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(&local2c))->BarInput(&input);
}

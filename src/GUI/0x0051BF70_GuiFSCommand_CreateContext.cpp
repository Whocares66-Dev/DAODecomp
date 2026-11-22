// PushContext uses the same narrow-string constructor omitted by InputModes.h.
#include <windows.h>
#define cap cap; wstring(const char*)
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef cap

class GuiFSCommand {
public:
    static void CreateContext(int unused, const char* text);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0051BF70
void GuiFSCommand::CreateContext(int unused, const char* text)
{
    std::wstring name(text);
    static_cast<InputModes*>(InputModes::Get())->DefineGroup(&name);
}

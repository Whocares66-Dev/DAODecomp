// Declare the narrow-string constructor used by the GUI context commands.
#define cap cap; wstring(const char*)
#include "InputModes.h"
#undef cap

class GuiFSCommand {
public:
    static void DeactivateContext(int unused, const char* name);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0051C090
void GuiFSCommand::DeactivateContext(int unused, const char* name)
{
    std::wstring local(name);
    static_cast<InputModes*>(InputModes::Get())->Pop(&local);
}


// Declare the narrow-string constructor used by the GUI context commands.
#include "InputModes.h"

class GuiFSCommand {
public:
    static void DeactivateContext(int unused, const char* name);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0051C090
void GuiFSCommand::DeactivateContext(int unused, const char* name)
{
    ECBase::ECString local(name);
    static_cast<InputModes*>(InputModes::Get())->Pop(local);
}


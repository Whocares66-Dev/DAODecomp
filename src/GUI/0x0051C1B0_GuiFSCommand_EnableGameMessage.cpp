#include "InputModeGroup.h"

#include "InputModes.h"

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
    static_cast<InputModes*>(InputModes::Get())->Group(a).Allow(b);
}

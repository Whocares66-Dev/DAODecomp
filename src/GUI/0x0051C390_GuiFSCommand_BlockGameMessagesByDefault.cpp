// The shared wstring declaration omits the narrow-string constructor.
#include "InputModes.h"

class GuiFSCommand {
public:
    static void BlockGameMessagesByDefault(int unused, const char* text);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(int unused, const char* text)
{
    ECBase::ECString local(text);
    // Group forwards the group pointer returned by GroupAt.
    typedef bool* (InputModes::*GroupLookup)(void*);
    GroupLookup group = reinterpret_cast<GroupLookup>(&InputModes::Group);
    *(static_cast<InputModes*>(InputModes::Get())->*group)(&local) = true;
}

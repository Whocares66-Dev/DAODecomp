// The shared wstring declaration omits the narrow-string constructor.
#define cap cap; wstring(const char*)
#include "InputModes.h"
#undef cap

class GuiFSCommand {
public:
    static void BlockGameMessagesByDefault(int unused, const char* text);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(int unused, const char* text)
{
    std::wstring local(text);
    // Group forwards the group pointer returned by GroupAt.
    typedef bool* (InputModes::*GroupLookup)(void*);
    GroupLookup group = reinterpret_cast<GroupLookup>(&InputModes::Group);
    *(static_cast<InputModes*>(InputModes::Get())->*group)(&local) = true;
}

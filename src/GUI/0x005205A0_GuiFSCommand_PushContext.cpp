// Supply the narrow-string constructor missing from the shared declaration.
// Preserve the header's storage and existing members.
#include "InputModes.h"  // verified class header (tools/adopt.py)
namespace std {
template <class T>
class vector {
public:
    void push_back(const T& value);
private:
    int pad[4];
};
}

class GuiFSCommand {
public:
    static void PushContext(int unused, const char* text);
};

extern std::vector<ECBase::ECString> g_guiContextStack;

#pragma strict_gs_check(on)
// FUNCTION: 0x005205A0
void GuiFSCommand::PushContext(int unused, const char* text)
{
    ECBase::ECString name(text);
    {
        ECBase::ECString entry(text);
        g_guiContextStack.push_back(entry);
    }
    char flag[4];
    *(int*)flag = 1;
    ((InputModes*)InputModes::Get())->Activate((int*)flag, name);
}

#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int OBJECTTOSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0064F890
int ScriptCommand::OBJECTTOSTRING(int, int)
{
    std::wstring s;
    int v;
    if (g_pVirtualMachine->StackPopObject(&v) == 0)
        return -639;
    ECBase::ECString::Format(&s, (unsigned short*)L"%d", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace ECBase {
class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}

class ScriptCommand {
public:
    int INTTOHEXSTRING(int, int);
};

// FUNCTION: 0x0064FBC0
int ScriptCommand::INTTOHEXSTRING(int, int)
{
    std::wstring s;
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    ECBase::ECString::Format(&s, (unsigned short*)L"0x%08x", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

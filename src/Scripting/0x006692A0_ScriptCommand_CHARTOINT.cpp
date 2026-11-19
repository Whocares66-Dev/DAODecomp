#include <windows.h>

namespace std {
class wstring {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPushInteger(int value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int CHARTOINT(int, int);
};

// FUNCTION: 0x006692A0
int ScriptCommand::CHARTOINT(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    wchar_t* p = s.u.ptr;
    if (s.res < 8)
        p = s.u.buf;
    int c = (unsigned short)*p;
    if (g_pVirtualMachine->StackPushInteger(c) == 0)
        return -638;
    return 0;
}

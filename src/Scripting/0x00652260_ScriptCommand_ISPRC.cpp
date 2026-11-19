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
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ISPRC(int, int);
};

// FUNCTION: 0x00652260
int ScriptCommand::ISPRC(int, int)
{
    std::wstring s;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return -638;
    return 0;
}

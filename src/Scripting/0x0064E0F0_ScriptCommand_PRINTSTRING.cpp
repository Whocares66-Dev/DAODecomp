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
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PRINTSTRING(int, int);
};

// FUNCTION: 0x0064E0F0
int ScriptCommand::PRINTSTRING(int, int)
{
    std::wstring s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    return 0;
}

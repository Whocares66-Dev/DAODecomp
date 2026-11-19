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
    int SCREENSHOT(int, int);
};

// FUNCTION: 0x0064E7B0
int ScriptCommand::SCREENSHOT(int, int argc)
{
    std::wstring a;
    std::wstring b;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    return 0;
}

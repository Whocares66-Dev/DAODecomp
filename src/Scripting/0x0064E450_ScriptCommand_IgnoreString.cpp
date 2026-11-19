#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t* ptr;
    unsigned size;
    unsigned cap;
    wchar_t buf[8];
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int IGNORESTRING(int, int);
};

// FUNCTION: 0x0064E450
int ScriptCommand::IGNORESTRING(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    return 0;
}

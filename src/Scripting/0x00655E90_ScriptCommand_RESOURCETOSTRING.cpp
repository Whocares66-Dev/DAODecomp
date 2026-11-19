#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    void operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int RESOURCETOSTRING(int, int);
};

// FUNCTION: 0x00655E90
int ScriptCommand::RESOURCETOSTRING(int, int)
{
    std::wstring res;
    std::wstring str;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return -639;
    str = res;
    if (g_pVirtualMachine->StackPushString(&str) == 0)
        return -638;
    return 0;
}

#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PRINTRESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00653650
int ScriptCommand::PRINTRESOURCE(int, int)
{
    std::wstring name;
    int value;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    return 0;
}

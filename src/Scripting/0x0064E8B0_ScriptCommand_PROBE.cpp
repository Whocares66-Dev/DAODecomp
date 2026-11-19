#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    wchar_t* ptr;
    unsigned len;
    unsigned res;
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PROBE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0064E8B0
int ScriptCommand::PROBE(int, int)
{
    std::wstring s;
    float f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    return 0;
}

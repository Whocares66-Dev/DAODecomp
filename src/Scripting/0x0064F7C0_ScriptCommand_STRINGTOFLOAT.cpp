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

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGTOFLOAT(int, int);
};

// FUNCTION: 0x0064F7C0
int ScriptCommand::STRINGTOFLOAT(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    float f = ((ScriptBackend*)&s)->ForScript_StringToFloat();
    if (g_pVirtualMachine->StackPushFloat(f) == 0)
        return -638;
    return 0;
}

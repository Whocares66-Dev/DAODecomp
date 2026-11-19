#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_IntToString(int value);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int INTTOSTRING(int, int);
};

// FUNCTION: 0x0064F440
int ScriptCommand::INTTOSTRING(int, int)
{
    int v;
    std::wstring s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    ((ScriptBackend*)&s)->ForScript_IntToString(v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

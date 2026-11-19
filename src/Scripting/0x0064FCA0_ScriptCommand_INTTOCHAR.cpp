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
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_IntToString(int v);
};

class ScriptCommand {
public:
    int INTTOCHAR(int, int);
};

// FUNCTION: 0x0064FCA0
int ScriptCommand::INTTOCHAR(int, int)
{
    char v[4];
    std::wstring s;
    if (g_pVirtualMachine->StackPopInteger((int*)v) == 0)
        return -639;
    ((ScriptBackend*)&s)->ForScript_IntToString(v[0]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

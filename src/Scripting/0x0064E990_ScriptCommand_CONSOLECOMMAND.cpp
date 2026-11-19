#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(wstring* s);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace Console {
class Console {
public:
    static void* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual std::wstring* vf10(std::wstring* out, int flag);
};
}

class ScriptCommand {
public:
    int CONSOLECOMMAND(int, int);
};

// FUNCTION: 0x0064E990
int ScriptCommand::CONSOLECOMMAND(int, int)
{
    std::wstring a;
    std::wstring b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    Console::Console* c = (Console::Console*)Console::Console::Get();
    std::wstring* t = c->vf10(&a, 0);
    b = t;
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}

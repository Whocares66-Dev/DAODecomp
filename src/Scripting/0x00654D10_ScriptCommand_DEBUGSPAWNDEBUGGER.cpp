#include <windows.h>

class CCModule {
public:
    char pad0[0x194];
    unsigned char flag194;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    void RequestDebuggerBreak(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int DEBUGSPAWNDEBUGGER(int, int);
};

// FUNCTION: 0x00654D10
int ScriptCommand::DEBUGSPAWNDEBUGGER(int, int)
{
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0 && m->flag194 != 0)
        g_pVirtualMachine->RequestDebuggerBreak(1);
    return 0;
}

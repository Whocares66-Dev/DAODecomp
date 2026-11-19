#include <windows.h>

class CCModule {
public:
    int pad0[0x127];
    unsigned char unk49C;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETISLEVELLOADED(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5CF0
int ClientScriptCommand::GETISLEVELLOADED(int commandId, int argumentCount)
{
    int v = 0;
    if (g_clientExoApp != 0) {
        if (g_clientExoApp->GetModule() != 0) {
            v = g_clientExoApp->GetModule()->unk49C;
        }
    }
    int r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : -0x27e;
}

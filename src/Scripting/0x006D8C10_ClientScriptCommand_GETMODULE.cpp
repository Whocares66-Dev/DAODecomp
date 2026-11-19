#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCModule {
public:
    int pad0;
    SmartData::Attribute attr;   // +0x4
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPushObject(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETMODULE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8C10
int ClientScriptCommand::GETMODULE(int commandId, int argumentCount)
{
    int obj = -1;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        obj = m->attr.Get();
    }
    int r = g_VirtualMachine->StackPushObject(obj);
    return r != 0 ? 0 : -0x27e;
}

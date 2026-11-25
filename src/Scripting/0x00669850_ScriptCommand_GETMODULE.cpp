#include "CVirtualMachine.h"
#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

class CCModule {
public:
    int unk0;
    SmartData::Attribute attr;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};



extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETMODULE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00669850
int ScriptCommand::GETMODULE(int, int)
{
    int value = -1;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->attr.Get();
    int r = g_pVirtualMachine->StackPushObject(value);
    return (r != 0) ? 0 : -638;
}

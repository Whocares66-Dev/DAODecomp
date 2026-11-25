#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <new>



class CResRef {
public:
    CResRef() {}
    char pad[0x41];
    __declspec(nothrow) CResRef(ECBase::ECString* wstring);
};



class CCArea {
public:
    bool CreatePool(CResRef* name, unsigned int size);
};

class CClientExoApp {
public:
    CCArea* GetControlledCreatureArea();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CREATEPOOL(int, int);
};

// FUNCTION: 0x006598D0
int ScriptCommand::CREATEPOOL(int, int)
{
    struct { char pad[3]; char name[0x41]; ECBase::ECString s; } locals;
    bool created = false;
    if (g_pVirtualMachine->StackPopResource(&locals.s) == 0)
        return -639;
    int size = 0;
    if (g_pVirtualMachine->StackPopInteger(&size) == 0)
        return -639;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        new (locals.name) CResRef(&locals.s);
        created = area->CreatePool((CResRef*)locals.name, size);
    }
    if (g_pVirtualMachine->StackPushInteger(created) == 0)
        return -638;
    return 0;
}









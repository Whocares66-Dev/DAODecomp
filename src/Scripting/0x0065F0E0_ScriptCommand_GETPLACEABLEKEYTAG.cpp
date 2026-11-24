#include <windows.h>
#include "ECBase/ECString.h"



class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushString(ECBase::ECString* s);
};

class CClientExoApp {
public:
    int GetPlaceableById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEKEYTAG(int, int);
};

// FUNCTION: 0x0065F0E0
int ScriptCommand::GETPLACEABLEKEYTAG(int, int)
{
    ECBase::ECString s;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        s = *(ECBase::ECString*)((char*)p + 0x574);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
